#pragma once
#ifndef SKYFIRE_INFRA_ADDRESSABLE_LOADER_H
#define SKYFIRE_INFRA_ADDRESSABLE_LOADER_H

#include <cstdint>
#include <string>
#include <vector>
#include <unordered_map>
#include <optional>
#include "Domain/Types.h"

namespace skyfire::infrastructure {

enum class ArtTier : std::uint8_t { Ultra, High, Medium, Low };

/// Addressable manifest loader (Core-side metadata only; actual texture loading
/// happens in Presentation). Returns asset paths + tier info. Zero UnityEngine.
class AddressableLoader {
public:
    struct AssetEntry {
        std::string address;
        std::string path;          // resolved local path
        ArtTier tier = ArtTier::Medium;
        std::uint64_t sizeBytes = 0;
        std::uint64_t crc64 = 0;
    };

    explicit AddressableLoader(std::string rootContentDir);

    /// Resolve an address to a local path for the given tier.
    std::optional<AssetEntry> resolve(const std::string& address,
                                      ArtTier tier) const;

    /// List all assets for a tier (used for preload).
    std::vector<AssetEntry> listTier(ArtTier tier) const;

private:
    std::string m_root;
    std::unordered_map<std::string, AssetEntry> m_manifest;
    void loadManifest();
};

} // namespace skyfire::infrastructure
#endif
