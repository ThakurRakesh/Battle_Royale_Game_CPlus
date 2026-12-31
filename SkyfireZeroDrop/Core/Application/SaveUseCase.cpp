#include "SaveUseCase.h"

namespace skyfire::application {

SaveUseCase::LoadResult SaveUseCase::loadOrFresh(
    skyfire::domain::ISaveSystem& saveSys) {
    LoadResult result;
    auto opt = saveSys.load();
    if (opt.has_value()) {
        result.data = std::move(*opt);
        result.wasFresh = false;
        result.message = "save.loaded";
        return result;
    }
    // Decryption failure or first launch -> fresh save, keep .bak handled by infra.
    result.data.clear();
    result.wasFresh = true;
    result.message = "save.fresh";
    return result;
}

bool SaveUseCase::save(skyfire::domain::ISaveSystem& saveSys,
                       const std::vector<std::uint8_t>& payload) {
    return saveSys.save(payload);
}

} // namespace skyfire::application
