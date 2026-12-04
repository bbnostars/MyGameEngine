#include "Physics.h"
#include "MapHelper.h"

namespace MyEngine
{
    // 有墙为true
    bool Physics::IsWallBlocking(const glm::ivec2& targetPosition) const
    {
        if (hardcoded_map[targetPosition.y][targetPosition.x] == 'b')
            return true;

        return false;
    }
    bool Physics::IsNPCollision(const glm::ivec2& targetPosition) const
    {
        for (size_t i = 0; i < hardcoded_actors.size(); ++i)
        {
            if (targetPosition == hardcoded_actors[i].position && hardcoded_actors[i].blocking)
                return true;
        }

        return false;
    }
}