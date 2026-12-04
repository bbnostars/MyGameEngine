#pragma once
#include "types/Size.h"
#include "glm/vec2.hpp"

namespace MyEngine
{
    class Camera 
    {
    private:
        glm::ivec2 _centerPos;
        Size _cameraSize;
        
    public:
        Camera(
            const glm::ivec2& initialPosition = glm::ivec2(19, 15),
            Size initialSize = Size{13, 9}
        );

        glm::ivec2 GetCenterPos() const { return _centerPos; }
        void SetCenterPos(const glm::ivec2& newCenterPos) { _centerPos = newCenterPos; }

        glm::ivec2 GetTopLeftPos() const 
        {
            // 地图左上角是原点（因为是用数组硬编码）所以这里y是减去高度的一半，x是减去宽度的一半
            return glm::ivec2(_centerPos.x - _cameraSize.width / 2, _centerPos.y - _cameraSize.height / 2);
        }
        glm::ivec2 GetBottomRightPos() const
        {
            return glm::ivec2(_centerPos.x + _cameraSize.width / 2, _centerPos.y + _cameraSize.height / 2);
        }

        Size GetCameraSize() const { return _cameraSize; }
        void SetCameraSize(const Size& newSize) { _cameraSize = newSize; }
        void SetCameraSize(int width, int height) { _cameraSize = Size{width, height}; }
    };
}