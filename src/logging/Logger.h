#pragma once

#include <memory>
#include <spdlog/logger.h>

namespace ChetReplay {

class Logger
{
public:
    static void initialize();
    static std::shared_ptr<spdlog::logger> instance();

private:
    static std::shared_ptr<spdlog::logger> logger_;
};

} // namespace ChetReplay
