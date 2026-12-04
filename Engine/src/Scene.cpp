#include "Scene.h"
#include "MapHelper.h"
#include "types/MapSizeType.h"
#include <unordered_set>
#include <glm/gtx/hash.hpp>

namespace MyEngine
{
    Scene::Scene() : _player()
    {
    }

    void Scene::Update(const Physics& physics, const std::string& userInput)
    {
        // 因为硬编码地图四周都有墙，如果玩家不会越界且相机是跟随玩家的，那只需要检查玩家是否越界，相机不用检查
        _player.Move(userInput, physics);

        MoveNPC(physics);
    }

    void Scene::MoveNPC(const Physics& physics)
    {
        // 记录所有npc当前位置
        std::unordered_set<glm::ivec2> actorPositionsSet{};
        for (auto it = std::begin(hardcoded_actors); it != std::end(hardcoded_actors); it++)
            actorPositionsSet.insert(it->position);
        // 加入玩家位置
        actorPositionsSet.insert(_player.GetPosition());

        // npc向速度方向移动。需要判断是否撞墙或者撞到其他npc，如果撞到，先不移动，等下一次移动再尝试，并且速度反向
        for (auto it = std::begin(hardcoded_actors); it != std::end(hardcoded_actors); it++)
        {
            glm::ivec2 newActorPos = it->position + it->velocity;

            // 检查是否越界
            if (newActorPos.x < 0 ||
                newActorPos.y < 0 ||
                newActorPos.y >= HARDCODED_MAP_HEIGHT ||
                newActorPos.x >= HARDCODED_MAP_WIDTH)
            {
                it->velocity *= -1;
                continue;
            }

            // 检查是否撞墙或者撞到其他npc
            if (physics.IsWallBlocking(newActorPos) ||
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
        }
    }
}