#include <void/Engine.hpp>
#include <iostream>

namespace void_engine {

Engine::Engine() = default;
Engine::~Engine() = default;

void Engine::run() {
    std::cout << "VoidEngine hazir.\n";
}

} // namespace void_engine