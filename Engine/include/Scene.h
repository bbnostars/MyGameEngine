#pragma once
#include "MapHelper.h"
#include "Player.h"
#include "Physics.h"
#include <string>

namespace MyEngine
{
    class Scene
    {
    private:
        Player _player;
        std::vector<int> nearbyActorIndexThisFrame;
        int contactActorIndexThisFrame;

        void MoveNPC(const Physics& physics) const;
        void CalculateNearByAndContactActor();
    public:
        Scene();
        void Update(const Physics& physics, const std::string& userInput);

        const Player& GetPlayer() const { return _player; }
        const std::vector<int>& GetNearbyActorIndexVectorThisFrame() const { return nearbyActorIndexThisFrame; }
        int GetContactActorIndexThisFrame() const { return contactActorIndexThisFrame; }
    };
}