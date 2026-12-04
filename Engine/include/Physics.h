#pragma once
#include "glm/vec2.hpp"

namespace MyEngine
{
    class Physics
    {
    private:

    public:
        bool IsWallBlocking(const glm::ivec2& targetPosition) const;
        bool IsNPCollision(const glm::ivec2& targetPosition) const;

    };
}