#pragma once
#ifndef SKYFIRE_INFRA_SAVE_SYSTEM_H
#define SKYFIRE_INFRA_SAVE_SYSTEM_H

#include <cstdint>
#include <vector>
#include <optional>
#include <string>
#include "Domain/ISaveSystem.h"

namespace skyfire::infrastructure {

/// Save system implementation: AES-256-GCM + HMAC-SHA256.
/// Uses Android Keystore / Windows DPAPI behind an abstraction.
/// Location: persistentDataPath/save.json. Schema version + migrations.
class SaveSystem : public domain::ISaveSystem {
public:
    explicit SaveSystem(std::string saveFilePath);
    ~SaveSystem() override = default;

    std::optional<std::vector<std::uint8_t>> load() override;
    bool save(const std::vector<std::uint8_t>& payload) override;
    std::uint32_t schemaVersion() const override;

private:
    std::string m_saveFilePath;
    static constexpr std::uint32_t kSchemaVersion = 1;

    bool encryptAndWrite(const std::vector<std::uint8_t>& plaintext);
    std::optional<std::vector<std::uint8_t>> readAndDecrypt();
    void rotateBackups();
};

} // namespace skyfire::infrastructure
#endif
