#pragma once
#include <string>

namespace VoideEngine {

enum class LogTarget {
    None,
    Console, // std::cerr kullanır (stdout render'ına karışmaz)
    File,
    Both
};

enum class LogLevel {
    Info,
    Warn,
    Error
};

class Logger {
public:
    static void setTarget(LogTarget target, const std::string& filePath = "engine.log");
    static void shutdown();

    static void info(const std::string& message);
    static void warn(const std::string& message);
    static void error(const std::string& message);

private:
    static void log(LogLevel level, const std::string& message);
    static std::string getTimestamp();
};

} // namespace VoideEngine