#include <iostream>
#include <string>
#include <limits>
#include <cctype>

#ifdef _WIN32
#include <windows.h>
#endif

// ===========================================================================================
// Laboratorio de Programacion (LPR 5° Anio) - E.E.S.T. N.° 1 "Eduardo Ader" Vicente Lopez
// ACTIVIDAD 10: Simulador de Normativa de Celulares en el Aula (Ley 15.678)
// DOCENTE: Yamil Ganduglia
// ESTUDIANTE: Julian Fricker
// ===========================================================================================

static void configurarConsola() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

static std::string aMinusculas(std::string s) {
    for (char &c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

static bool leerSiNo(const std::string &pregunta) {
    while (true) {
        std::cout << pregunta << " (s/n): ";
        std::string entrada;
        if (!std::getline(std::cin, entrada)) {
            std::cin.clear();
            std::cout << "\nEntrada no disponible. Se asume 'n'.\n";
            return false;
        }

        entrada = aMinusculas(entrada);
        // Recortar espacios simples al inicio y final
        size_t inicio = entrada.find_first_not_of(" \t\r\n");
        size_t fin = entrada.find_last_not_of(" \t\r\n");
        if (inicio == std::string::npos) {
            std::cout << "Respuesta invalida. Ingrese 's' para si o 'n' para no.\n";
            continue;
        }
        entrada = entrada.substr(inicio, fin - inicio + 1);

        if (entrada == "s" || entrada == "si") return true;
        if (entrada == "n" || entrada == "no") return false;

        std::cout << "Respuesta invalida. Ingrese 's' para si o 'n' para no.\n";
    }
}

static void esperarEnter() {
    std::cout << "\nPresione ENTER para salir...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

int main() {
    configurarConsola();

    std::cout << "==================================================" << std::endl;
    std::cout << "=== SISTEMA DE ASESORAMIENTO NORMATIVO ESCOLAR ===" << std::endl;
    std::cout << "==================================================" << std::endl;
    std::cout << "Ley 15.678 - Uso de celulares en el aula" << std::endl;
    std::cout << std::endl;

    bool autorizacionDocente = leerSiNo("El docente dio autorizacion explicita con fines pedagogicos?");
    bool emergenciaFamiliar = false;

    if (!autorizacionDocente) {
        emergenciaFamiliar = leerSiNo("Existe una emergencia familiar real validada por preceptoria/direccion?");
    }

    std::cout << std::endl;
    std::cout << "Estado de Autorizacion Docente : " << (autorizacionDocente ? "true" : "false") << std::endl;
    std::cout << "Estado de Emergencia Validada  : " << (emergenciaFamiliar ? "true" : "false") << std::endl;
    std::cout << std::endl;

    if (autorizacionDocente) {
        std::cout << "[ACCESO PERMITIDO] El celular puede usarse solo para estudiar y aprender (fines pedagogicos)." << std::endl;
    } else if (emergenciaFamiliar) {
        std::cout << "[CANALIZACION INSTITUCIONAL] Gestionar la comunicacion urgente a traves de preceptoria y/o direccion." << std::endl;
    } else {
        std::cout << "[RESTRICCION LEY 15.678] Tu celular debe permanecer guardado en la mochila." << std::endl;
    }

    std::cout << "==================================================" << std::endl;
    esperarEnter();
    return 0;
}
