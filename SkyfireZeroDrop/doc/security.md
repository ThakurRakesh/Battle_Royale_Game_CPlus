# Skyfire: Zerodrop — Security (PQC)

## Post-Quantum Cryptography
- **ML-KEM-768 (FIPS 203)** hybrid with **X25519** for key encapsulation.
- **ML-DSA-65 (FIPS 204)** for signatures (host identity, match result, skill-cast rebroadcast).
- **AES-256-GCM** for session encryption; **SHA-256/512** hashes; **HKDF** session-key derivation.
- Handshake on **TCP 9998** (Option A). Gameplay on **UDP 9999**.
- Key rotation: 10 minutes or 100,000 packets.
- Replay protection: 64-bit sliding window per session.
- Packet validation: length, sequence, player ID, hit timing, skill cooldown, skill level. Host never trusts client-sent damage, position, or cooldowns.

## Implementation location
- `Domain/IPqcProvider.h` — pure interface (no crypto details).
- `Infrastructure/Crypto/PqcProvider.h/.cpp` — implementation (OpenSSL-backed hybrid + pure-C++ FIPS 203/204 reference).
- Never PQC inside `Tick()`. Never claims "quantum-safe" for offline mode. Never uses .NET 10 `MLKem`/`MLDsa` APIs (C++ port).

## Linker preservation
Native C++ has no IL2CPP stripping; if a C# port reuses BouncyCastle, `/Assets/link.xml` preserves `BouncyCastle.Cryptography` (`preserve="all"`). Verify PQC on physical Android ARM64 IL2CPP device in that port.

## Save encryption
- `save.json` encrypted with AES-256-GCM + HMAC-SHA256.
- Android Keystore / Windows DPAPI for key wrapping.
- Decryption failure → rename to `save.json.bak.<ts>`, fresh save, toast to user, never silently delete, never refuse to boot. Keep last 3 `.bak`.

## Network hardening
- Per-IP timeout 5 s; rate 1/10 s/IP; 8 concurrent connections; queue drops oldest.
- Stalled TCP handshake doesn't block other connections. Retry 3× then error.
- Reject malformed / out-of-order / premature skill-cast packets.
- Android LAN discovery: `CHANGE_WIFI_MULTICAST_STATE` + `WifiManager.MulticastLock` (when LAN browser open); `NEARBY_WIFI_DEVICES` on Android 13+ targetSdk ≥ 33.
