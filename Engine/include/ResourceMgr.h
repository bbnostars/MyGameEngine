#pragma once
#include <string>
#include <filesystem>
#include "rapidjson/document.h"

namespace MyEngine
{
    class ResourceMgr
    {
    private:
        std::filesystem::path _resourcesPath{};
        std::filesystem::path _executablePath{};
        const std::string _resourcesDirectoryName = "resources";
        const std::string _gameConfigFileName = "game.config";
        const std::string _renderingConfigFileName = "rendering.config";
        rapidjson::Document _gameConfigDocument{};
        rapidjson::Document _renderingConfigDocument{};
        bool InitializeResources();
    public:
        ResourceMgr();
        bool Initialize();
        const rapidjson::Document& GetGameConfig() const { return _gameConfigDocument; }
        const rapidjson::Document& GetRenderingConfig() const { return _renderingConfigDocument; }
    };
}