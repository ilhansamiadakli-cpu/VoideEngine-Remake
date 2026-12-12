#include <void/Engine.hpp>
#include <iostream>
#include "TerminalGuard.hpp"
#include <thread>
namespace VoideEngine {

Engine::Engine() = default;
Engine::~Engine() = default;

void Engine::run() {
    TerminalGuard guard; // Raw mode + alternatif ekran burada açılır
    std::cout << "Hello, World!" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(2));
}

} // namespace VoideEngine