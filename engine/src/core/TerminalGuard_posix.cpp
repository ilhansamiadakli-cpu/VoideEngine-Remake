#include "TerminalGuard.hpp"
#include <iostream>
#include <unistd.h>

namespace VoideEngine {

TerminalGuard::TerminalGuard() {
  RawMode_ON();
  alternativeScreen_ON();
  showCursor_OFF();
}
void TerminalGuard::RawMode_ON() {
  if (is_raw)
    return;
  if (tcgetattr(STDIN_FILENO, &m_origTermios) == -1)
    return;
  struct termios raw = m_origTermios;

  raw.c_lflag &= ~(ICANON | ECHO);

  // MOTOR MODU: VMIN = 0. Tuş yoksa anında devam et! (Non-blocking)
  raw.c_cc[VMIN] = 0;
  raw.c_cc[VTIME] = 0;

  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) != -1)
    is_raw = true;
}
void TerminalGuard::RawMode_OFF() {
  if (is_raw) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &m_origTermios);
    is_raw = false;
  }
}
void TerminalGuard::alternativeScreen_ON() {
  std::cout << "\033[?1049h" << std::flush;
}
void TerminalGuard ::alternativeScreen_OFF() {
  std::cout << "\033[?1049l" << std::flush;
}
// İmleci gizle/göster (\033[?25l / \033[?25h)
void TerminalGuard ::showCursor_ON() {
  std ::cout << "\033[?25h" << std ::flush;
}
void TerminalGuard ::showCursor_OFF() {
  std ::cout << "\033[?25l" << std ::flush;
}

TerminalGuard ::~TerminalGuard() {
  alternativeScreen_OFF();
  showCursor_ON();
  RawMode_OFF();
}

} // namespace VoideEngine