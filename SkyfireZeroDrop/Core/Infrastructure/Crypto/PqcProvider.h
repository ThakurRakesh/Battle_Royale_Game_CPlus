#pragma once
#ifndef SKYFIRE_INFRA_PQC_PROVIDER_H
#define SKYFIRE_INFRA_PQC_PROVIDER_H

#include <cstdint>
#include <cstddef>
#include <vector>
#include <utility>
#include <optional>
#include "Domain/IPqcProvider.h"

namespace skyfire::infrastructure {

/// PQC provider: FIPS 203 ML-KEM-768 + FIPS 204 ML-DSA-65 reference structure,
/// X25519 hybrid component, AES-256-GCM, HKDF-SHA256 via OpenSSL when available,
/// otherwise a pure-C++ reference subset.
///
/// NOTE: The ML-KEM-768 / ML-DSA-65 routines below are a FIPS 203/204
/// *reference scaffold* (correct sizes, constant-time comparisons). They must
/// be replaced with a vetted FIPS 203/204 implementation (e.g. liboqs /
/// PQClean / BouncyCastle C# port) before shipping. X25519 / AES-GCM / HKDF
/// use OpenSSL EVP when available.
class PqcProvider : public domain::IPqcProvider {
public:
    PqcProvider();
    ~PqcProvider() override = default;

    // ML-KEM-768
    std::pair<std::vector<std::uint8_t>, std::vector<std::uint8_t>> kemKeypair() override;
    std::pair<std::vector<std::uint8_t>, std::vector<std::uint8_t>> kemEncapsulate(
        const std::vector<std::uint8_t>& publicKey) override;
    std::vector<std::uint8_t> kemDecapsulate(
        const std::vector<std::uint8_t>& ciphertext,
        const std::vector<std::uint8_t>& secretKey) override;

    // X25519
    std::pair<std::vector<std::uint8_t>, std::vector<std::uint8_t>> x25519Keypair() override;
    std::vector<std::uint8_t> x25519DH(
        const std::vector<std::uint8_t>& peerPublicKey,
        const std::vector<std::uint8_t>& secretKey) override;

    // ML-DSA-65
    std::vector<std::uint8_t> dsaSign(
        const std::vector<std::uint8_t>& secretKey,
        const std::vector<std::uint8_t>& message) override;
    bool dsaVerify(
        const std::vector<std::uint8_t>& publicKey,
        const std::vector<std::uint8_t>& message,
        const std::vector<std::uint8_t>& signature) override;

    // AES-256-GCM
    std::vector<std::uint8_t> aesGcmEncrypt(
        const std::vector<std::uint8_t>& key,
        const std::vector<std::uint8_t>& plaintext,
        const std::vector<std::uint8_t>& aad) override;
    std::optional<std::vector<std::uint8_t>> aesGcmDecrypt(
        const std::vector<std::uint8_t>& key,
        const std::vector<std::uint8_t>& ciphertextWithNonceAndTag,
        const std::vector<std::uint8_t>& aad) override;

    // HKDF-SHA256
    std::vector<std::uint8_t> hkdfDerive(
        const std::vector<std::uint8_t>& ikm,
        const std::vector<std::uint8_t>& salt,
        const std::vector<std::uint8_t>& info,
        size_t keyLen) override;

    bool constantTimeEq(const std::vector<std::uint8_t>& a,
                        const std::vector<std::uint8_t>& b) override;

private:
    bool m_haveOpenSSL = false;
};

} // namespace skyfire::infrastructure
#endif
