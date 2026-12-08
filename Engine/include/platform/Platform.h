#pragma once
#include <filesystem>

namespace MyEngine::Platform
{
    namespace fs = std::filesystem;

    fs::path GetExecutablePath(std::error_code& ec);
}