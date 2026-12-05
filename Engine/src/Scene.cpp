#include "Scene.h"
#include "MapHelper.h"
#include <unordered_set>
// 此处是为了让ivec2放入unordered_set里引入的头文件
#include <glm/gtx/hash.hpp>

namespace MyEngine
{
    Scene::Scene() : _player(), nearbyActorIndexThisFrame{}, contactActorIndexThisFrame(-1)
    {
    }

    void Scene::Update(const Physics& physics, const std::string& userInput)
    {
        // 因为硬编码地图四周都有墙，如果玩家不会越界且相机是跟随玩家的，那只需要检查玩家是否越界，相机不用检查
        _player.Move(userInput, physics);
        MoveNPC(physics);

        CalculateNearByAndContactActor();
    }

    void Scene::MoveNPC(const Physics& physics) const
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

    void Scene::CalculateNearByAndContactActor()
    {
        // 先清空容器
        nearbyActorIndexThisFrame.clear();
        // 遍历除玩家外的所有npc找出临近的和与npc在同一格的npc并缓存。
        // 此逻辑发生在玩家和npc位移更新后
        for (size_t i = 0; i < hardcoded_actors.size(); ++i)
        {
            const glm::ivec2& actorPos = hardcoded_actors[i].position;
            if (actorPos == _player.position)
                contactActorIndexThisFrame = (int)i;
            if (std::abs(actorPos.x - _player.position.x) <= 1 && std::abs(actorPos.y - _player.position.y) <= 1)
                nearbyActorIndexThisFrame.push_back((int)i);
        }
    }
}