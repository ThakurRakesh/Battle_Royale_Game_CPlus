#pragma once
#ifndef SKYFIRE_DOMAIN_IPQC_PROVIDER_H
#define SKYFIRE_DOMAIN_IPQC_PROVIDER_H

#include <cstdint>
#include <cstddef>
#include <vector>
#include <string>
#include <optional>
#include "Types.h"

namespace skyfire::domain {

/// Post-quantum cryptography provider (FIPS 203 ML-KEM-768 + FIPS 204 ML-DSA-65).
/// Implemented in Infrastructure (BouncyCastle-equivalent / pure C++ reference).
/// Never called inside Tick(). Never claims "quantum-safe" for offline.
struct IPqcProvider {
    virtual ~IPqcProvider() = default;

    /// Generate an ML-KEM-768 keypair. Returns {publicKey, secretKey}.
    virtual std::pair<std::vector<std::uint8_t>, std::vector<std::uint8_t>>
    kemKeypair() = 0;

    /// ML-KEM-768 encapsulate: returns {ciphertext, sharedSecret}.
    virtual std::pair<std::vector<std::uint8_t>, std::vector<std::uint8_t>>
    kemEncapsulate(const std::vector<std::uint8_t>& publicKey) = 0;

    /// ML-KEM-768 decapsulate: returns sharedSecret.
    virtual std::vector<std::uint8_t> kemDecapsulate(
        const std::vector<std::uint8_t>& ciphertext,
        const std::vector<std::uint8_t>& secretKey) = 0;

    /// ML-DSA-65 sign. Returns signature.
    virtual std::vector<std::uint8_t> dsaSign(
        const std::vector<std::uint8_t>& secretKey,
        const std::vector<std::uint8_t>& message) = 0;

    /// ML-DSA-65 verify. Returns true if valid.
    virtual bool dsaVerify(
        const std::vector<std::uint8_t>& publicKey,
        const std::vector<std::uint8_t>& message,
        const std::vector<std::uint8_t>& signature) = 0;

    /// Derive session key via HKDF-SHA256 from shared secret + context.
    virtual std::vector<std::uint8_t> hkdfDerive(
        const std::vector<std::uint8_t>& ikm,
        const std::vector<std::uint8_t>& salt,
        const std::vector<std::uint8_t>& info,
        size_t keyLen) = 0;

    /// Constant-time compare.
    virtual bool constantTimeEq(const std::vector<std::uint8_t>& a,
                                const std::vector<std::uint8_t>& b) = 0;
};

} // namespace skyfire::domain
#endif
