#include "Logger.h"
#include <spdlog/sinks/basic_file_sink.h>
#include <filesystem>

namespace ChetReplay {

std::shared_ptr<spdlog::logger> Logger::logger_ = nullptr;

void Logger::initialize()
{
    try {
        const auto path = std::filesystem::temp_directory_path() / "ChetReplay.log";
        logger_ = spdlog::basic_logger_mt("chetlogger", path.string());
        logger_->set_level(spdlog::level::info);
        logger_->flush_on(spdlog::level::info);
        logger_->info("ChetReplay started");
    } catch (const std::exception &ex) {
        (void)ex;
    }
}

std::shared_ptr<spdlog::logger> Logger::instance()
{
    return logger_;
}

} // namespace ChetReplay
