#pragma once
#ifndef SKYFIRE_INFRA_TELEMETRY_H
#define SKYFIRE_INFRA_TELEMETRY_H

#include <cstdint>
#include <string>
#include <vector>
#include <mutex>

namespace skyfire::infrastructure {

/// Local telemetry CSV writer. Events per §13.3:
/// match_start, match_end, death, weapon_fire, skill_use, loot_pickup,
/// bot_difficulty, luck_royale_spin, fragment_earned
/// Rotates at 10 MB. Manual export only. No upload.
class Telemetry {
public:
    Telemetry();
    ~Telemetry();

    void init(const std::string& logDir);
    void shutdown();

    /// Log an event (thread-safe, non-blocking).
    void logEvent(const std::string& eventType,
                  const std::vector<std::pair<std::string, std::string>>& fields);

    /// Export CSV to a user-chosen path (manual).
    bool exportCsv(const std::string& outputPath);

private:
    void rotateIfNeeded();
    void flushBuffer();

    std::string m_logDir;
    std::string m_currentFile;
    std::vector<std::string> m_buffer;
    std::mutex m_mutex;
    bool m_initialized = false;
    static constexpr size_t kMaxFileSize = 10 * 1024 * 1024; // 10 MB
    static constexpr size_t kFlushThreshold = 100;
};

} // namespace skyfire::infrastructure
#endif
