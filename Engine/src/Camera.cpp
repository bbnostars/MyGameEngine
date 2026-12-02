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
        glm::ivec2 startRenderPos = getTopLeftPos();
        glm::ivec2 endRenderPos = getBottomRightPos();

        // 判断左上角和右下角在不在地图内，如果不在，则从地图左上角开始渲染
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

        for (int y = startRenderPos.y; y <= endRenderPos.y; ++y)
        {
            for (int x = startRenderPos.x; x <= endRenderPos.x; ++x)
            {
                if (playerPosition == glm::ivec2(x, y))
                    std::cout << 'p';
                else
                    std::cout << hardcoded_map[y][x];
            }
            std::cout << std::endl;
        }
    }
}
