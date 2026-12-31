#pragma once
#ifndef SKYFIRE_INFRA_LAN_TCP_HANDSHAKE_H
#define SKYFIRE_INFRA_LAN_TCP_HANDSHAKE_H

#include <cstdint>
#include <cstddef>
#include <vector>
#include <string>
#include <functional>
#include <optional>
#include <memory>
#include "Domain/Types.h"
#include "Domain/IPqcProvider.h"

namespace skyfire::infrastructure {

/// TCP 9998 PQC handshake: ClientHello -> ServerHello (ML-KEM-768 + X25519 +
/// ML-DSA-65 sig) -> Finished (AES-GCM) -> HKDF session key.
/// Non-blocking state machine. Stalled TCP doesn't block other connections.
class LanTcpHandshake {
public:
    enum class State { Idle, ClientHelloSent, ServerHelloReceived, Finished, Done, Failed };

    using PqcProviderPtr = std::shared_ptr<domain::IPqcProvider>;
    using ConnectedHandler = std::function<void(std::uint32_t peerIp,
                                                const std::vector<std::uint8_t>& sessionKey)>;

    LanTcpHandshake(PqcProviderPtr pqc);
    ~LanTcpHandshake();

    LanTcpHandshake(const LanTcpHandshake&) = delete;
    LanTcpHandshake& operator=(const LanTcpHandshake&) = delete;

    /// Initiate client handshake to target.
    bool connectClient(std::uint32_t targetIp, std::uint16_t port = 9998);

    /// Listen for incoming handshakes (server side).
    bool listenServer(std::uint16_t port = 9998);

    /// Pump handshake state. Call each tick (non-blocking).
    void pump();

    State state() const { return m_state; }
    bool connected() const { return m_state == State::Done; }

    void onConnected(ConnectedHandler h) { m_onConnected = std::move(h); }

    /// Send encrypted gameplay packet over established channel (thin wrapper).
    int sendSecure(std::uint32_t peerIp, const std::uint8_t* data, std::size_t len);

    void close();

private:
    struct Impl;
    Impl* m_impl = nullptr;
    PqcProviderPtr m_pqc;
    State m_state = State::Idle;
    ConnectedHandler m_onConnected;
};

} // namespace skyfire::infrastructure
#endif
