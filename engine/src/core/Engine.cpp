#include "TerminalGuard.hpp"
#include "core/Logger.hpp"
#include <iostream>
#include <thread>
#include <void/Engine.hpp>
namespace VoideEngine {

Engine::Engine() = default;
Engine::~Engine() = default;

void Engine::run() {
  Logger::setTarget(LogTarget::File, "engine.log");
  Logger::info("VoideEngine baslatiliyor...");

  TerminalGuard guard;
  Logger::info("TerminalGuard aktif.");
  std::cout << "merhaba ulen" << std::endl;
  std::this_thread::sleep_for(std::chrono::seconds(2));

  Logger::info("Motor kapaniyor.");
  Logger::shutdown();
}

} // namespace VoideEngine