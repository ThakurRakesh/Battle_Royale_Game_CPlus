#include "LanNetworkBridge.h"
#include <cstring>
#include <algorithm>

namespace skyfire::presentation {

LanNetworkBridge::LanNetworkBridge() {
    m_pqc = std::make_shared<skyfire::infrastructure::PqcProvider>();
    m_udp = std::make_unique<skyfire::infrastructure::LanUdpTransport>();
}

LanNetworkBridge::~LanNetworkBridge() { stop(); }

bool LanNetworkBridge::startHost(std::uint16_t udpPort, std::uint16_t tcpPort) {
    m_udpPort = udpPort;
    m_tcpPort = tcpPort;
    m_isHost = true;
    if (!m_udp->bind(m_udpPort)) return false;
    if (m_handshake) m_handshake->listenServer(m_tcpPort);
    m_running = true;
    return true;
}

bool LanNetworkBridge::startClient(std::uint16_t udpPort) {
    m_udpPort = udpPort;
    m_isHost = false;
    if (!m_udp->bind(m_udpPort)) return false;
    m_running = true;

    // Android: acquire multicast lock for beacon reception
    skyfire::infrastructure::AndroidPlatform::acquireMulticastLock();
    return true;
}

void LanNetworkBridge::update(float dt) {
    if (!m_running) return;

    m_beaconTimer += dt;
    m_scanTimer += dt;

    // Host: broadcast beacon every 2 seconds.
    if (m_isHost && m_beaconTimer >= 2.0f) {
        sendBeacon();
        m_beaconTimer = 0.f;
    }

    // Receive beacons / gameplay packets.
    m_udp->recv([this](std::uint32_t srcIp, std::uint16_t /*srcPort*/,
                       const std::uint8_t* data, std::size_t len) {
        if (len == sizeof(skyfire::infrastructure::LanBeacon)) {
            const auto* beacon =
                reinterpret_cast<const skyfire::infrastructure::LanBeacon*>(data);
            if (beacon->magic == 0x534B5946u && !m_isHost) {
                // Only clients record discovered hosts.
                LanHost h;
                h.ip = srcIp;
                h.tcpPort = beacon->tcpPort;
                h.callsign = beacon->callsign;
                h.playerCount = beacon->playerCount;
                h.maxPlayers = beacon->maxPlayers;
                h.lastSeen = std::chrono::steady_clock::now();

                // Update or add.
                bool found = false;
                for (auto& existing : m_discovered) {
                    if (existing.ip == srcIp) {
                        existing = h;
                        found = true;
                        break;
                    }
                }
                if (!found) m_discovered.push_back(h);
            }
        }
        // Gameplay packets would be routed to the world/transport layer here.
    });

    // Pump TCP handshake (non-blocking).
    if (m_handshake) m_handshake->pump();

    // Prune stale discoveries (> 5s).
    if (m_scanTimer >= 1.0f) {
        pruneStale();
        m_scanTimer = 0.f;
    }
}

void LanNetworkBridge::sendBeacon() {
    skyfire::infrastructure::LanBeacon beacon{};
    beacon.tcpPort = m_tcpPort;
    beacon.version = 1;
    beacon.mode = m_isHost ? 0 : 1;
    const char* cs = "SkyfireHost";
    std::memcpy(beacon.callsign, cs, std::min<size_t>(11, sizeof(beacon.callsign)));
    beacon.playerCount = 1;
    beacon.maxPlayers = 50;

    // Broadcast to LAN.
    constexpr std::uint32_t kBroadcast = 0xFFFFFFFFu;
    m_udp->sendTo(kBroadcast, m_udpPort,
                  reinterpret_cast<const std::uint8_t*>(&beacon),
                  sizeof(beacon));
}

void LanNetworkBridge::pruneStale() {
    auto now = std::chrono::steady_clock::now();
    m_discovered.erase(
        std::remove_if(m_discovered.begin(), m_discovered.end(),
            [&](const LanHost& h) {
                return std::chrono::duration_cast<std::chrono::seconds>(
                           now - h.lastSeen).count() > 5;
            }),
        m_discovered.end());
}

std::vector<LanHost> LanNetworkBridge::browseHosts() {
    pruneStale();
    return m_discovered;
}

bool LanNetworkBridge::connectTo(const LanHost& host) {
    if (!m_handshake) {
        m_handshake = std::make_unique<skyfire::infrastructure::LanTcpHandshake>(m_pqc);
    }
    return m_handshake->connectClient(host.ip, host.tcpPort);
}

void LanNetworkBridge::stop() {
    if (m_udp) m_udp->close();
    if (m_handshake) m_handshake->close();
    m_running = false;
    m_isHost = false;
    m_discovered.clear();

    // Android: release multicast lock
    skyfire::infrastructure::AndroidPlatform::releaseMulticastLock();
}

} // namespace skyfire::presentation
