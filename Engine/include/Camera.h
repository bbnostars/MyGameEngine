#pragma once
#include "EngineExport.h"
#include "types/Size.h"
#include "glm/vec2.hpp"

namespace MyEngine
{
    class Camera 
    {
    private:
        glm::ivec2 centerPos;
        Size cameraSize;

    public:
        ENGINE_API Camera(
            const glm::ivec2& initialPosition = glm::ivec2(19, 15),
            Size initialSize = Size{13, 9}
        );

        ENGINE_API glm::ivec2 getCenterPos() const { return centerPos; }
        ENGINE_API void setCenterPos(const glm::ivec2& newCenterPos) { centerPos = newCenterPos; }

        ENGINE_API glm::ivec2 getTopLeftPos() const 
        {
            // 地图左上角是原点（因为是用数组硬编码）所以这里y是减去高度的一半，x是减去宽度的一半
            return glm::ivec2(centerPos.x - cameraSize.width / 2, centerPos.y - cameraSize.height / 2);
        }
        ENGINE_API glm::ivec2 getBottomRightPos() const
        {
            return glm::ivec2(centerPos.x + cameraSize.width / 2, centerPos.y + cameraSize.height / 2);
        }

        ENGINE_API Size getCameraSize() const { return cameraSize; }
        ENGINE_API void setCameraSize(const Size& newSize) { cameraSize = newSize; }
        ENGINE_API void setCameraSize(int width, int height) { cameraSize = Size{width, height}; }

        ENGINE_API void DrawCameraView(const glm::ivec2& playerPosition) const;
    };
}