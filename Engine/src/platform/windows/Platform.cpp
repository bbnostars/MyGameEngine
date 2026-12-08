#include "platform/Platform.h"
#include <Windows.h>
#include "error_code/FileError.h"

// Windows平台
namespace MyEngine::Platform
{
    fs::path GetExecutablePath(std::error_code& ec)
    {
        ec.clear();
        wchar_t buffer[MAX_PATH]{};

        DWORD pathLength = GetModuleFileNameW(NULL, buffer, MAX_PATH);

        if (pathLength >= MAX_PATH)
        {
            ec = MyEngine::ErrorCode::FileError::PathNameTooLong;
            return fs::path{};
        }

        if (pathLength == 0)
        {
            ec = MyEngine::ErrorCode::FileError::PathNotFound;
            return fs::path{};
        }

        return fs::path{ buffer }.parent_path();
    }
}