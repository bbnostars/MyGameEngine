#include "MapHelper.h"
#include "Engine.h"
#include <iostream>
#include <glm/gtx/hash.hpp>
#include <unordered_set>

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
        camera.DrawCameraViewAndShowDialogue(player.GetPosition());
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
        HandleUserInput();

        UpdateNPCPos();

        std::cout << "health : " << player.GetHealth() << ", score : " << player.GetScore() << std::endl;
    }

    void Engine::HandleUserInput()
    {
        if (userInput == "quit")
        {
            isRunning = false;
        }
        else if (userInput == "n" || userInput == "e" || userInput == "s" || userInput == "w")
        {
            // 因为硬编码地图四周都有墙，如果玩家不会越界且相机是跟随玩家的，那只需要检查玩家是否越界，相机不用检查
            glm::ivec2 playerPos = player.Move(userInput);
            camera.SetCenterPos(playerPos);
        }
        else
        {
            std::cout << "Invalid input. Please try again." << std::endl;
        }
    }

    void Engine::UpdateNPCPos()
    {
        // 记录所有npc当前位置
        std::unordered_set<glm::ivec2> actorPositionsSet{};
        for (auto it = std::begin(hardcoded_actors); it != std::end(hardcoded_actors); it++)
        {
            actorPositionsSet.insert(it->position);
            if ((it + 1) == std::end(hardcoded_actors)) // player类单独处理其数据
                continue;
        }
        actorPositionsSet.insert(player.GetPosition());

        // npc向速度方向移动。需要判断是否撞墙或者撞到其他npc，如果撞到，先不移动，等下一次移动再尝试，并且速度反向
        for (auto it = std::begin(hardcoded_actors); it != std::end(hardcoded_actors); it++)
        {
            glm::ivec2 newActorPos = it->position + it->velocity;

            // 检查是否越界
            if (newActorPos.x < 0 ||
                newActorPos.y < 0 ||
                newActorPos.y > HARDCODED_MAP_HEIGHT ||
                newActorPos.x > HARDCODED_MAP_WIDTH)
            {
                it->velocity *= -1;
                continue;
            }

            // 检查是否撞墙或者撞到其他npc
            if (hardcoded_map[newActorPos.y][newActorPos.x] == 'b' ||
                actorPositionsSet.find(newActorPos) != actorPositionsSet.end())
            {
                it->velocity *= -1;
            }
            else
            {
                actorPositionsSet.erase(it->position);
                actorPositionsSet.insert(newActorPos);
                it->position = newActorPos;
            }

            if ((it + 1) == std::end(hardcoded_actors)) // 玩家最先移动已经在上面处理了，这里不需要再检查
                break;
        }

    }

    void Engine::Render()
    {
        camera.DrawCameraViewAndShowDialogue(player.GetPosition());

        std::cout << "health : " << player.GetHealth() << ", score : " << player.GetScore() << std::endl;
    }
}