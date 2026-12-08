#pragma once
#include "EngineExport.h"
#include "Camera.h"
#include "Player.h"
#include "Scene.h"
#include "InputMgr.h"
#include "glm/vec2.hpp"
#include "Physics.h"
#include "Renderer.h"
#include <filesystem>

namespace MyEngine 
{
    class Engine 
    {
    private:
        bool _isRunning;
        bool _isInitialized;

        Scene _scene;
        InputMgr _inputMgr;
        Physics _physics;
        Renderer _renderer;
        void HandleGameStatus();
        const std::string _resourcesDirectoryName = "resources";
        std::filesystem::path _resourcesPath{};

    public:
        ENGINE_API Engine();
        ENGINE_API bool Init();
        ENGINE_API void Run();
        
    };
}