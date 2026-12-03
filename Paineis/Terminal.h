#ifndef TERMINAL_H
#define TERMINAL_H

#include <termios.h>
#include <unistd.h>
#include <poll.h>
#include <csignal>
#include <cstdint>
#include <iostream>

namespace Terminal {

enum class Tecla {
    NENHUMA, CIMA, BAIXO, ESQUERDA, DIREITA, ENTER, ESC, MAIS, MENOS, ESPACO, OUTRA
};

inline void limparTela()   { std::cout << "\033[2J\033[H" << std::flush; }
inline void irPara(uint32_t linha, uint32_t coluna) { std::cout << "\033[" << linha << ';' << coluna << 'H'; }
inline void esconderCursor() { std::cout << "\033[?25l" << std::flush; }
inline void mostrarCursor()  { std::cout << "\033[?25h" << std::flush; }

namespace detalhe {
    inline termios& original() { static termios t; return t; }
    inline bool& cru() { static bool b = false; return b; }
    // Ctrl+C: devolve o terminal ao normal antes de sair
    inline void aoInterromper(int) {
        tcsetattr(STDIN_FILENO, TCSANOW, &original());
        const char s[] = "\033[?25h\n";
        ssize_t r = write(STDOUT_FILENO, s, sizeof(s) - 1);
        (void)r;
        _exit(130);
    }
}

// RAII: coloca o terminal em modo "cru" (sem ENTER, sem eco) enquanto existir.
// Guards aninhados nao fazem nada, entao o painel de simulacao pode manter
// o modo cru durante todo o loop sem que cada lerTecla() o desligue/religue.
class ModoCru {
    bool dono;
public:
    ModoCru() : dono(!detalhe::cru()) {
        if (!dono) return;
        tcgetattr(STDIN_FILENO, &detalhe::original());
        termios n = detalhe::original();
        n.c_lflag &= ~(ICANON | ECHO);
        n.c_cc[VMIN] = 1; n.c_cc[VTIME] = 0;
        tcsetattr(STDIN_FILENO, TCSANOW, &n);
        detalhe::cru() = true;
        std::signal(SIGINT, detalhe::aoInterromper);
    }
    ~ModoCru() {
        if (!dono) return;
        tcsetattr(STDIN_FILENO, TCSANOW, &detalhe::original());
        detalhe::cru() = false;
        std::signal(SIGINT, SIG_DFL);
    }
    ModoCru(const ModoCru&) = delete;
    ModoCru& operator=(const ModoCru&) = delete;
};

// timeoutMs < 0 : bloqueia ate haver tecla.
// timeoutMs >= 0: devolve NENHUMA se nenhuma tecla chegar a tempo.
// Fim de entrada (EOF) e tratado como ESC para nao travar em loop.
inline Tecla lerTecla(int timeoutMs = -1) {
    ModoCru modo;
    pollfd pfd{STDIN_FILENO, POLLIN, 0};
    if (poll(&pfd, 1, timeoutMs) <= 0) return Tecla::NENHUMA;

    unsigned char c;
    ssize_t n = read(STDIN_FILENO, &c, 1);
    if (n == 0) return Tecla::ESC;
    if (n < 0)  return Tecla::NENHUMA;

    if (c == 27) {
        pollfd p2{STDIN_FILENO, POLLIN, 0};
        if (poll(&p2, 1, 30) <= 0) return Tecla::ESC;   // ESC sozinho
        unsigned char c2 = 0, c3 = 0;
        if (read(STDIN_FILENO, &c2, 1) == 1 && c2 == '[' && read(STDIN_FILENO, &c3, 1) == 1) {
            switch (c3) {
                case 'A': return Tecla::CIMA;
                case 'B': return Tecla::BAIXO;
                case 'C': return Tecla::DIREITA;
                case 'D': return Tecla::ESQUERDA;
            }
        }
        return Tecla::OUTRA;
    }
    switch (c) {
        case '\n': case '\r': return Tecla::ENTER;
        case 'w': case 'W':   return Tecla::CIMA;
        case 's': case 'S':   return Tecla::BAIXO;
        case 'a': case 'A':   return Tecla::ESQUERDA;
        case 'd': case 'D':   return Tecla::DIREITA;
        case '+': case '=':   return Tecla::MAIS;
        case '-': case '_':   return Tecla::MENOS;
        case ' ':             return Tecla::ESPACO;
        default:              return Tecla::OUTRA;
    }
}

} // namespace Terminal
#endif
