#pragma once
#include "glm/vec2.hpp"
#include <string>
#include "MapHelper.h"

namespace MyEngine
{
    class Player
    {
    private:
        int health = 100;
        int score = 0;
        glm::ivec2 position{ hardcoded_actors.back().position };

    public:
        Player() = default;

        Player(int health, int score, const glm::ivec2& position) : 
            health(health), score(score), position(position) {}

        int GetHealth() const { return health; }
        void SetHealth(int h) { health = h; }

        int GetScore() const { return score; }
        void SetScore(int s) { score = s; }

        glm::ivec2 GetPosition() const { return position; }
        void SetPosition(const glm::ivec2& position)
        {
            this->position = position;
        }

        glm::ivec2 Move(const std::string& direction);

        bool IsValidPosition(const glm::ivec2& position) const;
    };
}