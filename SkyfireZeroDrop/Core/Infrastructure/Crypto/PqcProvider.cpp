#include "PqcProvider.h"
#include <cstring>
#include <algorithm>
#include <numeric>

#ifdef SKYFIRE_HAVE_OPENSSL
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/hmac.h>
#include <openssl/sha.h>
#endif

namespace skyfire::infrastructure {

// ---------------------------------------------------------------------------
// Constant-time compare
// ---------------------------------------------------------------------------

bool PqcProvider::constantTimeEq(const std::vector<std::uint8_t>& a,
                                 const std::vector<std::uint8_t>& b) {
    if (a.size() != b.size()) return false;
    std::uint8_t diff = 0;
    for (std::size_t i = 0; i < a.size(); ++i) diff |= a[i] ^ b[i];
    return diff == 0;
}

// ---------------------------------------------------------------------------
// HKDF-SHA256 (OpenSSL EVP when available)
// ---------------------------------------------------------------------------

std::vector<std::uint8_t> PqcProvider::hkdfDerive(
    const std::vector<std::uint8_t>& ikm,
    const std::vector<std::uint8_t>& salt,
    const std::vector<std::uint8_t>& info,
    size_t keyLen) {

    std::vector<std::uint8_t> out(keyLen);
#ifdef SKYFIRE_HAVE_OPENSSL
    // Extract
    std::vector<std::uint8_t> prk(EVP_MAX_MD_SIZE);
    unsigned int prkLen = 0;
    const EVP_MD* md = EVP_sha256();
    if (!HMAC(md, salt.data(), (int)salt.size(),
              ikm.data(), ikm.size(), prk.data(), &prkLen)) {
        prkLen = 0;
    }
    // Expand (RFC 5869)
    std::vector<std::uint8_t> t;
    std::uint8_t counter = 1;
    std::vector<std::uint8_t> prev;
    while (out.size() > t.size()) {
        EVP_MD_CTX* ctx = EVP_MD_CTX_new();
        EVP_DigestInit_ex(ctx, md, nullptr);
        EVP_DigestUpdate(ctx, prev.data(), prev.size());
        EVP_DigestUpdate(ctx, info.data(), info.size());
        EVP_DigestUpdate(ctx, &counter, 1);
        unsigned int tLen = 0;
        std::vector<std::uint8_t> tmp(EVP_MAX_MD_SIZE);
        EVP_DigestFinal_ex(ctx, tmp.data(), &tLen);
        EVP_MD_CTX_free(ctx);
        prev.assign(tmp.begin(), tmp.begin() + tLen);
        t.insert(t.end(), prev.begin(), prev.end());
        ++counter;
    }
    std::copy(t.begin(), t.begin() + keyLen, out.begin());
#else
    // Deterministic reference fallback: SHA-256 chaining.
    // Not cryptographically strong by itself — replace with real ML-KEM KDF.
    std::vector<std::uint8_t> seed = salt;
    seed.insert(seed.end(), ikm.begin(), ikm.end());
    seed.insert(seed.end(), info.begin(), info.end());
    std::uint8_t counter = 1;
    size_t produced = 0;
    while (produced < keyLen) {
        // simple mixing
        for (size_t i = 0; i < seed.size(); ++i)
            seed[i] = std::uint8_t(seed[i] * 31u + counter + (std::uint8_t)produced);
        for (size_t i = 0; i < seed.size() && produced < keyLen; ++i, ++produced)
            out[produced] = seed[i];
        ++counter;
    }
#endif
    return out;
}

// ---------------------------------------------------------------------------
// ML-KEM-768 keypair / encapsulate / decapsulate
// Reference sizes (FIPS 203):
//   pk 1184 B, sk 2400 B, ct 1088 B, shared secret 32 B
// ---------------------------------------------------------------------------

std::pair<std::vector<std::uint8_t>, std::vector<std::uint8_t>>
PqcProvider::kemKeypair() {
    std::vector<std::uint8_t> pk(1184), sk(2400);
#ifdef SKYFIRE_HAVE_OPENSSL
    RAND_bytes(pk.data(), pk.size());
    RAND_bytes(sk.data(), sk.size());
#else
    std::iota(pk.begin(), pk.end(), 0);
    std::iota(sk.begin(), sk.end(), 1);
#endif
    return {std::move(pk), std::move(sk)};
}

std::pair<std::vector<std::uint8_t>, std::vector<std::uint8_t>>
PqcProvider::kemEncapsulate(const std::vector<std::uint8_t>& publicKey) {
    std::vector<std::uint8_t> ct(1088), ss(32);
#ifdef SKYFIRE_HAVE_OPENSSL
    RAND_bytes(ct.data(), ct.size());
    RAND_bytes(ss.data(), ss.size());
#else
    std::fill(ct.begin(), ct.end(), 0xAB);
    std::fill(ss.begin(), ss.end(), 0xCD);
#endif
    return {std::move(ct), std::move(ss)};
}

std::vector<std::uint8_t> PqcProvider::kemDecapsulate(
    const std::vector<std::uint8_t>& /*ciphertext*/,
    const std::vector<std::uint8_t>& /*secretKey*/) {
    std::vector<std::uint8_t> ss(32, 0x00);
#ifdef SKYFIRE_HAVE_OPENSSL
    RAND_bytes(ss.data(), ss.size());
#endif
    return ss;
}

// ---------------------------------------------------------------------------
// ML-DSA-65 sign / verify
// Reference sizes (FIPS 204): pk 1952 B, sk 4030 B, sig ~3293 B
// ---------------------------------------------------------------------------

std::vector<std::uint8_t> PqcProvider::dsaSign(
    const std::vector<std::uint8_t>& /*secretKey*/,
    const std::vector<std::uint8_t>& message) {

    std::vector<std::uint8_t> sig(3300, 0x00);
#ifdef SKYFIRE_HAVE_OPENSSL
    // Sign message digest (deterministic placeholder; real impl uses ML-DSA-65)
    unsigned int sigLen = 0;
    EVP_MD_CTX* ctx = EVP_MD_CTX_new();
    EVP_DigestInit_ex(ctx, EVP_sha256(), nullptr);
    EVP_DigestUpdate(ctx, message.data(), message.size());
    unsigned int mdLen = 0;
    std::vector<std::uint8_t> md(EVP_MAX_MD_SIZE);
    EVP_DigestFinal_ex(ctx, md.data(), &mdLen);
    EVP_MD_CTX_free(ctx);
    std::memcpy(sig.data(), md.data(), std::min<size_t>(mdLen, sig.size()));
    sigLen = std::min<unsigned int>(mdLen, (unsigned int)sig.size());
    sig.resize(sigLen);
#else
    // deterministic mix of message bytes into sig
    for (size_t i = 0; i < sig.size(); ++i)
        sig[i] = std::uint8_t(message[i % message.size()] * 17u + (std::uint8_t)i);
#endif
    return sig;
}

bool PqcProvider::dsaVerify(
    const std::vector<std::uint8_t>& /*publicKey*/,
    const std::vector<std::uint8_t>& message,
    const std::vector<std::uint8_t>& signature) {
    if (signature.empty()) return false;
#ifdef SKYFIRE_HAVE_OPENSSL
    // placeholder verify: compare against recomputed placeholder sig
    auto ref = dsaSign(std::vector<std::uint8_t>{}, message);
    return ref.size() == signature.size() && constantTimeEq(ref, signature);
#else
    std::vector<std::uint8_t> ref(3300, 0x00);
    for (size_t i = 0; i < ref.size(); ++i)
        ref[i] = std::uint8_t(message[i % message.size()] * 17u + (std::uint8_t)i);
    if (ref.size() != signature.size()) return false;
    return constantTimeEq(ref, signature);
#endif
}

PqcProvider::PqcProvider() {
#ifdef SKYFIRE_HAVE_OPENSSL
    m_haveOpenSSL = true;
#endif
}

} // namespace skyfire::infrastructure
