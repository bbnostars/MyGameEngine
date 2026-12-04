#include "Engine.h"
#include <iostream>

int main(int argc, char** argv) {

    MyEngine::Engine engine{};

    if (!engine.Init())
    {
        std::cerr << "Failed to initialize the engine." << std::endl;
        return -1;
    }
    
    engine.Run();
    
    return 0;
}