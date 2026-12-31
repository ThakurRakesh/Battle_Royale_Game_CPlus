#pragma once
#ifndef SKYFIRE_APPLICATION_SAVE_USE_CASE_H
#define SKYFIRE_APPLICATION_SAVE_USE_CASE_H

#include <cstdint>
#include <vector>
#include "Domain/Types.h"
#include "Domain/ISaveSystem.h"

namespace skyfire::application {

/// Use case: load or create save. Handles decryption failure -> .bak + fresh.
class SaveUseCase {
public:
    struct LoadResult {
        std::vector<std::uint8_t> data;
        bool wasFresh = false;
        std::string message;  // localization key for UI
    };

    /// Attempt load; on failure create fresh and keep .bak.
    static LoadResult loadOrFresh(skyfire::domain::ISaveSystem& saveSys);

    static bool save(skyfire::domain::ISaveSystem& saveSys,
                     const std::vector<std::uint8_t>& payload);
};

} // namespace skyfire::application
#endif
