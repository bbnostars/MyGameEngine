#include "MapHelper.h"
#include "Engine.h"
#include <iostream>

namespace MyEngine 
{
    namespace fs = std::filesystem;

    Engine::Engine() : _resourceMgr(), _scene(), _inputMgr(), _physics(), _renderer(_resourceMgr)
    {
        _isRunning = true;
        _isInitialized = false;
    }

    bool Engine::Init()
    {
        // 首先初始化资源管理类，别的引擎组件会依赖它
        if (!_resourceMgr.Initialize())
        {
            return _isInitialized;
        }

        _renderer.Initialze();
        _renderer.FirstRender(_scene);
        _isInitialized = true;

        return _isInitialized;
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
            _renderer.ShowMessageInConfig("game_over_good_message");
            break;
        case GameStatus::Lose:
            _isRunning = false;
            _renderer.ShowMessageInConfig("game_over_bad_message");
            break;
        default:
            break;
        }
    }
}