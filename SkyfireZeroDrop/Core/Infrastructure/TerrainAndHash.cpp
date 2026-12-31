#include "TerrainAndHash.h"
#include <cmath>
#include <algorithm>

namespace skyfire::infrastructure {

// ---------------------------------------------------------------------------
// SpatialHashGrid (brute-force deterministic; cell indexing via m_entries)
// ---------------------------------------------------------------------------

void SpatialHashGrid::insert(std::uint64_t token,
                             const domain::Vec3& min,
                             const domain::Vec3& max) {
    m_entries.push_back({token, min, max});
}

std::vector<std::uint64_t> SpatialHashGrid::query(
    const domain::Vec3& min, const domain::Vec3& max) const {

    std::vector<std::uint64_t> result;
    result.reserve(m_entries.size());
    for (const auto& e : m_entries) {
        bool overlap = !(e.max.x < min.x || e.min.x > max.x ||
                         e.max.z < min.z || e.min.z > max.z ||
                         e.max.y < min.y || e.min.y > max.y);
        if (overlap) result.push_back(e.token);
    }
    return result;
}

void SpatialHashGrid::clear() { m_entries.clear(); }

// ---------------------------------------------------------------------------
// Terrain: harmonic heightfield
// ---------------------------------------------------------------------------

Terrain::Terrain(std::uint32_t mapSeed) : m_mapSeed(mapSeed) {}

float Terrain::sampleHeight(float x, float z) const {
    // Deterministic harmonic sum seeded by mapSeed.
    float s = static_cast<float>(m_mapSeed) * 0.001f;
    float h = 0.f;
    h += 20.f * std::sinf(x * 0.005f + s);
    h += 15.f * std::cosf(z * 0.005f + s * 0.7f);
    h += 10.f * std::sinf((x + z) * 0.003f + s * 1.3f);
    h += 5.f * std::cosf(x * 0.01f - z * 0.01f + s * 2.1f);
    // Clamp to playable band
    if (h < 0.f) h = 0.f;
    if (h > 200.f) h = 200.f;
    return h;
}

} // namespace skyfire::infrastructure
