#include "Scene.h"
#include "MapHelper.h"
#include <unordered_set>
// 此处是为了让ivec2放入unordered_set里引入的头文件
#include <glm/gtx/hash.hpp>

namespace MyEngine
{
    Scene::Scene() :
        _player(),
        _nearbyActorIndexThisFrame{},
        _scoreUpChance(hardcoded_actors.size(), true),
        _gameStatus(GameStatus::Running)
    {
    }

    void Scene::Update(const Physics& physics, const std::string& userInput)
    {
        _player.Move(userInput, physics);
        MoveNPC(physics);

        CalculateNearByAndContactActorIndex();

        // 根据出现的对话更新玩家生命值，得分和游戏胜利信息
        CalculatePlayerAndGameStatus();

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

    void Scene::CalculateNearByAndContactActorIndex()
    {
        // 先重置状态
        _nearbyActorIndexThisFrame.clear();
        _contactActorIndexThisFrame = -1;
        // 遍历除玩家外的所有npc找出临近的和与npc在同一格的npc并缓存。
        // 此逻辑发生在玩家和npc位移更新后
        for (size_t i = 0; i < hardcoded_actors.size(); ++i)
        {
            const glm::ivec2& actorPos = hardcoded_actors[i].position;
            if (actorPos == _player.position)
                _contactActorIndexThisFrame = (int)i;
            if (std::abs(actorPos.x - _player.position.x) <= 1 && std::abs(actorPos.y - _player.position.y) <= 1)
                _nearbyActorIndexThisFrame.push_back((int)i);
        }


    }

    const std::vector<int>& Scene::TryGetNearbyActorIndexVectorThisFrame(bool& valid) const
    {
        valid = (!_nearbyActorIndexThisFrame.empty());

        return _nearbyActorIndexThisFrame;
    }

    int Scene::TryGetContactActorIndexThisFrame(bool& valid) const
    {
        if (_contactActorIndexThisFrame >= 0 && _contactActorIndexThisFrame < (int)hardcoded_actors.size())
            valid = true;
        else
            valid = false;

        return _contactActorIndexThisFrame;
    }

    void Scene::CalculatePlayerAndGameStatus()
    {
        HandleContactDialogueMsg();
        HandleNearbyDialogueMsg();
    }

    void Scene::HandleContactDialogueMsg()
    {
        bool valid;
        int actorIndex = TryGetContactActorIndexThisFrame(valid);
        if (valid)
            HandleMsg(hardcoded_actors[actorIndex].contact_dialogue, actorIndex);
    }

    void Scene::HandleNearbyDialogueMsg()
    {
        bool valid;
        TryGetNearbyActorIndexVectorThisFrame(valid);
        if (valid)
        {
            for (auto& nearbyActorIndex : _nearbyActorIndexThisFrame)
            {
                HandleMsg(hardcoded_actors[nearbyActorIndex].nearby_dialogue, nearbyActorIndex);
            }
        }
    }

    void Scene::HandleMsg(const std::string& dialogue, size_t actorIndex)
    {
        if (ContainsMsg(dialogue, _scoreUpMsg) && _scoreUpChance[actorIndex])
        {
            // 这里先硬编码成1，因为目前得分只有1
            _player.IncreaseScore(1);
            _scoreUpChance[actorIndex] = false; // 只能从每个npc获得一次得分
        }

        if (ContainsMsg(dialogue, _gameOverMsg))
        {
            _gameStatus = GameStatus::Lose;
            return; //如果游戏失败不要触发扣减生命值
        }

        if (ContainsMsg(dialogue, _healthDownMsg))
        {
            // 这里先硬编码成1，因为目前伤害只有1
            _player.TakeDamage(1);
            if (_player.GetHealth() <= 0)
                _gameStatus = GameStatus::Lose;
            return;
        }

        if (ContainsMsg(dialogue, _youWinMsg))
        {
            _gameStatus = GameStatus::Win;
        }

    }

    bool Scene::ContainsMsg(const std::string& dialogue, const std::string& msg) const
    {
        return dialogue.find(msg) != std::string::npos;
    }
}