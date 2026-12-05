#pragma once
#include "glm/vec2.hpp"
#include <string>
#include "MapHelper.h"
#include "Physics.h"

namespace MyEngine
{
    class Player : public Actor
    {
    private:
        int _health;
        int _score;

    public:
        Player();
        ~Player() override = default;

        int GetHealth() const { return _health; }
        void TakeDamage(int damage) 
        {
            _health -= damage;
            if (_health < 0)
                _health = 0;
        }

        int GetScore() const { return _score; }
        void IncreaseScore(int s) { _score += s; }

        glm::ivec2 GetPosition() const { return position; }
        void SetPosition(const glm::ivec2& position)
        {
            this->position = position;
        }

        glm::ivec2 Move(const std::string& direction, const Physics& physics);

        bool IsValidPosition(const glm::ivec2& position, const Physics& physics) const;
    };
}