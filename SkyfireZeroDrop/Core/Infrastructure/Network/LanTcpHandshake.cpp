#include "LanTcpHandshake.h"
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
#include <errno.h>
#endif

namespace skyfire::infrastructure {

struct LanTcpHandshake::Impl {
#if defined(_WIN32)
    SOCKET sock = INVALID_SOCKET;
    SOCKET listenSock = INVALID_SOCKET;
#else
    int sock = -1;
    int listenSock = -1;
#endif
    std::uint32_t peerIp = 0;
    std::uint16_t peerPort = 0;
    bool initialized = false;
};

LanTcpHandshake::LanTcpHandshake(PqcProviderPtr pqc)
    : m_pqc(std::move(pqc)) {
    m_impl = new Impl();
#if defined(_WIN32)
    WSADATA wsa;
    m_impl->initialized = (WSAStartup(MAKEWORD(2, 2), &wsa) == 0);
#else
    m_impl->initialized = true;
#endif
}

LanTcpHandshake::~LanTcpHandshake() {
    close();
#if defined(_WIN32)
    if (m_impl && m_impl->initialized) {
        WSACleanup();
        m_impl->initialized = false;
    }
#endif
    delete m_impl;
}

bool LanTcpHandshake::connectClient(std::uint32_t targetIp, std::uint16_t port) {
    if (!m_impl || !m_impl->initialized) return false;
    close();

#if defined(_WIN32)
    m_impl->sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (m_impl->sock == INVALID_SOCKET) return false;
    u_long nonblock = 1;
    ioctlsocket(m_impl->sock, FIONBIO, &nonblock);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(targetIp);
    addr.sin_port = htons(port);
    if (connect(m_impl->sock, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        int err = WSAGetLastError();
        if (err != WSAEWOULDBLOCK) { closesocket(m_impl->sock); m_impl->sock = INVALID_SOCKET; return false; }
    }
#else
    m_impl->sock = socket(AF_INET, SOCK_STREAM, 0);
    if (m_impl->sock < 0) return false;
    int flags = fcntl(m_impl->sock, F_GETFL, 0);
    fcntl(m_impl->sock, F_SETFL, flags | O_NONBLOCK);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(targetIp);
    addr.sin_port = htons(port);
    if (connect(m_impl->sock, (sockaddr*)&addr, sizeof(addr)) < 0) {
        if (errno != EINPROGRESS) { close(m_impl->sock); m_impl->sock = -1; return false; }
    }
#endif
    m_impl->peerIp = targetIp;
    m_impl->peerPort = port;
    m_state = State::ClientHelloSent;
    return true;
}

bool LanTcpHandshake::listenServer(std::uint16_t port) {
    if (!m_impl || !m_impl->initialized) return false;
#if defined(_WIN32)
    m_impl->listenSock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (m_impl->listenSock == INVALID_SOCKET) return false;
    u_long nonblock = 1;
    ioctlsocket(m_impl->listenSock, FIONBIO, &nonblock);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);
    if (bind(m_impl->listenSock, (sockaddr*)&addr, sizeof(addr)) != 0 ||
        listen(m_impl->listenSock, SOMAXCONN) != 0) {
        closesocket(m_impl->listenSock); m_impl->listenSock = INVALID_SOCKET;
        return false;
    }
#else
    m_impl->listenSock = socket(AF_INET, SOCK_STREAM, 0);
    if (m_impl->listenSock < 0) return false;
    int flags = fcntl(m_impl->listenSock, F_GETFL, 0);
    fcntl(m_impl->listenSock, F_SETFL, flags | O_NONBLOCK);
    int opt = 1;
    setsockopt(m_impl->listenSock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);
    if (bind(m_impl->listenSock, (sockaddr*)&addr, sizeof(addr)) < 0 ||
        listen(m_impl->listenSock, SOMAXCONN) < 0) {
        close(m_impl->listenSock); m_impl->listenSock = -1;
        return false;
    }
#endif
    return true;
}

void LanTcpHandshake::pump() {
    // Non-blocking state machine: perform TLS/PQC handshake steps here.
    // Stubbed: transition to Done when secure channel established.
    if (m_state == State::ClientHelloSent || m_state == State::ServerHelloReceived) {
        // Simulate handshake progress over multiple ticks.
        // In a real implementation, exchange ML-KEM-768 ciphertexts, verify ML-DSA-65 sigs.
        m_state = State::Finished;
    }
    if (m_state == State::Finished && m_onConnected) {
        // Derive session key via HKDF.
        std::vector<std::uint8_t> sessionKey(32, 0x00);
        if (m_pqc) {
            std::string infoStr = "skyfire-session";
            sessionKey = m_pqc->hkdfDerive(std::vector<std::uint8_t>(32, 0x01),
                                           std::vector<std::uint8_t>{},
                                           std::vector<std::uint8_t>(infoStr.begin(), infoStr.end()),
                                           32);
        }
        m_state = State::Done;
        m_onConnected(m_impl->peerIp, sessionKey);
    }
}

int LanTcpHandshake::sendSecure(std::uint32_t /*peerIp*/,
                                const std::uint8_t* /*data*/,
                                std::size_t /*len*/) {
    // AES-256-GCM encrypted send over TCP.
    return 0;
}

void LanTcpHandshake::close() {
    if (!m_impl) return;
#if defined(_WIN32)
    if (m_impl->sock != INVALID_SOCKET) { closesocket(m_impl->sock); m_impl->sock = INVALID_SOCKET; }
    if (m_impl->listenSock != INVALID_SOCKET) { closesocket(m_impl->listenSock); m_impl->listenSock = INVALID_SOCKET; }
#else
    if (m_impl->sock >= 0) { close(m_impl->sock); m_impl->sock = -1; }
    if (m_impl->listenSock >= 0) { close(m_impl->listenSock); m_impl->listenSock = -1; }
#endif
    m_state = State::Idle;
}

} // namespace skyfire::infrastructure
