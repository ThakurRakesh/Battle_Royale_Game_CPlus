#pragma once
#ifndef SKYFIRE_DOMAIN_ILOCALIZATION_H
#define SKYFIRE_DOMAIN_ILOCALIZATION_H

#include <cstdint>
#include <string>
#include <optional>

namespace skyfire::domain {

/// String table service. English only in v1. Missing key -> English + log.
/// No hardcoded text in presentation.
struct ILocalization {
    virtual ~ILocalization() = default;

    /// Lookup localized string by key.
    virtual std::string get(const std::string& key) const = 0;

    /// Lookup with fallback default if key missing.
    virtual std::string getOrDefault(const std::string& key,
                                     const std::string& fallback) const = 0;

    /// Current language code.
    virtual std::string language() const = 0;
};

} // namespace skyfire::domain
#endif
