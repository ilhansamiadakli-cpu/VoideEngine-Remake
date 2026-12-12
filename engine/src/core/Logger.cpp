#include "Logger.hpp"

#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace VoideEngine {

namespace {
    LogTarget s_target = LogTarget::None;
    std::ofstream s_logFile;
}

void Logger::setTarget(LogTarget target, const std::string& filePath) {
    s_target = target;

    if (s_logFile.is_open()) {
        s_logFile.close();
    }

    if (target == LogTarget::File || target == LogTarget::Both) {
        // std::ios::trunc -> Her çalıştırmada eski logu temizler.
        // Üstüne eklemek istersen std::ios::app yapabilirsin.
        s_logFile.open(filePath, std::ios::out | std::ios::trunc);
    }
}

void Logger::shutdown() {
    if (s_logFile.is_open()) {
        s_logFile.flush();
        s_logFile.close();
    }
    s_target = LogTarget::None;
}

void Logger::info(const std::string& message)  { log(LogLevel::Info, message); }
void Logger::warn(const std::string& message)  { log(LogLevel::Warn, message); }
void Logger::error(const std::string& message) { log(LogLevel::Error, message); }

void Logger::log(LogLevel level, const std::string& message) {
    if (s_target == LogTarget::None) return;

    const char* levelStr = "INFO";
    if (level == LogLevel::Warn)  levelStr = "WARN";
    if (level == LogLevel::Error) levelStr = "ERROR";

    std::string formatted = "[" + getTimestamp() + "] [" + levelStr + "] " + message + "\n";

    if ((s_target == LogTarget::Console || s_target == LogTarget::Both)) {
        std::cerr << formatted << std::flush;
    }

    if ((s_target == LogTarget::File || s_target == LogTarget::Both) && s_logFile.is_open()) {
        s_logFile << formatted << std::flush; // Çökme anında veri kaybını önler
    }
}

std::string Logger::getTimestamp() {
    auto now = std::chrono::system_clock::now();
    std::time_t nowTime = std::chrono::system_clock::to_time_t(now);
    std::tm localTm{};
    localtime_r(&nowTime, &localTm); // POSIX thread-safe

    std::ostringstream oss;
    oss << std::put_time(&localTm, "%H:%M:%S");
    return oss.str();
}

} // namespace VoideEngine