#include "Camera.h"
#include <iostream>
#include "MapHelper.h"

namespace MyEngine
{
    Camera::Camera(const glm::ivec2& initialPosition, Size initialSize) 
        : centerPos(initialPosition), cameraSize(initialSize)
    {
    }

    void Camera::DrawCameraViewAndShowDialogue(const glm::ivec2& playerPosition) const
    {
        glm::ivec2 startRenderPos = GetTopLeftPos();
        glm::ivec2 endRenderPos = GetBottomRightPos();

        // 判断左上角和右下角在不在地图内，如果不在，则从地图左上角开始渲染
        SetCameraRenderViewProperly(startRenderPos, endRenderPos);

        // 先绘制地图，再绘制玩家和其他角色
        char currentMap[HARDCODED_MAP_HEIGHT][HARDCODED_MAP_WIDTH + 1];
        std::memcpy(currentMap, hardcoded_map, sizeof(hardcoded_map));

        // 此处同时处理玩家和其他角色，注意玩家角色单独处理
        PutActorsOnHardcodedMap(currentMap, HARDCODED_MAP_HEIGHT, playerPosition);

        // 绘制当前地图注意边界是小于等于号
        for (int y = startRenderPos.y; y <= endRenderPos.y; ++y)
        {
            for (int x = startRenderPos.x; x <= endRenderPos.x; ++x)
            {
                std::cout << currentMap[y][x];
            }
            std::cout << std::endl;
        }

        // 显示对话
        ShowDialogue(currentMap, HARDCODED_MAP_HEIGHT, playerPosition);
    }

    void Camera::PutActorsOnHardcodedMap(char currentMap[][HARDCODED_MAP_WIDTH + 1], 
                                          int rows, 
                                          const glm::ivec2& playerPosition) const
    {
        for (size_t i = 0; i + 1 < hardcoded_actors.size(); ++i) // 排除最后一个玩家角色，因为我用player类单独处理其数据了
        {
            const glm::ivec2& actorPos = hardcoded_actors[i].position;
            currentMap[actorPos.y][actorPos.x] = hardcoded_actors[i].view;
        }

        currentMap[playerPosition.y][playerPosition.x] = 'p'; // 玩家角色单独处理

    }

    void Camera::SetCameraRenderViewProperly(glm::ivec2& startRenderPos, glm::ivec2& endRenderPos) const
    {
        if (startRenderPos.x < 0)
        {
            startRenderPos.x = 0;
        }

        if (startRenderPos.y < 0)
        {
            startRenderPos.y = 0;
        }

        if (endRenderPos.x >= HARDCODED_MAP_WIDTH)
        {
            endRenderPos.x = HARDCODED_MAP_WIDTH - 1;
        }
        if (endRenderPos.y >= HARDCODED_MAP_HEIGHT)
        {
            endRenderPos.y = HARDCODED_MAP_HEIGHT - 1;
        }
    }

    void Camera::ShowDialogue(char currentMap[][HARDCODED_MAP_WIDTH + 1],
                              int rows,
                              const glm::ivec2& playerPosition) const
    {
        for (size_t i = 0; i + 1 < hardcoded_actors.size(); ++i) // 排除最后一个玩家角色，因为我用player类单独处理其数据了
        {
            const glm::ivec2& actorPos = hardcoded_actors[i].position;
            if (actorPos == playerPosition)
                ShowContactDialogue(hardcoded_actors[i]);
            if (std::abs(actorPos.x - playerPosition.x) <= 1 && std::abs(actorPos.y - playerPosition.y) <= 1)
                ShowNearbyDialogue(hardcoded_actors[i]);
        }
    }
    
    // 玩家周围上下左右斜上斜下8格有npc的话就会触发的npc对话
    void Camera::ShowNearbyDialogue(const Actor& nearByActor) const
    {
        if (nearByActor.nearby_dialogue.empty())
            return;
        std::cout << nearByActor.nearby_dialogue << std::endl;
    }

    // 玩家站在npc上面会触发的npc对话
    void Camera::ShowContactDialogue(const Actor& contactActor) const
    {
        if (contactActor.nearby_dialogue.empty())
            return;
        std::cout << contactActor.contact_dialogue << std::endl;
    }
}
