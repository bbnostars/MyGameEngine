#include "ResourceMgr.h"
#include "platform/Platform.h"
#include <iostream>
#include "utils/JsonUtils.h"

namespace MyEngine
{
    namespace fs = std::filesystem;

    ResourceMgr::ResourceMgr()
    {
    };

    bool ResourceMgr::Initialize()
    {
        bool isInitialized;

        isInitialized = InitializeResources();
        isInitialized = JsonUtils::ReadJsonFromFile(_resourcesPath / _gameConfigFileName, _gameConfigDocument);

        return isInitialized;
    }

    // 初始化资源路径
    bool ResourceMgr::InitializeResources()
    {
        std::error_code ec;
        // 检查resources文件夹是否存在
        _executablePath = MyEngine::Platform::GetExecutablePath(ec);
        if (ec)
        {
            std::cerr << "error: executable path" << ec.message() << std::endl;
            return false;
        }

        _resourcesPath = _executablePath / _resourcesDirectoryName;
        bool isValidPath = fs::exists(_resourcesPath, ec);
        if (ec)
        {
            std::cerr << "error: resources" << ec.message() << std::endl;
            return false;
        }
        else if (!isValidPath)
        {
            std::cerr << "error: resources / missing";
            exit(0);
        }

        isValidPath = fs::exists(_resourcesPath / _gameConfigFileName, ec);
        if (ec)
        {
            std::cerr << "error: game.config" << ec.message() << std::endl;
            return false;
        }
        else if (!isValidPath)
        {
            std::cerr << "error: resources / game.config missing";
            exit(0);
        }

        return true;
    }
}