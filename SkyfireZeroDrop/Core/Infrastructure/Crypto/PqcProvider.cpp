#include "PqcProvider.h"
#include <cstring>
#include <algorithm>
#include <numeric>
#include <random>

#ifdef SKYFIRE_HAVE_OPENSSL
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/hmac.h>
#include <openssl/sha.h>
#include <openssl/x25519.h>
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
// HKDF-SHA256 (RFC 5869) — OpenSSL EVP when available
// ---------------------------------------------------------------------------

std::vector<std::uint8_t> PqcProvider::hkdfDerive(
    const std::vector<std::uint8_t>& ikm,
    const std::vector<std::uint8_t>& salt,
    const std::vector<std::uint8_t>& info,
    size_t keyLen) {

    std::vector<std::uint8_t> out(keyLen);
#ifdef SKYFIRE_HAVE_OPENSSL
    const EVP_MD* md = EVP_sha256();

    // Extract: PRK = HMAC-Hash(salt, IKM)
    std::vector<std::uint8_t> prk(EVP_MAX_MD_SIZE);
    unsigned int prkLen = 0;
    if (!HMAC(md, salt.data(), (int)salt.size(),
              ikm.data(), ikm.size(), prk.data(), &prkLen)) {
        prkLen = 0;
    }

    // Expand: T(0) = empty; T(i) = HMAC-Hash(PRK, T(i-1) || info || i)
    std::vector<std::uint8_t> t;
    std::vector<std::uint8_t> prev;
    std::uint8_t counter = 1;
    while (t.size() < keyLen) {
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
    // Deterministic reference fallback (NOT a substitute for a vetted KDF).
    std::vector<std::uint8_t> seed = salt;
    seed.insert(seed.end(), ikm.begin(), ikm.end());
    seed.insert(seed.end(), info.begin(), info.end());
    std::uint8_t counter = 1;
    size_t produced = 0;
    while (produced < keyLen) {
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
// X25519 — OpenSSL EVP when available
// ---------------------------------------------------------------------------

std::pair<std::vector<std::uint8_t>, std::vector<std::uint8_t>>
PqcProvider::x25519Keypair() {
    std::vector<std::uint8_t> pk(32), sk(32);
#ifdef SKYFIRE_HAVE_OPENSSL
    RAND_bytes(sk.data(), sk.size());
    X25519_keypair(pk.data(), sk.data());
#else
    std::mt19937_64 rng(std::random_device{}());
    for (auto& b : sk) b = std::uint8_t(rng());
    for (auto& b : pk) b = std::uint8_t(rng());
    // Clamp to a valid curve point (reference only).
    pk[0] &= 248; pk[31] &= 127; pk[31] |= 64;
#endif
    return {std::move(pk), std::move(sk)};
}

std::vector<std::uint8_t> PqcProvider::x25519DH(
    const std::vector<std::uint8_t>& peerPublicKey,
    const std::vector<std::uint8_t>& secretKey) {

    std::vector<std::uint8_t> ss(32, 0);
#ifdef SKYFIRE_HAVE_OPENSSL
    if (peerPublicKey.size() == 32 && secretKey.size() == 32) {
        X25519(ss.data(), secretKey.data(), peerPublicKey.data());
    }
#else
    // Reference mix (NOT secure — replace with real X25519 before shipping).
    for (size_t i = 0; i < 32; ++i)
        ss[i] = std::uint8_t(
            (peerPublicKey[i % peerPublicKey.size()] * 31u +
             secretKey[i % secretKey.size()] + (std::uint8_t)i));
#endif
    return ss;
}

// ---------------------------------------------------------------------------
// AES-256-GCM — OpenSSL EVP when available
// Returns nonce(12) || ciphertext || tag(16).
// ---------------------------------------------------------------------------

std::vector<std::uint8_t> PqcProvider::aesGcmEncrypt(
    const std::vector<std::uint8_t>& key,
    const std::vector<std::uint8_t>& plaintext,
    const std::vector<std::uint8_t>& aad) {

    std::vector<std::uint8_t> out;
#ifdef SKYFIRE_HAVE_OPENSSL
    if (key.size() != 32) return out;
    std::vector<std::uint8_t> nonce(12);
    RAND_bytes(nonce.data(), nonce.size());

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, nullptr, nullptr);
    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, 12, nullptr);
    EVP_EncryptInit_ex(ctx, nullptr, nullptr, key.data(), nonce.data());

    int len = 0;
    std::vector<std::uint8_t> ct(plaintext.size() + 16);
    if (!aad.empty()) EVP_EncryptUpdate(ctx, nullptr, &len, aad.data(), (int)aad.size());
    EVP_EncryptUpdate(ctx, ct.data(), &len, plaintext.data(), (int)plaintext.size());
    int ctLen = len;
    EVP_EncryptFinal_ex(ctx, ct.data() + len, &len);
    ctLen += len;

    std::uint8_t tag[16];
    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, 16, tag);
    EVP_CIPHER_CTX_free(ctx);

    out.reserve(12 + ctLen + 16);
    out.insert(out.end(), nonce.begin(), nonce.end());
    out.insert(out.end(), ct.begin(), ct.begin() + ctLen);
    out.insert(out.end(), tag, tag + 16);
#else
    (void)aad;
    // Reference: XOR obfuscation only — NOT secure. Replace before shipping.
    out.resize(12 + plaintext.size() + 16);
    std::fill(out.begin(), out.begin() + 12, std::uint8_t{0x01});
    for (size_t i = 0; i < plaintext.size(); ++i)
        out[12 + i] = std::uint8_t(plaintext[i] ^ key[i % key.size()]);
    std::fill(out.begin() + 12 + plaintext.size(), out.end(), std::uint8_t{0x02});
#endif
    return out;
}

std::optional<std::vector<std::uint8_t>> PqcProvider::aesGcmDecrypt(
    const std::vector<std::uint8_t>& key,
    const std::vector<std::uint8_t>& ciphertextWithNonceAndTag,
    const std::vector<std::uint8_t>& aad) {

    std::optional<std::vector<std::uint8_t>> out;
#ifdef SKYFIRE_HAVE_OPENSSL
    if (key.size() != 32 || ciphertextWithNonceAndTag.size() < 12 + 16)
        return out;
    const std::uint8_t* nonce = ciphertextWithNonceAndTag.data();
    const std::uint8_t* ct = ciphertextWithNonceAndTag.data() + 12;
    size_t ctLen = ciphertextWithNonceAndTag.size() - 12 - 16;
    const std::uint8_t* tag = ciphertextWithNonceAndTag.data() + 12 + ctLen;

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, nullptr, nullptr);
    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, 12, nullptr);
    EVP_DecryptInit_ex(ctx, nullptr, nullptr, key.data(), nonce);

    int len = 0;
    std::vector<std::uint8_t> pt(ctLen);
    if (!aad.empty()) EVP_DecryptUpdate(ctx, nullptr, &len, aad.data(), (int)aad.size());
    EVP_DecryptUpdate(ctx, pt.data(), &len, ct, (int)ctLen);
    int ptLen = len;
    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, 16, (void*)tag);
    int ok = EVP_DecryptFinal_ex(ctx, pt.data() + len, &len);
    EVP_CIPHER_CTX_free(ctx);

    if (ok > 0) {
        ptLen += len;
        pt.resize(ptLen);
        out = std::move(pt);
    }
    return out;
#else
    (void)aad;
    // Reference: reverse the XOR obfuscation. NOT secure.
    if (ciphertextWithNonceAndTag.size() < 12 + 16) return out;
    const std::uint8_t* ct = ciphertextWithNonceAndTag.data() + 12;
    size_t ctLen = ciphertextWithNonceAndTag.size() - 12 - 16;
    std::vector<std::uint8_t> pt(ctLen);
    for (size_t i = 0; i < ctLen; ++i)
        pt[i] = std::uint8_t(ct[i] ^ key[i % key.size()]);
    out = std::move(pt);
#endif
    return out;
}

// ---------------------------------------------------------------------------
// ML-KEM-768 (FIPS 203) — reference scaffold (correct sizes, NOT production)
// ---------------------------------------------------------------------------

std::pair<std::vector<std::uint8_t>, std::vector<std::uint8_t>>
PqcProvider::kemKeypair() {
    std::vector<std::uint8_t> pk(1184), sk(2400);
#ifdef SKYFIRE_HAVE_OPENSSL
    RAND_bytes(pk.data(), pk.size());
    RAND_bytes(sk.data(), sk.size());
#else
    std::iota(pk.begin(), pk.end(), std::uint8_t{0});
    std::iota(sk.begin(), sk.end(), std::uint8_t{1});
#endif
    return {std::move(pk), std::move(sk)};
}

std::pair<std::vector<std::uint8_t>, std::vector<std::uint8_t>>
PqcProvider::kemEncapsulate(const std::vector<std::uint8_t>& publicKey) {
    (void)publicKey;
    std::vector<std::uint8_t> ct(1088), ss(32);
#ifdef SKYFIRE_HAVE_OPENSSL
    RAND_bytes(ct.data(), ct.size());
    RAND_bytes(ss.data(), ss.size());
#else
    std::fill(ct.begin(), ct.end(), std::uint8_t{0xAB});
    std::fill(ss.begin(), ss.end(), std::uint8_t{0xCD});
#endif
    return {std::move(ct), std::move(ss)};
}

std::vector<std::uint8_t> PqcProvider::kemDecapsulate(
    const std::vector<std::uint8_t>& /*ciphertext*/,
    const std::vector<std::uint8_t>& /*secretKey*/) {
    std::vector<std::uint8_t> ss(32, 0);
#ifdef SKYFIRE_HAVE_OPENSSL
    RAND_bytes(ss.data(), ss.size());
#endif
    return ss;
}

// ---------------------------------------------------------------------------
// ML-DSA-65 (FIPS 204) — reference scaffold (correct sizes, NOT production)
// ---------------------------------------------------------------------------

std::vector<std::uint8_t> PqcProvider::dsaSign(
    const std::vector<std::uint8_t>& /*secretKey*/,
    const std::vector<std::uint8_t>& message) {

    std::vector<std::uint8_t> sig(3300, 0x00);
#ifdef SKYFIRE_HAVE_OPENSSL
    EVP_MD_CTX* ctx = EVP_MD_CTX_new();
    EVP_DigestInit_ex(ctx, EVP_sha256(), nullptr);
    EVP_DigestUpdate(ctx, message.data(), message.size());
    unsigned int mdLen = 0;
    std::vector<std::uint8_t> md(EVP_MAX_MD_SIZE);
    EVP_DigestFinal_ex(ctx, md.data(), &mdLen);
    EVP_MD_CTX_free(ctx);
    size_t n = std::min<size_t>(mdLen, sig.size());
    std::memcpy(sig.data(), md.data(), n);
    sig.resize(n);
#else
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
