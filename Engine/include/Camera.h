#pragma once
#include "EngineExport.h"
#include "types/Size.h"
#include "glm/vec2.hpp"
#include "MapHelper.h"

namespace MyEngine
{
    class Camera 
    {
    private:
        glm::ivec2 centerPos;
        Size cameraSize;

        void SetCameraRenderViewProperly(glm::ivec2& startRenderPos, glm::ivec2& endRenderPos) const;
        void PutActorsOnHardcodedMap(char currentMap[][HARDCODED_MAP_WIDTH + 1],
                                     int rows,
                                     const glm::ivec2& playerPosition) const;
        void ShowDialogue(char currentMap[][HARDCODED_MAP_WIDTH + 1],
                          int rows,
                          const glm::ivec2& playerPosition) const;
        void ShowNearbyDialogue(const Actor& nearByActor) const;
        void ShowContactDialogue(const Actor& contactActor) const;
        
    public:
        ENGINE_API Camera(
            const glm::ivec2& initialPosition = glm::ivec2(19, 15),
            Size initialSize = Size{13, 9}
        );

        ENGINE_API glm::ivec2 GetCenterPos() const { return centerPos; }
        ENGINE_API void SetCenterPos(const glm::ivec2& newCenterPos) { centerPos = newCenterPos; }

        ENGINE_API glm::ivec2 GetTopLeftPos() const 
        {
            // 地图左上角是原点（因为是用数组硬编码）所以这里y是减去高度的一半，x是减去宽度的一半
            return glm::ivec2(centerPos.x - cameraSize.width / 2, centerPos.y - cameraSize.height / 2);
        }
        ENGINE_API glm::ivec2 GetBottomRightPos() const
        {
            return glm::ivec2(centerPos.x + cameraSize.width / 2, centerPos.y + cameraSize.height / 2);
        }

        ENGINE_API Size GetCameraSize() const { return cameraSize; }
        ENGINE_API void SetCameraSize(const Size& newSize) { cameraSize = newSize; }
        ENGINE_API void SetCameraSize(int width, int height) { cameraSize = Size{width, height}; }

        ENGINE_API void DrawCameraViewAndShowDialogue(const glm::ivec2& playerPosition) const;
    };
}