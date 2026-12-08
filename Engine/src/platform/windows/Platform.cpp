#include "platform/Platform.h"
#include <Windows.h>
#include "error_code/FileError.h"
#include "enum/FileMode.h"
#include <iostream>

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

    FILE* OpenFileByPath(const std::filesystem::path& path, FileMode mode, std::error_code& ec)
    {
        ec.clear();
        const wchar_t* modeString = nullptr;

        switch (mode)
        {
        case FileMode::Read:
            modeString = L"r";
            break;

        case FileMode::Write:
            modeString = L"w";
            break;

        case FileMode::Append:
            modeString = L"a";
            break;

        case FileMode::ReadUpdate:
            modeString = L"r+";
            break;

        case FileMode::WriteUpdate:
            modeString = L"w+";
            break;

        case FileMode::AppendUpdate:
            modeString = L"a+";
            break;

        case FileMode::ReadBinary:
            modeString = L"rb";
            break;

        case FileMode::WriteBinary:
            modeString = L"wb";
            break;

        case FileMode::AppendBinary:
            modeString = L"ab";
            break;
        default:
            modeString = L"r";
            break;
        }

        FILE* filePointer = nullptr;
        if (modeString)
        {
            errno_t err = _wfopen_s(&filePointer, path.c_str(), modeString);
            ec = std::error_code(err, std::generic_category());
            if (err)
                return nullptr;
        }

        return filePointer;
    }
}