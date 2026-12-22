#include "nexus/infra/FileLogger.hpp"
#include <chrono>
#include <ctime>
#include <iomanip>

namespace nexus::infra {

    FileLogger::FileLogger(const std::string& filePath)
        : file_(filePath, std::ios::app) {
    }

    void FileLogger::log(core::LogLevel level, std::string_view module, std::string_view message) {
        std::lock_guard<std::mutex> lock(mtx_);
        if (!file_.is_open()) return;

        auto now = std::chrono::system_clock::now();
        std::time_t now_c = std::chrono::system_clock::to_time_t(now);
        std::tm tm_buf{};
#ifdef _WIN32
        localtime_s(&tm_buf, &now_c);
#else
        localtime_r(&now_c, &tm_buf);
#endif

        const char* tag = "[INFO]";
        if (level == core::LogLevel::Warn) tag = "[WARN]";
        else if (level == core::LogLevel::Error) tag = "[ERR ]";

        file_ << "[" << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S") << "] "
            << tag << " [" << module << "] " << message << std::endl;
    }

}