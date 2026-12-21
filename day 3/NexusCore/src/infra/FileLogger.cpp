#include "nexus/infra/FileLogger.hpp"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace nexus::infra {

namespace {
std::string timestampNow() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

const char* levelTag(core::LogLevel level) {
    switch (level) {
        case core::LogLevel::Info:  return "INFO";
        case core::LogLevel::Warn:  return "WARN";
        case core::LogLevel::Error: return "ERROR";
    }
    return "INFO";
}
} 

FileLogger::FileLogger(const std::string& filePath)
    : out_(filePath, std::ios::app) {
    if (!out_.is_open()) {
        throw std::runtime_error("Не удалось открыть файл журнала: " + filePath);
    }
}

void FileLogger::log(core::LogLevel level, std::string_view module,
                     std::string_view message) {
    std::lock_guard<std::mutex> lock(mtx_);
    out_ << '[' << timestampNow() << "] ["
         << levelTag(level) << "] [" << module << "] "
         << message << '\n';
    out_.flush(); 
}

} 