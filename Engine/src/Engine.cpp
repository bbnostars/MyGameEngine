#include "MapHelper.h"
#include "Engine.h"
#include <iostream>

namespace MyEngine 
{

    Engine::Engine() 
    {
        
    }

    void Engine::Init()
    {
        std::cout << game_start_message << std::endl;
        InitialRender();
    }

    void Engine::InitialRender()
    {
        camera.DrawCameraView(player.getPosition());
    }

    void Engine::Run() 
    {
        Init();
        while (isRunning) 
        {
            Input();
            Update();
            Render();
        }
        std::cout << game_over_bad_message;
    }

    void Engine::Input()
    {
        std::cout << "Please make a decision" << std::endl;
        std::cout << "Your options are \"n\", \"e\", \"s\", \"w\", \"quit\"" << std::endl;
        std::cin >> userInput;
    }

    void Engine::Update()
    {
        if (userInput == "quit")
        {
            isRunning = false;
        }
        else if (userInput == "n" || userInput == "e" || userInput == "s" || userInput == "w")
        {
            // 因为硬编码地图四周都有墙，如果玩家不会越界且相机是跟随玩家的，那只需要检查玩家是否越界，相机不用检查
            glm::ivec2 playerPos = player.Move(userInput);
            camera.setCenterPos(playerPos);
        }
        else
        {
            std::cout << "Invalid input. Please try again." << std::endl;
        }

        std::cout << "health : " << player.getHealth() << ", score : " << player.getScore() << std::endl;
    }

    void Engine::Render()
    {
        camera.DrawCameraView(player.getPosition());
    }
}