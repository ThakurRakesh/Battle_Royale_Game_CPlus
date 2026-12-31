#include "SaveSystem.h"
#include <cstdio>
#include <cstring>
#include <ctime>
#include <algorithm>
#include <filesystem>

#ifdef SKYFIRE_HAVE_OPENSSL
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/hmac.h>
#include <openssl/sha.h>
#endif

namespace skyfire::infrastructure {

namespace fs = std::filesystem;

// ---------------------------------------------------------------------------
// Crypto helpers (OpenSSL EVP)
// ---------------------------------------------------------------------------

static std::vector<std::uint8_t> getOrCreateKey() {
    // In production: derive from platform keystore (Android Keystore / Win DPAPI).
    // Here: deterministic placeholder for reproducibility.
    std::vector<std::uint8_t> key(32);
    for (size_t i = 0; i < key.size(); ++i) key[i] = std::uint8_t(i * 7 + 0x13);
    return key;
}

static bool aesGcmEncrypt(const std::vector<std::uint8_t>& key,
                          const std::vector<std::uint8_t>& plaintext,
                          const std::vector<std::uint8_t>& aad,
                          std::vector<std::uint8_t>& outCiphertext,
                          std::vector<std::uint8_t>& outNonce,
                          std::vector<std::uint8_t>& outTag) {
#ifdef SKYFIRE_HAVE_OPENSSL
    if (key.size() != 32) return false;
    outNonce.resize(12);
    RAND_bytes(outNonce.data(), 12);
    outTag.resize(16);

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, nullptr, nullptr);
    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, 12, nullptr);
    EVP_EncryptInit_ex(ctx, nullptr, nullptr, key.data(), outNonce.data());

    int len = 0;
    outCiphertext.resize(plaintext.size() + 16);
    if (!aad.empty())
        EVP_EncryptUpdate(ctx, nullptr, &len, aad.data(), (int)aad.size());
    EVP_EncryptUpdate(ctx, outCiphertext.data(), &len, plaintext.data(),
                      (int)plaintext.size());
    int ctLen = len;
    EVP_EncryptFinal_ex(ctx, outCiphertext.data() + len, &len);
    ctLen += len;
    outCiphertext.resize(ctLen);

    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, 16, outTag.data());
    EVP_CIPHER_CTX_free(ctx);
    return true;
#else
    (void)aad;
    // Deterministic fallback (NOT secure — replace before shipping).
    outNonce.assign(12, 0x01);
    outTag.assign(16, 0x02);
    outCiphertext = plaintext;
    for (size_t i = 0; i < outCiphertext.size(); ++i)
        outCiphertext[i] ^= key[i % key.size()];
    return true;
#endif
}

static bool aesGcmDecrypt(const std::vector<std::uint8_t>& key,
                          const std::vector<std::uint8_t>& ciphertext,
                          const std::vector<std::uint8_t>& nonce,
                          const std::vector<std::uint8_t>& tag,
                          const std::vector<std::uint8_t>& aad,
                          std::vector<std::uint8_t>& outPlaintext) {
#ifdef SKYFIRE_HAVE_OPENSSL
    if (key.size() != 32 || nonce.size() != 12 || tag.size() != 16)
        return false;
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, nullptr, nullptr);
    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, 12, nullptr);
    EVP_DecryptInit_ex(ctx, nullptr, nullptr, key.data(), nonce.data());

    int len = 0;
    outPlaintext.resize(ciphertext.size());
    if (!aad.empty())
        EVP_DecryptUpdate(ctx, nullptr, &len, aad.data(), (int)aad.size());
    EVP_DecryptUpdate(ctx, outPlaintext.data(), &len, ciphertext.data(),
                      (int)ciphertext.size());
    int ptLen = len;
    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, 16, (void*)tag.data());
    int ok = EVP_DecryptFinal_ex(ctx, outPlaintext.data() + len, &len);
    EVP_CIPHER_CTX_free(ctx);
    if (ok <= 0) return false;
    ptLen += len;
    outPlaintext.resize(ptLen);
    return true;
#else
    (void)nonce;
    (void)tag;
    (void)aad;
    outPlaintext = ciphertext;
    for (size_t i = 0; i < outPlaintext.size(); ++i)
        outPlaintext[i] ^= key[i % key.size()];
    return true;
#endif
}

static std::vector<std::uint8_t> hmacSha256(const std::vector<std::uint8_t>& key,
                                            const std::vector<std::uint8_t>& data) {
    std::vector<std::uint8_t> out(32);
#ifdef SKYFIRE_HAVE_OPENSSL
    unsigned int len = 0;
    HMAC(EVP_sha256(), key.data(), (int)key.size(),
         data.data(), data.size(), out.data(), &len);
    out.resize(len);
#else
    // Deterministic fallback
    for (size_t i = 0; i < 32; ++i)
        out[i] = std::uint8_t(key[i % key.size()] ^ data[i % data.size()]);
#endif
    return out;
}

static bool constantTimeEq(const std::vector<std::uint8_t>& a,
                           const std::vector<std::uint8_t>& b) {
    if (a.size() != b.size()) return false;
    std::uint8_t diff = 0;
    for (size_t i = 0; i < a.size(); ++i) diff |= a[i] ^ b[i];
    return diff == 0;
}

// ---------------------------------------------------------------------------
// SaveSystem
// ---------------------------------------------------------------------------

SaveSystem::SaveSystem(std::string saveFilePath)
    : m_saveFilePath(std::move(saveFilePath)) {}

std::uint32_t SaveSystem::schemaVersion() const { return kSchemaVersion; }

bool SaveSystem::encryptAndWrite(const std::vector<std::uint8_t>& plaintext) {
    fs::path p(m_saveFilePath);
    if (p.has_parent_path()) fs::create_directories(p.parent_path());

    FILE* f = nullptr;
#if defined(_WIN32)
    fopen_s(&f, m_saveFilePath.c_str(), "wb");
#else
    f = fopen(m_saveFilePath.c_str(), "wb");
#endif
    if (!f) return false;

    // Key for this save (in production: wrapped by platform keystore).
    auto key = getOrCreateKey();

    // AAD = schema version + timestamp (for context binding).
    std::vector<std::uint8_t> aad(8);
    std::time_t ts = std::time(nullptr);
    std::memcpy(aad.data(), &kSchemaVersion, 4);
    std::memcpy(aad.data() + 4, &ts, 4);

    std::vector<std::uint8_t> ct, nonce, tag;
    if (!aesGcmEncrypt(key, plaintext, aad, ct, nonce, tag)) {
        fclose(f);
        return false;
    }

    // File format:
    // [magic:4][version:4][timestamp:8][nonce:12][ct_len:8][ct][tag:16][hmac:32]
    std::uint32_t magic = 0x534B5646;  // "SKVF"
    fwrite(&magic, 4, 1, f);
    fwrite(&kSchemaVersion, 4, 1, f);
    fwrite(&ts, 8, 1, f);
    fwrite(nonce.data(), 1, nonce.size(), f);
    std::uint64_t ctLen = ct.size();
    fwrite(&ctLen, 8, 1, f);
    fwrite(ct.data(), 1, ct.size(), f);
    fwrite(tag.data(), 1, tag.size(), f);

    // HMAC over everything from magic to tag (inclusive).
    std::vector<std::uint8_t> hmacInput;
    hmacInput.insert(hmacInput.end(), (std::uint8_t*)&magic,
                     (std::uint8_t*)&magic + 4);
    hmacInput.insert(hmacInput.end(), (std::uint8_t*)&kSchemaVersion,
                     (std::uint8_t*)&kSchemaVersion + 4);
    hmacInput.insert(hmacInput.end(), (std::uint8_t*)&ts,
                     (std::uint8_t*)&ts + 8);
    hmacInput.insert(hmacInput.end(), nonce.begin(), nonce.end());
    hmacInput.insert(hmacInput.end(), (std::uint8_t*)&ctLen,
                     (std::uint8_t*)&ctLen + 8);
    hmacInput.insert(hmacInput.end(), ct.begin(), ct.end());
    hmacInput.insert(hmacInput.end(), tag.begin(), tag.end());

    auto hmac = hmacSha256(key, hmacInput);
    fwrite(hmac.data(), 1, hmac.size(), f);

    fclose(f);
    return true;
}

std::optional<std::vector<std::uint8_t>> SaveSystem::readAndDecrypt() {
    FILE* f = nullptr;
#if defined(_WIN32)
    fopen_s(&f, m_saveFilePath.c_str(), "rb");
#else
    f = fopen(m_saveFilePath.c_str(), "rb");
#endif
    if (!f) return std::nullopt;

    fseek(f, 0, SEEK_END);
    long fileSize = ftell(f);
    fseek(f, 0, SEEK_SET);

    std::vector<std::uint8_t> fileData(fileSize);
    fread(fileData.data(), 1, fileSize, f);
    fclose(f);

    // Minimum: magic(4) + version(4) + ts(8) + nonce(12) + ct_len(8) + tag(16) + hmac(32) = 84
    if (fileSize < 84) return std::nullopt;

    auto key = getOrCreateKey();
    size_t off = 0;

    auto read = [&](void* dst, size_t sz) -> bool {
        if (off + sz > fileData.size()) return false;
        std::memcpy(dst, fileData.data() + off, sz);
        off += sz;
        return true;
    };

    std::uint32_t magic, version;
    std::uint64_t ts, ctLen;
    if (!read(&magic, 4)) return std::nullopt;
    if (!read(&version, 4)) return std::nullopt;
    if (!read(&ts, 8)) return std::nullopt;
    if (magic != 0x534B5646 || version != kSchemaVersion) return std::nullopt;

    std::vector<std::uint8_t> nonce(12);
    if (!read(nonce.data(), 12)) return std::nullopt;
    if (!read(&ctLen, 8)) return std::nullopt;
    if (ctLen > (size_t)fileSize) return std::nullopt;

    std::vector<std::uint8_t> ct(ctLen);
    if (!read(ct.data(), ctLen)) return std::nullopt;

    std::vector<std::uint8_t> tag(16);
    if (!read(tag.data(), 16)) return std::nullopt;

    std::vector<std::uint8_t> hmac(32);
    if (!read(hmac.data(), 32)) return std::nullopt;

    // Verify HMAC
    std::vector<std::uint8_t> hmacInput;
    hmacInput.insert(hmacInput.end(), (std::uint8_t*)&magic,
                     (std::uint8_t*)&magic + 4);
    hmacInput.insert(hmacInput.end(), (std::uint8_t*)&version,
                     (std::uint8_t*)&version + 4);
    hmacInput.insert(hmacInput.end(), (std::uint8_t*)&ts,
                     (std::uint8_t*)&ts + 8);
    hmacInput.insert(hmacInput.end(), nonce.begin(), nonce.end());
    hmacInput.insert(hmacInput.end(), (std::uint8_t*)&ctLen,
                     (std::uint8_t*)&ctLen + 8);
    hmacInput.insert(hmacInput.end(), ct.begin(), ct.end());
    hmacInput.insert(hmacInput.end(), tag.begin(), tag.end());

    auto expectedHmac = hmacSha256(key, hmacInput);
    if (!constantTimeEq(hmac, expectedHmac)) return std::nullopt;

    // AAD same as encrypt
    std::vector<std::uint8_t> aad(8);
    std::memcpy(aad.data(), &version, 4);
    std::memcpy(aad.data() + 4, &ts, 4);

    std::vector<std::uint8_t> plaintext;
    if (!aesGcmDecrypt(key, ct, nonce, tag, aad, plaintext))
        return std::nullopt;

    return plaintext;
}

void SaveSystem::rotateBackups() {
    // Keep last 3 .bak files
    fs::path p(m_saveFilePath);
    fs::path dir = p.parent_path();
    std::vector<fs::path> backups;
    if (fs::exists(dir)) {
        for (auto& entry : fs::directory_iterator(dir)) {
            if (entry.path().extension() == ".bak")
                backups.push_back(entry.path());
        }
    }
    // Sort by name (timestamp suffix), delete excess
    std::sort(backups.begin(), backups.end());
    while (backups.size() > 3) {
        fs::remove(backups.front());
        backups.erase(backups.begin());
    }
}

std::optional<std::vector<std::uint8_t>> SaveSystem::load() {
    auto data = readAndDecrypt();
    if (!data.has_value()) {
        // Decryption failure or first launch -> keep .bak, return nullopt
        rotateBackups();
        try {
            fs::path p(m_saveFilePath);
            if (fs::exists(p)) {
                auto ts = std::time(nullptr);
                fs::path bak = p;
                bak += ".bak." + std::to_string(ts);
                fs::rename(p, bak);
            }
        } catch (...) {}
        return std::nullopt;
    }
    return data;
}

bool SaveSystem::save(const std::vector<std::uint8_t>& payload) {
    return encryptAndWrite(payload);
}

} // namespace skyfire::infrastructure
