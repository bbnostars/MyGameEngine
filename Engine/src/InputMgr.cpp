#include "InputMgr.h"
#include <iostream>

namespace MyEngine
{
    void InputMgr::Update()
    {
        ReadUserInput();

        CheckUserInput();
    }

    void InputMgr::ReadUserInput()
    {
        std::cout << "Please make a decision" << std::endl;
        std::cout << "Your options are \"n\", \"e\", \"s\", \"w\", \"quit\"" << std::endl;
        std::cin >> _userInput;
    }

    void InputMgr::CheckUserInput()
    {
        if (_userInput == "quit")
            return;

        if (_userInput == "n" || _userInput == "e" || _userInput == "s" || _userInput == "w")
            return;

        std::cout << "Invalid input. Please try again." << std::endl;
    }
}