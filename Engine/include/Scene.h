#pragma once
#include "MapHelper.h"
#include "Player.h"
#include "Physics.h"
#include <string>
#include "enum/GameStatus.h"

namespace MyEngine
{
    class Scene
    {
    private:

        Player _player;
        std::vector<int> _nearbyActorIndexThisFrame;
        int _contactActorIndexThisFrame = -1;
        // 注意这个vector要放在player的声明之后，因为player会改变hardcoded_actors的大小，
        // 而初始化该vector会根据hardcoded_actors的大小填充数据
        std::vector<bool> _scoreUpChance;
        GameStatus _gameStatus;

        const std::string _healthDownMsg = "health down";
        const std::string _scoreUpMsg = "score up";
        const std::string _youWinMsg = "you win";
        const std::string _gameOverMsg = "game over";

        void MoveNPC(const Physics& physics) const;
        void CalculateNearByAndContactActorIndex();
        void CalculatePlayerAndGameStatus();
        void HandleContactDialogueMsg();
        void HandleNearbyDialogueMsg();
        void HandleMsg(const std::string& dialogue, size_t actorIndex);
        bool ContainsMsg(const std::string& dialogue, const std::string& msg) const;
    public:
        Scene();
        void Update(const Physics& physics, const std::string& userInput);

        const Player& GetPlayer() const { return _player; }
        const std::vector<int>& TryGetNearbyActorIndexVectorThisFrame(bool& valid) const;
        int TryGetContactActorIndexThisFrame(bool& valid) const;
        GameStatus GetGameStatus() const { return _gameStatus; }
    };
}