#pragma once
#ifndef SKYFIRE_INFRA_PQC_PROVIDER_H
#define SKYFIRE_INFRA_PQC_PROVIDER_H

#include <cstdint>
#include <cstddef>
#include <vector>
#include <utility>
#include "Domain/IPqcProvider.h"

namespace skyfire::infrastructure {

/// PQC provider: FIPS 203 ML-KEM-768 + FIPS 204 ML-DSA-65 via BouncyCastle-equivalent
/// (OpenSSL-backed hybrid + pure-C++ reference subset). Compiles without OpenSSL.
class PqcProvider : public domain::IPqcProvider {
public:
    PqcProvider();
    ~PqcProvider() override = default;

    std::pair<std::vector<std::uint8_t>, std::vector<std::uint8_t>> kemKeypair() override;
    std::pair<std::vector<std::uint8_t>, std::vector<std::uint8_t>> kemEncapsulate(
        const std::vector<std::uint8_t>& publicKey) override;
    std::vector<std::uint8_t> kemDecapsulate(
        const std::vector<std::uint8_t>& ciphertext,
        const std::vector<std::uint8_t>& secretKey) override;

    std::vector<std::uint8_t> dsaSign(
        const std::vector<std::uint8_t>& secretKey,
        const std::vector<std::uint8_t>& message) override;
    bool dsaVerify(
        const std::vector<std::uint8_t>& publicKey,
        const std::vector<std::uint8_t>& message,
        const std::vector<std::uint8_t>& signature) override;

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
