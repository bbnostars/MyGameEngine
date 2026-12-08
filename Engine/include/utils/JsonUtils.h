#pragma once
#include "rapidjson/error/en.h"
#include "rapidjson/document.h"
#include "rapidjson/filereadstream.h"
#include <filesystem>
#include <cstdio>
#include <cstdlib>
#include <iostream>


namespace MyEngine
{
    class JsonUtils
    {
        static bool ReadJsonFromFile(const std::string& path, rapidjson::Document& outDocument)
        {
            FILE* filePointer = nullptr;
#ifdef _WIN32
            errno_t err = fopen_s(&filePointer, path.c_str(), "rb");
            if (err != 0)
            {
                std::cerr << "Failed to open file, error: "
                    << std::strerror(err) << std::endl;
                return false;
            }
#else
            filePointer = fopen(path.c_str, "r")
            if (filePointer == nullptr)
            {
                std::cerr << "Failed to open file, error: "
                    << std::strerror(errno) << std::endl;
                return false;
            }
#endif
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