#pragma once
#include "Camera.h"
#include "Player.h"
#include "Scene.h"
#include <iostream>
#include "types/MapSizeType.h"

namespace MyEngine
{
    class Renderer
    {
    private:
        Camera _camera;
        GameMap _currentMap;

        void UpdateCurrentMap(const Scene& scene);
        void DrawCameraView(std::vector<char>& graphicsBuffer, const Scene& scene) const;
        void DrawGraphicsBuffer(MyEngine::Size& cameraSize, std::vector<char>& graphicsBuffer) const;
        bool SetCameraRenderViewProperly(glm::ivec2& startRenderPos, glm::ivec2& endRenderPos) const;
        void RenderGraph(const Scene& scene);
        void ShowPlayerStatus(const Scene& scene) const;
        void ShowDialogue(const glm::ivec2& playerPosition) const;
        void ShowNearbyDialogue(const Actor& nearByActor) const;
        void ShowContactDialogue(const Actor& contactActor) const;
    public:
        Renderer();

        void FirstRender(const Scene& scene);
        glm::ivec2 WorldToScreenTranslate(const glm::ivec2& worldPos) const;
        void ShowGameStartMessage() const
        {
            std::cout << game_start_message << std::endl;
        }
        void Update(const Scene& scene);
    };
}
