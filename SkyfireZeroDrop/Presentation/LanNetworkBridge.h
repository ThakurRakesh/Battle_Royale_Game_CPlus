#pragma once
#ifndef SKYFIRE_PRESENTATION_LAN_NETWORK_BRIDGE_H
#define SKYFIRE_PRESENTATION_LAN_NETWORK_BRIDGE_H

#include <cstdint>
#include <cstddef>
#include <string>
#include <vector>
#include <memory>
#include <chrono>
#include "Infrastructure/Network/LanUdpTransport.h"
#include "Infrastructure/Network/LanTcpHandshake.h"
#include "Infrastructure/Crypto/PqcProvider.h"
#include "Infrastructure/Android/AndroidPlatform.h"

namespace skyfire::presentation {

/// Discovered LAN host from a beacon.
struct LanHost {
    std::uint32_t ip = 0;
    std::uint16_t tcpPort = 9998;
    std::string callsign;
    std::uint8_t playerCount = 0;
    std::uint8_t maxPlayers = 50;
    std::chrono::steady_clock::time_point lastSeen;
};

/// Bridges LAN UDP/TCP transport to presentation (lobby state, reconnect,
/// beacon browsing). Non-blocking; pumps each frame.
class LanNetworkBridge {
public:
    LanNetworkBridge();
    ~LanNetworkBridge();

    LanNetworkBridge(const LanNetworkBridge&) = delete;
    LanNetworkBridge& operator=(const LanNetworkBridge&) = delete;

    /// Start hosting (advertise via UDP beacon + listen TCP 9998).
    bool startHost(std::uint16_t udpPort = 9999, std::uint16_t tcpPort = 9998);

    /// Start client mode: listen for beacons on UDP 9999.
    bool startClient(std::uint16_t udpPort = 9999);

    /// Pump transport + handshake state. Call each frame.
    void update(float dt);

    /// Browse: return discovered hosts (stale entries > 5s dropped).
    std::vector<LanHost> browseHosts();

    /// Connect to a discovered host via TCP 9998 + PQC handshake.
    bool connectTo(const LanHost& host);

    bool isHost() const { return m_isHost; }
    bool connected() const { return m_handshake && m_handshake->connected(); }

    void stop();

private:
    void sendBeacon();
    void pruneStale();

    std::unique_ptr<skyfire::infrastructure::LanUdpTransport> m_udp;
    std::shared_ptr<skyfire::infrastructure::PqcProvider> m_pqc;
    std::unique_ptr<skyfire::infrastructure::LanTcpHandshake> m_handshake;

    bool m_isHost = false;
    bool m_running = false;
    std::uint16_t m_udpPort = 9999;
    std::uint16_t m_tcpPort = 9998;

    float m_beaconTimer = 0.f;          // 2s beacon interval
    float m_scanTimer = 0.f;

    std::vector<LanHost> m_discovered;
};

} // namespace skyfire::presentation
#endif
