#include "StorageUtils.h"
#include "logging/Logger.h"
#include <fstream>

namespace ChetReplay {

bool StorageUtils::safeWriteText(const std::filesystem::path &path, const std::string &content)
{
    try {
        const auto tempPath = path.parent_path() / (path.filename().string() + ".tmp");
        std::ofstream file(tempPath, std::ios::binary | std::ios::trunc);
        if (!file.is_open()) return false;
        file << content;
        file.close();
        std::filesystem::rename(tempPath, path);
        return true;
    } catch (const std::exception &ex) {
        if (Logger::instance()) Logger::instance()->error("StorageUtils safeWriteText failed: {}", ex.what());
        return false;
    }
}

bool StorageUtils::safeRename(const std::filesystem::path &source, const std::filesystem::path &target)
{
    try {
        std::filesystem::rename(source, target);
        return true;
    } catch (const std::exception &ex) {
        if (Logger::instance()) Logger::instance()->error("StorageUtils safeRename failed: {}", ex.what());
        return false;
    }
}

} // namespace ChetReplay
