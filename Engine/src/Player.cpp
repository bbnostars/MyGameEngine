#include "Player.h"
#include <string>
#include "MapHelper.h"

namespace MyEngine
{
    // 判断是否可以移动到指定位置，并返回移动后的新位置，如果不能移动则返回当前位置
    glm::ivec2 Player::Move(const std::string& direction)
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

        if (IsValidPosition(newPosition))
        {
            position = newPosition;
            return position;
        }
        else
            return position;
    }

    bool Player::IsValidPosition(const glm::ivec2& position) const
    {
        //判断是否在地图内，以及是否撞墙
        if (position.x < 0 || position.x >= HARDCODED_MAP_WIDTH ||
            position.y < 0 || position.y >= HARDCODED_MAP_HEIGHT)
            return false;

        if (hardcoded_map[position.y][position.x] == 'b')
            return false;

        // 和NPC碰撞检测
        for (size_t i = 0; i + 1 < hardcoded_actors.size(); ++i) // 排除最后一个玩家角色，因为我用player类单独处理其数据了
        {
            if (position == hardcoded_actors[i].position && hardcoded_actors[i].blocking)
                return false;
        }

        return true;
    }
}