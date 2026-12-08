#pragma once
#include <filesystem>
#include "enum/FileMode.h"
namespace MyEngine::Platform
{
    namespace fs = std::filesystem;

    fs::path GetExecutablePath(std::error_code& ec);
    FILE* OpenFileByPath(const fs::path& path, FileMode mode, std::error_code& ec);
}