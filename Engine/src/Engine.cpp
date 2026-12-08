#include "MapHelper.h"
#include "Engine.h"
#include <iostream>
#include <filesystem>
#include "platform/Platform.h"

namespace MyEngine 
{
    namespace fs = std::filesystem;

    Engine::Engine() : _scene(), _inputMgr(), _physics(), _renderer()
    {
        _isRunning = true;
        _isInitialized = false;
    }

    bool Engine::Init()
    {
        std::error_code ec;

        // 检查resources文件夹是否存在
        fs::path executablePath = MyEngine::Platform::GetExecutablePath(ec);
        if (ec)
        {
            std::cerr << ec.message() << std::endl;
            _isInitialized = false;
            return false;
        }

        _resourcesPath = executablePath / _resourcesDirectoryName;
        bool isValidresourcesPath = fs::exists(_resourcesPath, ec);
        if (ec)
        {
            std::cerr << ec.message() << std::endl;
            _isInitialized = false;
            return false;
        }
        else if (!isValidresourcesPath)
        {
            std::cerr << "error: resources / missing";
            exit(0);
        }
        


        _renderer.FirstRender(_scene);
        _isInitialized = true;

        return true;
    }

    void Engine::Run() 
    {
        while (_isRunning) 
        {
            _inputMgr.Update();
            if (_inputMgr.GetUserInput() == "quit")
            {
                _isRunning = false;
                std::cout << game_over_bad_message;
                break;
            }

            _scene.Update(_physics, _inputMgr.GetUserInput());
            _renderer.Update(_scene);

            HandleGameStatus();
        }
    }

    void Engine::HandleGameStatus()
    {
        switch (_scene.GetGameStatus())
        {
        case GameStatus::Running:
            break;
        case GameStatus::Win:
            _isRunning = false;
            std::cout << game_over_good_message;
            break;
        case GameStatus::Lose:
            _isRunning = false;
            std::cout << game_over_bad_message;
            break;
        default:
            break;
        }
    }
}