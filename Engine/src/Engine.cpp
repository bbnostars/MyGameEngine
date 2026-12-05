#include "MapHelper.h"
#include "Engine.h"
#include <iostream>

namespace MyEngine 
{
    
    Engine::Engine() : _scene(), _inputMgr(), _physics(), _renderer()
    {
        _isRunning = true;
        _isInitialized = false;
    }

    bool Engine::Init()
    {
        // 后续可以在这里添加更多的初始化逻辑，比如加载资源、设置初始状态等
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