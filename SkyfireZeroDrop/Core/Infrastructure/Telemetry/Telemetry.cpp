#include "Telemetry.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <sstream>
#include <iomanip>

namespace fs = std::filesystem;

namespace skyfire::infrastructure {

namespace {
std::tm localTimeSafe(std::time_t t) {
    std::tm out{};
#if defined(_WIN32)
    localtime_s(&out, &t);
#else
    localtime_r(&t, &out);
#endif
    return out;
}
} // namespace

Telemetry::Telemetry() = default;
Telemetry::~Telemetry() { shutdown(); }

void Telemetry::init(const std::string& logDir) {
    m_logDir = logDir;
    fs::create_directories(logDir);

    // Create new file with timestamp
    std::time_t now = std::time(nullptr);
    std::tm tm = localTimeSafe(now);
    char fname[256];
    std::strftime(fname, sizeof(fname), "telemetry_%Y%m%d_%H%M%S.csv", &tm);
    m_currentFile = (fs::path(logDir) / fname).string();

    // Write header
    FILE* f = nullptr;
#if defined(_WIN32)
    fopen_s(&f, m_currentFile.c_str(), "w");
#else
    f = fopen(m_currentFile.c_str(), "w");
#endif
    if (f) {
        fprintf(f, "timestamp,event_type,fields\n");
        fclose(f);
    }
    m_initialized = true;
}

void Telemetry::shutdown() {
    if (m_initialized) flushBuffer();
    m_initialized = false;
}

void Telemetry::logEvent(const std::string& eventType,
                         const std::vector<std::pair<std::string, std::string>>& fields) {
    if (!m_initialized) return;

    std::time_t now = std::time(nullptr);
    std::tm tm = localTimeSafe(now);
    char ts[64];
    std::strftime(ts, sizeof(ts), "%Y-%m-%dT%H:%M:%S", &tm);

    std::stringstream ss;
    ss << ts << ',' << eventType << ',';
    for (size_t i = 0; i < fields.size(); ++i) {
        if (i) ss << ';';
        ss << fields[i].first << ':' << fields[i].second;
    }
    ss << '\n';

    std::lock_guard<std::mutex> lock(m_mutex);
    m_buffer.push_back(ss.str());
    if (m_buffer.size() >= kFlushThreshold) flushBuffer();
}

void Telemetry::flushBuffer() {
    if (m_buffer.empty()) return;

    FILE* f = nullptr;
#if defined(_WIN32)
    fopen_s(&f, m_currentFile.c_str(), "a");
#else
    f = fopen(m_currentFile.c_str(), "a");
#endif
    if (!f) return;

    for (const auto& line : m_buffer) {
        fwrite(line.c_str(), 1, line.size(), f);
    }
    fclose(f);
    m_buffer.clear();

    rotateIfNeeded();
}

void Telemetry::rotateIfNeeded() {
    fs::path p(m_currentFile);
    if (!fs::exists(p)) return;
    if (fs::file_size(p) < kMaxFileSize) return;

    // Rotate: rename current to .old, create new
    std::time_t now = std::time(nullptr);
    std::tm tm = localTimeSafe(now);
    char fname[256];
    std::strftime(fname, sizeof(fname), "telemetry_%Y%m%d_%H%M%S.csv", &tm);
    m_currentFile = (fs::path(m_logDir) / fname).string();

    FILE* f = nullptr;
#if defined(_WIN32)
    fopen_s(&f, m_currentFile.c_str(), "w");
#else
    f = fopen(m_currentFile.c_str(), "w");
#endif
    if (f) {
        fprintf(f, "timestamp,event_type,fields\n");
        fclose(f);
    }
}

bool Telemetry::exportCsv(const std::string& outputPath) {
    // Copy current + rotated files into a single export
    std::vector<fs::path> files;
    for (auto& entry : fs::directory_iterator(m_logDir)) {
        if (entry.path().extension() == ".csv")
            files.push_back(entry.path());
    }
    std::sort(files.begin(), files.end());

    FILE* out = nullptr;
#if defined(_WIN32)
    fopen_s(&out, outputPath.c_str(), "w");
#else
    out = fopen(outputPath.c_str(), "w");
#endif
    if (!out) return false;

    bool first = true;
    for (const auto& fpath : files) {
        FILE* in = nullptr;
#if defined(_WIN32)
        fopen_s(&in, fpath.string().c_str(), "r");
#else
        in = fopen(fpath.string().c_str(), "r");
#endif
        if (!in) continue;

        char buf[4096];
        while (fgets(buf, sizeof(buf), in)) {
            if (first && buf[0] == 't') { // header
                fwrite(buf, 1, strlen(buf), out);
                first = false;
                continue;
            }
            fwrite(buf, 1, strlen(buf), out);
        }
        fclose(in);
    }
    fclose(out);
    return true;
}

} // namespace skyfire::infrastructure
