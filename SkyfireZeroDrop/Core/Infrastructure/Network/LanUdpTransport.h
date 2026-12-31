#pragma once
#ifndef SKYFIRE_INFRA_LAN_UDP_TRANSPORT_H
#define SKYFIRE_INFRA_LAN_UDP_TRANSPORT_H

#include <cstdint>
#include <cstddef>
#include <vector>
#include <string>
#include <functional>
#include <optional>
#include "Domain/Types.h"

namespace skyfire::infrastructure {

/// UDP gameplay transport on port 9999. Thin socket wrapper; Core-owned.
/// Presentation calls send/recv each tick. No allocation in hot path.
class LanUdpTransport {
public:
    using PacketHandler = std::function<void(std::uint32_t srcIp,
                                             std::uint16_t srcPort,
                                             const std::uint8_t* data,
                                             std::size_t len)>;

    LanUdpTransport();
    ~LanUdpTransport();

    LanUdpTransport(const LanUdpTransport&) = delete;
    LanUdpTransport& operator=(const LanUdpTransport&) = delete;

    /// Bind to local port (default 9999). Returns false if port unavailable.
    bool bind(std::uint16_t port = 9999);

    /// Send raw bytes to target. Returns bytes sent or -1.
    int sendTo(std::uint32_t destIp, std::uint16_t destPort,
               const std::uint8_t* data, std::size_t len);

    /// Non-blocking recv; invokes handler per packet.
    int recv(PacketHandler handler);

    /// Close socket.
    void close();

    /// Local bound port.
    std::uint16_t localPort() const { return m_localPort; }

    /// Bound? 
    bool isBound() const { return m_bound; }

private:
    struct Impl;
    Impl* m_impl = nullptr;
    std::uint16_t m_localPort = 0;
    bool m_bound = false;
};

/// Beacon builder: 2-second UDP broadcast including TCP handshake port.
struct LanBeacon {
    std::uint32_t magic = 0x534B5946; // "SKYF"
    std::uint16_t tcpPort = 9998;
    std::uint16_t version = 1;
    std::uint8_t  mode = 0;           // 0=host, 1=client
    char callsign[16] = {};
    std::uint8_t  playerCount = 0;
    std::uint8_t  maxPlayers = 50;
    std::uint8_t  pad[3] = {};
};

static_assert(sizeof(LanBeacon) == 32, "LanBeacon must be 32 bytes");

} // namespace skyfire::infrastructure
#endif
