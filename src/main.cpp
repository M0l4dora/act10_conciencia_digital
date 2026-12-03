/*
 * EEST N.º 1 "Eduardo Ader" - Laboratorio de Programación
 * Actividad 8: Programación Orientada a Objetos - Juego de naves
 * Alumno: Julián Fricker | Docente: Yamil Ganduglia
 * Versión: 1.0.0
 * Compilación: g++ -std=c++17 -O2 src/main.cpp -o juegodenaves
 */
#include <algorithm>
#include <chrono>
#include <cctype>
#include <iostream>
#include <random>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
  #include <windows.h>
  #include <conio.h>
#else
  #include <sys/select.h>
  #include <termios.h>
  #include <unistd.h>
  #include <cstdlib>
#endif

using namespace std;

namespace Consola {
#ifdef _WIN32
    HANDLE salida = GetStdHandle(STD_OUTPUT_HANDLE);
    void posicionar(int x, int y) {
        COORD p{static_cast<SHORT>(x), static_cast<SHORT>(y)};
        SetConsoleCursorPosition(salida, p);
    }
    void ocultarCursor() {
        CONSOLE_CURSOR_INFO info{};
        info.dwSize = 1; info.bVisible = FALSE;
        SetConsoleCursorInfo(salida, &info);
    }
    void limpiar() { system("cls"); }
    bool hayTecla() { return _kbhit() != 0; }
    char leerTecla() { return static_cast<char>(_getch()); }
#else
    termios modoOriginal{};
    bool modoActivo = false;
    void restaurarTerminal() {
        if (modoActivo) { tcsetattr(STDIN_FILENO, TCSANOW, &modoOriginal); modoActivo = false; }
    }
    void prepararTerminal() {
        if (tcgetattr(STDIN_FILENO, &modoOriginal) == 0) {
            termios nuevo = modoOriginal;
            nuevo.c_lflag &= static_cast<unsigned long>(~(ICANON | ECHO));
            nuevo.c_cc[VMIN] = 0; nuevo.c_cc[VTIME] = 0;
            tcsetattr(STDIN_FILENO, TCSANOW, &nuevo);
            modoActivo = true;
            atexit(restaurarTerminal);
        }
    }
    void posicionar(int x, int y) { cout << "\033[" << y + 1 << ';' << x + 1 << 'H'; }
    void ocultarCursor() { cout << "\033[?25l"; }
    void limpiar() { cout << "\033[2J\033[H"; }
    bool hayTecla() {
        timeval tv{0, 0}; fd_set fds; FD_ZERO(&fds); FD_SET(STDIN_FILENO, &fds);
        return select(STDIN_FILENO + 1, &fds, nullptr, nullptr, &tv) > 0;
    }
    char leerTecla() { char c = 0; if (read(STDIN_FILENO, &c, 1) == 1) return c; return 0; }
#endif
    void mostrar() { cout.flush(); }
}

constexpr int ANCHO = 78;
constexpr int ALTO = 25;

class Nave {
private:
    int x, y;
    int vidas;
public:
    Nave(int posX, int posY, int cantidadVidas) : x(posX), y(posY), vidas(max(0, cantidadVidas)) {}
    int getX() const { return x; }
    int getY() const { return y; }
    int getVidas() const { return vidas; }
    void reducirVida() { if (vidas > 0) --vidas; }
    void mover(char tecla) {
        if (tecla == 'a' && x > 1) --x;
        if (tecla == 'd' && x < ANCHO - 5) ++x;
        if (tecla == 'w' && y > 4) --y;
        if (tecla == 's' && y < ALTO - 4) ++y;
    }
    void pintar() const {
        Consola::posicionar(x, y);     cout << " ^ ";
        Consola::posicionar(x, y + 1); cout << "(O)";
        Consola::posicionar(x, y + 2); cout << "^^^";
    }
    void borrar() const {
        for (int i = 0; i < 3; ++i) { Consola::posicionar(x, y + i); cout << "   "; }
    }
};

class Asteroide {
private:
    int x, y;
public:
    Asteroide(int posX, int posY) : x(posX), y(posY) {}
    int getX() const { return x; }
    int getY() const { return y; }
    void mover(mt19937& azar) {
        ++y;
        if (y >= ALTO - 1) { uniform_int_distribution<int> dist(2, ANCHO - 2); x = dist(azar); y = 4; }
    }
    void pintar() const { Consola::posicionar(x, y); cout << 'O'; }
    void borrar() const { Consola::posicionar(x, y); cout << ' '; }
};

class Bala {
private:
    int x, y;
public:
    Bala(int posX, int posY) : x(posX), y(posY) {}
    int getX() const { return x; }
    int getY() const { return y; }
    void mover() { --y; }
    bool fueraDeRango() const { return y < 4; }
    void pintar() const { Consola::posicionar(x, y); cout << '|'; }
    void borrar() const { Consola::posicionar(x, y); cout << ' '; }
};

int main() {
    string nombrePiloto;
    cout << "==============================================\n"
         << "       SIMULADOR DE COMBATE ESPACIAL\n"
         << "==============================================\n"
         << "Ingresa tu nombre y apellido: ";
    getline(cin, nombrePiloto);
    if (nombrePiloto.empty()) nombrePiloto = "Piloto sin nombre";
    if (nombrePiloto.size() > 28) nombrePiloto = nombrePiloto.substr(0, 28);

    mt19937 azar(static_cast<unsigned int>(chrono::steady_clock::now().time_since_epoch().count()));
    uniform_int_distribution<int> posX(2, ANCHO - 2), posY(4, 9);
    Nave jugador(ANCHO / 2, ALTO - 5, 3);
    vector<Asteroide> asteroides;
    vector<Bala> balas;
    for (int i = 0; i < 5; ++i) asteroides.emplace_back(posX(azar), posY(azar));

    int puntos = 0;
    int enfriamientoTriple = 0;
    bool salir = false;
    bool gameOver = false;
    Consola::limpiar(); Consola::ocultarCursor();

    while (!salir && !gameOver) {
        Consola::posicionar(1, 0); cout << "PILOTO: " << nombrePiloto << "                         ";
        Consola::posicionar(1, 1); cout << "VIDAS: " << jugador.getVidas() << "   PUNTOS: " << puntos << "   E: DISPARO TRIPLE   ESC: SALIR   ";
        Consola::posicionar(0, 3); cout << string(ANCHO, '-');
        Consola::posicionar(0, ALTO); cout << string(ANCHO, '-');

        if (Consola::hayTecla()) {
            char tecla = Consola::leerTecla();
            tecla = static_cast<char>(tolower(static_cast<unsigned char>(tecla)));
            if (tecla == 27) { salir = true; break; }
            if (tecla == 'e' && enfriamientoTriple == 0) {
                balas.emplace_back(jugador.getX() + 1, jugador.getY() - 1);
                balas.emplace_back(jugador.getX(), jugador.getY());
                balas.emplace_back(jugador.getX() + 2, jugador.getY());
                enfriamientoTriple = 35;
            } else if (tecla == ' ') {
                balas.emplace_back(jugador.getX() + 1, jugador.getY() - 1);
            } else {
                jugador.borrar(); jugador.mover(tecla); jugador.pintar();
            }
        }

        if (enfriamientoTriple > 0) --enfriamientoTriple;
        for (auto& bala : balas) bala.borrar();
        for (auto& bala : balas) bala.mover();
        balas.erase(remove_if(balas.begin(), balas.end(), [](const Bala& b) { return b.fueraDeRango(); }), balas.end());
        for (const auto& bala : balas) bala.pintar();

        for (auto& asteroide : asteroides) asteroide.borrar();
        for (auto& asteroide : asteroides) asteroide.mover(azar);
        for (auto& asteroide : asteroides) asteroide.pintar();

        for (auto& asteroide : asteroides) {
            const bool golpeJugador = asteroide.getX() >= jugador.getX() - 1 && asteroide.getX() <= jugador.getX() + 3 &&
                asteroide.getY() >= jugador.getY() && asteroide.getY() <= jugador.getY() + 2;
            if (golpeJugador) {
                jugador.borrar(); jugador.reducirVida();
                asteroide.borrar(); asteroide = Asteroide(posX(azar), 4);
                jugador.pintar();
                if (jugador.getVidas() == 0) gameOver = true;
            }
        }

        for (size_t i = 0; i < asteroides.size(); ++i) {
            for (size_t j = 0; j < balas.size();) {
                if (asteroides[i].getX() == balas[j].getX() && abs(asteroides[i].getY() - balas[j].getY()) <= 1) {
                    balas[j].borrar(); balas.erase(balas.begin() + static_cast<long>(j));
                    asteroides[i].borrar(); asteroides[i] = Asteroide(posX(azar), 4);
                    ++puntos;
                    break;
                } else ++j;
            }
        }
        Consola::mostrar();
        this_thread::sleep_for(chrono::milliseconds(40));
    }

    Consola::limpiar(); Consola::posicionar(2, 4);
    if (gameOver) cout << "FIN DEL JUEGO: " << nombrePiloto << ", te quedaste sin vidas.";
    else cout << "Partida finalizada. Gracias por jugar, " << nombrePiloto << ".";
    Consola::posicionar(2, 6); cout << "Puntuacion final: " << puntos;
    Consola::posicionar(2, 8); cout << "Presiona una tecla para cerrar...";
#ifdef _WIN32
    _getch();
#else
    cin.get();
#endif
    cout << "\033[?25h\n";
    return 0;
}
