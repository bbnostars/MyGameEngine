#pragma once
#include "Camera.h"
#include "Player.h"
#include "Scene.h"
#include "types/MapSizeType.h"
#include "ResourceMgr.h"

namespace MyEngine
{
    class Renderer
    {
    private:
        Camera _camera;
        GameMap _currentMap;
        ResourceMgr& _resourceMgr;

        void InitCameraSize();
        void UpdateCurrentMap(const Scene& scene);
        void DrawCameraView(std::vector<char>& graphicsBuffer, const Scene& scene) const;
        void DrawGraphicsBuffer(MyEngine::Size& cameraSize, std::vector<char>& graphicsBuffer) const;
        bool SetCameraRenderViewProperly(glm::ivec2& startRenderPos, glm::ivec2& endRenderPos) const;
        void RenderGraph(const Scene& scene);
        void ShowPlayerStatus(const Scene& scene) const;
        void ShowDialogue(const Scene& scene) const;
        void ShowNearbyDialogue(const Actor& nearByActor) const;
        void ShowContactDialogue(const Actor& contactActor) const;
    public:
        Renderer(ResourceMgr& resourceMgr);

        void Initialze();
        void FirstRender(const Scene& scene);
        glm::ivec2 WorldToScreenTranslate(const glm::ivec2& worldPos) const;
        void ShowMessageInConfig(const char* configMemberKeyName) const;
        void Update(const Scene& scene);
    };
}
