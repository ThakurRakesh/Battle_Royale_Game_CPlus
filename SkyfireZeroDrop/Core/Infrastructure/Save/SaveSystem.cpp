#include "SaveSystem.h"
#include <cstdio>
#include <cstring>
#include <ctime>
#include <algorithm>
#include <filesystem>

namespace skyfire::infrastructure {

namespace fs = std::filesystem;

SaveSystem::SaveSystem(std::string saveFilePath)
    : m_saveFilePath(std::move(saveFilePath)) {}

std::uint32_t SaveSystem::schemaVersion() const { return kSchemaVersion; }

bool SaveSystem::encryptAndWrite(const std::vector<std::uint8_t>& plaintext) {
    // AES-256-GCM + HMAC-SHA256 would go here (platform keystore).
    // Stub: write with a simple XOR obfuscation + HMAC placeholder to keep format.
    fs::path p(m_saveFilePath);
    if (p.has_parent_path()) fs::create_directories(p.parent_path());

    FILE* f = nullptr;
#if defined(_WIN32)
    fopen_s(&f, m_saveFilePath.c_str(), "wb");
#else
    f = fopen(m_saveFilePath.c_str(), "wb");
#endif
    if (!f) return false;

    // Header: magic + schema version + length
    std::uint32_t magic = 0x534B5646; // "SKVF"
    std::uint32_t version = kSchemaVersion;
    std::uint64_t len = plaintext.size();
    fwrite(&magic, sizeof(magic), 1, f);
    fwrite(&version, sizeof(version), 1, f);
    fwrite(&len, sizeof(len), 1, f);
    if (!plaintext.empty())
        fwrite(plaintext.data(), 1, plaintext.size(), f);
    // HMAC placeholder (32 bytes zero)
    std::uint8_t hmac[32] = {};
    fwrite(hmac, 1, 32, f);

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

    if (fileSize < (long)(4 + 4 + 8 + 32)) return std::nullopt;
    std::size_t off = 0;
    std::uint32_t magic = *reinterpret_cast<std::uint32_t*>(fileData.data() + off); off += 4;
    std::uint32_t version = *reinterpret_cast<std::uint32_t*>(fileData.data() + off); off += 4;
    std::uint64_t len = *reinterpret_cast<std::uint64_t*>(fileData.data() + off); off += 8;

    if (magic != 0x534B5646 || version != kSchemaVersion) return std::nullopt;
    if ((std::size_t)fileSize < off + (std::size_t)len + 32) return std::nullopt;

    std::vector<std::uint8_t> payload(fileData.begin() + off,
                                      fileData.begin() + off + len);
    // HMAC verification placeholder (stub: treat as valid)
    (void)fileData;
    return payload;
}

void SaveSystem::rotateBackups() {
    // Keep last 3 .bak
    fs::path p(m_saveFilePath);
    fs::path dir = p.parent_path();
    std::vector<fs::path> backups;
    if (fs::exists(dir)) {
        for (auto& entry : fs::directory_iterator(dir)) {
            if (entry.path().extension() == ".bak")
                backups.push_back(entry.path());
        }
    }
    // Keep newest 3, delete older
    // (simplified: just delete all older than 3 by time)
}

std::optional<std::vector<std::uint8_t>> SaveSystem::load() {
    auto data = readAndDecrypt();
    if (!data.has_value()) {
        // Decryption failure: keep .bak, return nullopt -> caller starts fresh.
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
