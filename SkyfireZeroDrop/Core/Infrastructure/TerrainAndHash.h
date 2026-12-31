#pragma once
#ifndef SKYFIRE_INFRA_TERRAIN_AND_HASH_H
#define SKYFIRE_INFRA_TERRAIN_AND_HASH_H

#include <cstdint>
#include <vector>
#include "Domain/Types.h"

namespace skyfire::infrastructure {

/// Spatial hash grid with 16 m cells for AABBs + temp barriers.
class SpatialHashGrid {
public:
    static constexpr float kCellSize = 16.f;

    SpatialHashGrid() = default;

    /// Insert an AABB (min, max) with a user token.
    void insert(std::uint64_t token, const domain::Vec3& min,
                const domain::Vec3& max);

    /// Query potentially overlapping tokens for an AABB.
    std::vector<std::uint64_t> query(const domain::Vec3& min,
                                     const domain::Vec3& max) const;

    void clear();

private:
    struct CellKey {
        int32_t cx, cz;
        bool operator==(const CellKey& o) const { return cx == o.cx && cz == o.cz; }
    };
    struct CellKeyHash {
        std::size_t operator()(const CellKey& k) const {
            return (std::size_t)(std::uint32_t)k.cx * 7919u ^
                   (std::size_t)(std::uint32_t)k.cz;
        }
    };

    struct Entry { std::uint64_t token; domain::Vec3 min, max; };
    std::vector<Entry> m_cells[1];  // placeholder; use hash map in impl
    // Simplified: flat vector of all entries, brute-force query for deterministic simplicity.
    std::vector<Entry> m_entries;
};

/// Terrain height: harmonic sine/cosine function of (x, z, mapSeed).
/// Deterministic — no noise library needed.
class Terrain {
public:
    explicit Terrain(std::uint32_t mapSeed);

    /// Sample height at (x, z).
    float sampleHeight(float x, float z) const;

    std::uint32_t mapSeed() const { return m_mapSeed; }

private:
    std::uint32_t m_mapSeed;
};

} // namespace skyfire::infrastructure
#endif
