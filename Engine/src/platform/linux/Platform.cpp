#include "error_code/FileError.h"
#include "enum/FileMode.h"
#include "platform/Platform.h"

// linux平台
namespace MyEngine
{
    FILE* OpenFile(const fs::path& path, FileMode mode, std::error_code& ec)
    {
        ec.clear();

        const char* modeString = nullptr;

        switch (mode)
        {
        case FileMode::Read:
            modeString = "r";
            break;

        case FileMode::Write:
            modeString = "w";
            break;

        case FileMode::Append:
            modeString = "a";
            break;

        case FileMode::ReadUpdate:
            modeString = "r+";
            break;

        case FileMode::WriteUpdate:
            modeString = "w+";
            break;

        case FileMode::AppendUpdate:
            modeString = "a+";
            break;

        case FileMode::ReadBinary:
            modeString = "rb";
            break;

        case FileMode::WriteBinary:
            modeString = "wb";
            break;

        case FileMode::AppendBinary:
            modeString = "ab";
            break;
        }

        FILE* file = std::fopen(path.c_str(), modeString);

        if (file == nullptr)
        {
            ec = MyEngine::ErrorCode::FileError::FileNotFound;
            return nullptr;
        }

        return file;
    }
}