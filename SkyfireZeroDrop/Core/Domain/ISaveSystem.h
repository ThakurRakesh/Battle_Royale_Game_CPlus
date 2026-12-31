#pragma once
#ifndef SKYFIRE_DOMAIN_ISAVE_SYSTEM_H
#define SKYFIRE_DOMAIN_ISAVE_SYSTEM_H

#include <cstdint>
#include <cstddef>
#include <string>
#include <vector>
#include <optional>
#include "Types.h"

namespace skyfire::domain {

/// Save system: AES-256-GCM + HMAC-SHA256. Android Keystore / Win DPAPI.
/// Location: persistentDataPath/save.json. Schema version + migrations.
struct ISaveSystem {
    virtual ~ISaveSystem() = default;

    /// Load save. Returns nullopt on first launch or unrecoverable error
    /// (caller should start fresh + keep .bak).
    virtual std::optional<std::vector<std::uint8_t>> load() = 0;

    /// Save (write once in Rewards state).
    virtual bool save(const std::vector<std::uint8_t>& payload) = 0;

    /// Current schema version.
    virtual std::uint32_t schemaVersion() const = 0;
};

} // namespace skyfire::domain
#endif
