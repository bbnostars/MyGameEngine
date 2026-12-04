#pragma once
#include <string>
namespace MyEngine
{
    class InputMgr
    {
    private:
        std::string _userInput;

    public:
        InputMgr() = default;
        const std::string& GetUserInput() const { return _userInput; }

        void Update();
        void ReadUserInput();
        void CheckUserInput();
    };
}
