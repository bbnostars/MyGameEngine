#pragma once
#include <string>
#include <filesystem>
#include "rapidjson/document.h"
#include <vector>

namespace MyEngine
{
    class ResourceMgr
    {
    private:
        std::filesystem::path _resourcesPath{};
        std::filesystem::path _executablePath{};
        const std::string _resourcesDirectoryName = "resources";
        const std::string _gameConfigFileName = "game.config";
        rapidjson::Document _gameConfigDocument{};
        bool InitializeResources();
    public:
        ResourceMgr();
        bool Initialize();
        const rapidjson::Document& GetGameConfig() const { return _gameConfigDocument; }
    };
}