#include "LanUdpTransport.h"
#include <cstring>

#if defined(_WIN32)
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#endif

namespace skyfire::infrastructure {

struct LanUdpTransport::Impl {
#if defined(_WIN32)
    SOCKET sock = INVALID_SOCKET;
#else
    int sock = -1;
#endif
    bool initialized = false;
};

LanUdpTransport::LanUdpTransport() {
    m_impl = new Impl();
#if defined(_WIN32)
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
        m_impl->initialized = false;
    else
        m_impl->initialized = true;
#else
    m_impl->initialized = true;
#endif
}

LanUdpTransport::~LanUdpTransport() {
    close();
#if defined(_WIN32)
    if (m_impl && m_impl->initialized) {
        WSACleanup();
        m_impl->initialized = false;
    }
#endif
    delete m_impl;
}

bool LanUdpTransport::bind(std::uint16_t port) {
    if (!m_impl || !m_impl->initialized) return false;
    close();

#if defined(_WIN32)
    m_impl->sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (m_impl->sock == INVALID_SOCKET) return false;
    u_long nonblock = 1;
    ioctlsocket(m_impl->sock, FIONBIO, &nonblock);

    // Enable broadcast
    int opt = 1;
    setsockopt(m_impl->sock, SOL_SOCKET, SO_BROADCAST, (const char*)&opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);
    if (::bind(m_impl->sock, (sockaddr*)&addr, sizeof(addr)) != 0) {
        closesocket(m_impl->sock);
        m_impl->sock = INVALID_SOCKET;
        return false;
    }
#else
    m_impl->sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (m_impl->sock < 0) return false;
    int flags = fcntl(m_impl->sock, F_GETFL, 0);
    fcntl(m_impl->sock, F_SETFL, flags | O_NONBLOCK);

    int opt = 1;
    setsockopt(m_impl->sock, SOL_SOCKET, SO_BROADCAST, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);
    if (::bind(m_impl->sock, (sockaddr*)&addr, sizeof(addr)) < 0) {
        close(m_impl->sock);
        m_impl->sock = -1;
        return false;
    }
#endif
    m_localPort = port;
    m_bound = true;
#if defined(_WIN32)
    return m_impl->sock != INVALID_SOCKET;
#else
    return m_impl->sock >= 0;
#endif
}

int LanUdpTransport::sendTo(std::uint32_t destIp, std::uint16_t destPort,
                            const std::uint8_t* data, std::size_t len) {
    if (!m_impl || !m_bound) return -1;
#if defined(_WIN32)
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(destIp);
    addr.sin_port = htons(destPort);
    int sent = sendto(m_impl->sock, (const char*)data, (int)len, 0,
                      (sockaddr*)&addr, sizeof(addr));
    return sent == SOCKET_ERROR ? -1 : sent;
#else
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(destIp);
    addr.sin_port = htons(destPort);
    ssize_t sent = sendto(m_impl->sock, data, len, 0,
                          (sockaddr*)&addr, sizeof(addr));
    return (int)sent;
#endif
}

int LanUdpTransport::recv(PacketHandler handler) {
    if (!m_impl || !m_bound) return 0;
    int count = 0;
    std::uint8_t buf[65536];
    for (;;) {
#if defined(_WIN32)
    sockaddr_in from{};
    int fromLen = sizeof(from);
    int received = recvfrom(m_impl->sock, (char*)buf, (int)sizeof(buf), 0,
                            (sockaddr*)&from, &fromLen);
    if (received == SOCKET_ERROR) {
        int err = WSAGetLastError();
        if (err == WSAEWOULDBLOCK) break;
        return count;
    }
    std::uint32_t srcIp = ntohl(from.sin_addr.s_addr);
    std::uint16_t srcPort = ntohs(from.sin_port);
#else
    sockaddr_in from{};
    socklen_t fromLen = sizeof(from);
    ssize_t received = recvfrom(m_impl->sock, buf, sizeof(buf), 0,
                                (sockaddr*)&from, &fromLen);
    if (received < 0) {
        if (errno == EAGAIN || errno == EWOULDBLOCK) break;
        return count;
    }
    std::uint32_t srcIp = ntohl(from.sin_addr.s_addr);
    std::uint16_t srcPort = ntohs(from.sin_port);
#endif
        if (handler) handler(srcIp, srcPort, buf, (std::size_t)received);
        ++count;
    }
    return count;
}

void LanUdpTransport::close() {
    if (!m_impl) return;
#if defined(_WIN32)
    if (m_impl->sock != INVALID_SOCKET) {
        closesocket(m_impl->sock);
        m_impl->sock = INVALID_SOCKET;
    }
#else
    if (m_impl->sock >= 0) {
        close(m_impl->sock);
        m_impl->sock = -1;
    }
#endif
    m_bound = false;
}

} // namespace skyfire::infrastructure
