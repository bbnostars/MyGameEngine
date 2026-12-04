#include "Player.h"
#include <string>
#include "MapHelper.h"

namespace MyEngine
{
    Player::Player() : 
        Actor{ hardcoded_actors.back().actor_name, 
               hardcoded_actors.back().view, 
               hardcoded_actors.back().position, 
               hardcoded_actors.back().velocity, 
               hardcoded_actors.back().blocking, 
               hardcoded_actors.back().nearby_dialogue, 
               hardcoded_actors.back().contact_dialogue },
        _health{ 100 },
        _score{ 0 }
    {
        // 删除hardcoded_actors中的最后一个元素，后续单独用Player类处理玩家角色数据
        hardcoded_actors.pop_back();
    }
    // 判断是否可以移动到指定位置，并返回移动后的新位置，如果不能移动则返回当前位置
    glm::ivec2 Player::Move(const std::string& direction, const Physics& physics)
    {
        glm::ivec2 newPosition = position;
        if (direction == "n")
        {
            newPosition.y -= 1;
        }
        else if (direction == "s")
        {
            newPosition.y += 1;
        }
        else if (direction == "e")
        {
            newPosition.x += 1;
        }
        else if (direction == "w")
        {
            newPosition.x -= 1;
        }

        if (IsValidPosition(newPosition, physics))
        {
            position = newPosition;
            return position;
        }
        else
            return position;
    }

    bool Player::IsValidPosition(const glm::ivec2& position, const Physics& physics) const
    {
        //判断是否在地图内，以及是否撞墙

        if (position.x < 0 || position.x >= (HARDCODED_MAP_WIDTH - 1) ||
            position.y < 0 || position.y >= (HARDCODED_MAP_HEIGHT - 1))
            return false;

        if (physics.IsWallBlocking(position))
            return false;

        // 和NPC碰撞检测
        if (physics.IsNPCollision(position))
        {
            return false;
        }

        return true;
    }
}