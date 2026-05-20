#pragma once

#include <filesystem>
#include <string>

namespace ChetReplay {

class StorageUtils
{
public:
    static bool safeWriteText(const std::filesystem::path &path, const std::string &content);
    static bool safeRename(const std::filesystem::path &source, const std::filesystem::path &target);
};

} // namespace ChetReplay
