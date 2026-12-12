#pragma once
#include <termios.h>
namespace VoideEngine {

class TerminalGuard{
    public:
        TerminalGuard();
        ~TerminalGuard();
        //kopyalanamaz
        TerminalGuard(const TerminalGuard&) = delete;
        TerminalGuard& operator=(const TerminalGuard&) = delete;

        // Taşımayı da yasaklamak istersen (sadece tanımlanan scope'ta yaşar)
        TerminalGuard(TerminalGuard&&) = delete;
        TerminalGuard& operator=(TerminalGuard&&) = delete;


    private:
        void alternativeScreen_ON();
        void alternativeScreen_OFF();
        void showCursor_ON();
        void showCursor_OFF();
        void RawMode_ON();
        void RawMode_OFF();
        struct termios m_origTermios;
        bool is_raw = false;
};
}