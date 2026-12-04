#pragma once
#include "MapHelper.h"
#include "Player.h"
#include "types/MapSizeType.h"
#include "Physics.h"
#include <string>

namespace MyEngine
{
    class Scene
    {
    private:
        Player _player;
    public:
        Scene();
        void Update(const Physics& physics, const std::string& userInput);
        void MoveNPC(const Physics& physics);

        const Player& GetPlayer() const { return _player; }
    };
}