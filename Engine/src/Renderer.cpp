#include "Renderer.h"
#include "math/AABB.h"
#include "rapidjson/document.h"
#include <iostream>
#include "rapidjson/document.h"

namespace MyEngine
{
    Renderer::Renderer(ResourceMgr& resourceMgr) : _camera(), _resourceMgr(resourceMgr)
    {
        std::memcpy(_currentMap, hardcoded_map, sizeof(hardcoded_map));
    }

    void Renderer::Initialze()
    {
        InitCameraSize();
    }

    void Renderer::InitCameraSize()
    {
        const rapidjson::Document& renderingConfig = _resourceMgr.GetRenderingConfig();

        int width = 13;
        int height = 9;
        rapidjson::Value::ConstMemberIterator it = renderingConfig.FindMember("x_resolution");
        if (it != renderingConfig.MemberEnd())
            width = it->value.GetInt();

        it = renderingConfig.FindMember("y_resolution");
        if (it != renderingConfig.MemberEnd())
            height = it->value.GetInt();

        _camera.SetCameraSize(width, height);
    }

    glm::ivec2 Renderer::WorldToScreenTranslate(const glm::ivec2& worldPos) const
    {
        return worldPos - _camera.GetTopLeftPos();
    }

    void Renderer::Update(const Scene& scene)
    {
        UpdateCurrentMap(scene);
        RenderGraph(scene);
        ShowDialogue(scene);
        ShowPlayerStatus(scene);
    }

    void Renderer::FirstRender(const Scene& scene)
    {
        ShowMessageInConfig("game_start_message");
        std::cout << std::endl;

        UpdateCurrentMap(scene);
        RenderGraph(scene);
    }

    void Renderer::ShowMessageInConfig(const char* configMemberKeyName) const
    {
        const rapidjson::Document& gameconfig = _resourceMgr.GetGameConfig();
        rapidjson::Value::ConstMemberIterator it = gameconfig.FindMember(configMemberKeyName);
        if (it != gameconfig.MemberEnd())
        {
            std::cout << it->value.GetString();
        }
    }

    // 读取当前场景下相机显示的内容到buffer，随后输出。
    void Renderer::RenderGraph(const Scene& scene)
    {
        // 更新相机位置为玩家位置
        _camera.SetCenterPos(scene.GetPlayer().position);
        // 设置当前帧的图像缓存，初始化画面全为空格
        std::vector<char> graphicsBuffer(_camera.GetCameraSize().height * _camera.GetCameraSize().width, ' ');
        // 把相机视野内的地图和角色绘制到图像缓存中
        DrawCameraView(graphicsBuffer, scene);
    }

    void Renderer::ShowPlayerStatus(const Scene& scene) const
    {
        const Player& player = scene.GetPlayer();
        std::cout << "health : " << player.GetHealth() << ", score : " << player.GetScore() << std::endl;
    }

    void Renderer::DrawCameraView(std::vector<char>& graphicsBuffer, const Scene& scene) const
    {
        Size cameraSize = _camera.GetCameraSize();

        glm::ivec2 startRenderWorldPos = _camera.GetTopLeftPos();
        glm::ivec2 endRenderWorldPos = _camera.GetBottomRightPos();

        // 设置好摄像机视野与地图相交部分
        if (!SetCameraRenderViewProperly(startRenderWorldPos, endRenderWorldPos))
        {
            std::cout << "render aabb error, camera is out of map" << std::endl;
            DrawGraphicsBuffer(cameraSize, graphicsBuffer); // 输出全为空格的渲染画面
            return;
        }

        // 将相交部分的内容渲染到buffer里
        // 注意边界是小于等于号
        for (int y = startRenderWorldPos.y; y <= endRenderWorldPos.y; ++y)
        {
            for (int x = startRenderWorldPos.x; x <= endRenderWorldPos.x; ++x)
            {
                // 把当前需要绘制的世界坐标转到屏幕坐标，在相应位置绘制
                glm::ivec2 currentWorldPos(x, y);
                glm::ivec2 currentScreenPos = WorldToScreenTranslate(currentWorldPos);
                int index = cameraSize.width * currentScreenPos.y + currentScreenPos.x;
                graphicsBuffer[index] = _currentMap[y][x];
            }
        }

        DrawGraphicsBuffer(cameraSize, graphicsBuffer);
    }

    void Renderer::DrawGraphicsBuffer(MyEngine::Size& cameraSize, std::vector<char>& graphicsBuffer) const
    {
        int currentRenderBufferIndex = 0;
        // 渲染buffer的内容到屏幕上
        for (int y = 0; y < cameraSize.height; y++)
        {
            for (int x = 0; x < cameraSize.width; x++)
            {
                std::cout << graphicsBuffer[currentRenderBufferIndex];
                currentRenderBufferIndex++;
            }
            std::cout << std::endl;
        }
    }

    bool Renderer::SetCameraRenderViewProperly(glm::ivec2& startRenderPos, glm::ivec2& endRenderPos) const
    {
        // checkAABB
        Geometry::AABB cameraAABB = { _camera.GetTopLeftPos(), _camera.GetBottomRightPos() };
        Geometry::AABB mapAABB = { glm::ivec2(0,0), glm::ivec2(HARDCODED_MAP_WIDTH - 1, HARDCODED_MAP_HEIGHT - 1) };

        if (!Geometry::CheckAABBIntersection(cameraAABB, mapAABB))
        {
            return false;
        }


        // 如果相交，设置好渲染边界，左上角为原点
        Geometry::AABB renderAABB = Geometry::GetAABBIntersection(cameraAABB, mapAABB);
        startRenderPos = renderAABB.min;
        endRenderPos = renderAABB.max;

        return true;
    }

    void Renderer::UpdateCurrentMap(const Scene& scene)
    {
        // 先绘制地图，再绘制玩家和其他角色
        std::memcpy(_currentMap, hardcoded_map, sizeof(hardcoded_map));

        for (auto& actor : hardcoded_actors)
        {
            _currentMap[actor.position.y][actor.position.x] = actor.view;
        }

        _currentMap[scene.GetPlayer().position.y][scene.GetPlayer().position.x] = 'p'; // 玩家角色单独处理
    }

    void Renderer::ShowDialogue(const Scene& scene) const
    {
        bool contactValid;
        int contactActorIndex = scene.TryGetContactActorIndexThisFrame(contactValid);
        if (contactValid)
            ShowContactDialogue(hardcoded_actors[contactActorIndex]);

        bool nearbyValid;
        const std::vector<int>& nearbyActorIndexVector = scene.TryGetNearbyActorIndexVectorThisFrame(nearbyValid);
        if (nearbyValid)
        {
            for (auto& nearbyActorIndex : nearbyActorIndexVector)
            {
                ShowNearbyDialogue(hardcoded_actors[nearbyActorIndex]);
            }
        }
    }

    // 玩家周围上下左右斜上斜下8格有npc的话就会触发的npc对话
    void Renderer::ShowNearbyDialogue(const Actor& nearByActor) const
    {
        if (nearByActor.nearby_dialogue.empty())
            return;
        std::cout << nearByActor.nearby_dialogue << std::endl;
    }

    // 玩家站在npc上面会触发的npc对话
    void Renderer::ShowContactDialogue(const Actor& contactActor) const
    {
        if (contactActor.nearby_dialogue.empty())
            return;
        std::cout << contactActor.contact_dialogue << std::endl;
    }
}


