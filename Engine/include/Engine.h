#pragma once
#include "EngineExport.h"
#include "Camera.h"
#include "Player.h"
#include "glm/vec2.hpp"

namespace MyEngine 
{

    class Engine 
    {
    private:
        bool isRunning = true;
        std::string userInput;
        Player player{ 3, 0, hardcoded_actors.back().position };
        Camera camera{ player.GetPosition(), {13, 9} };

        void Input();
        void Render();
        void Update();
        void Init();
        void InitialRender();
        void DrawCameraView();
        void HandleUserInput();
    public:
        ENGINE_API Engine();

        ENGINE_API void Run();
        
    };

}