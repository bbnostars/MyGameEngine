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
                break;
            }

            _scene.Update(_physics, _inputMgr.GetUserInput());
            _renderer.Update(_scene);

            if (GameIsOver())
            {
                _isRunning = false;
                std::cout << game_over_bad_message;
            }
        }
    }

    bool Engine::GameIsOver()
    {
        if (_scene.GetPlayer().GetHealth() <= 0)
            return true;


        return false;
    }
}