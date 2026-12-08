#pragma once
#include "rapidjson/error/en.h"
#include "rapidjson/document.h"
#include "rapidjson/filereadstream.h"
#include <filesystem>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include "platform/platform.h"

namespace MyEngine
{
    class JsonUtils
    {
        static bool ReadJsonFromFile(const std::filesystem::path& path, rapidjson::Document& outDocument)
        {
            //FILE* filePointer = nullptr;
            std::error_code ec;
            FILE* filePointer = Platform::OpenFileByPath(path, FileMode::ReadBinary, ec);
            if (ec)
            {
                std::cerr << ec.message() << std::endl;
                return false;
            }

            char buffer[65536];
            rapidjson::FileReadStream stream(filePointer, buffer, sizeof(buffer));
            outDocument.ParseStream(stream);
            std::fclose(filePointer);

            if (outDocument.HasParseError())
            {
                rapidjson::ParseErrorCode errorCode = outDocument.GetParseError();
                std::cout << "error parsing json at [" << path << "]" << std::endl;
                std::cout << "Reason: "
                    << rapidjson::GetParseError_En(errorCode)
                    << std::endl;
                exit(0);
            }

            return true;
        }
    };
}