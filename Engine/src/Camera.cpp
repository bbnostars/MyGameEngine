#include "Camera.h"
#include <iostream>
#include "MapHelper.h"

namespace MyEngine
{
    Camera::Camera(const glm::ivec2& initialPosition, Size initialSize) 
        : centerPos(initialPosition), cameraSize(initialSize)
    {
    }

    void Camera::DrawCameraView(const glm::ivec2& playerPosition) const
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

        // 注意边界是小于等于号
        for (int y = startRenderPos.y; y <= endRenderPos.y; ++y)
        {
            for (int x = startRenderPos.x; x <= endRenderPos.x; ++x)
            {
                std::cout << currentMap[y][x];
            }
            std::cout << std::endl;
        }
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

    void Camera::ShowDialogue() const
    {
        ShowNearbyDialogue();
        ShowContactDialogue();
    }
    
    void Camera::ShowNearbyDialogue() const
    {

    }

    void Camera::ShowContactDialogue() const
    {

    }
}
