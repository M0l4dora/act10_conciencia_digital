# Juego de naves en consola — Actividad 8

**Alumno:** Julián Fricker  
**Docente:** Yamil Ganduglia  
**Materia:** Laboratorio de Programación — EEST N.º 1 «Eduardo Ader»  
**Versión:** 1.0.0

## Descripción

Videojuego de combate espacial en consola desarrollado en C++17 con programación orientada a objetos. El jugador mueve una nave, esquiva asteroides y dispara para sumar puntos.

## Controles

- `W`, `A`, `S`, `D`: mover la nave.
- `ESPACIO`: disparo simple.
- `E`: disparo triple (funcionalidad adicional).
- `ESC`: finalizar la partida.

## Compilación

En Windows con MinGW-w64:

```bash
g++ -std=c++17 -O2 -Wall -Wextra src/main.cpp -o juegodenaves.exe
```

En Linux:

```bash
g++ -std=c++17 -O2 -Wall -Wextra src/main.cpp -o juegodenaves
./juegodenaves
```

En Windows, ejecutar `juegodenaves.exe` desde una terminal (CMD o PowerShell). El juego solicita el nombre del piloto antes de comenzar.

## Estructura

```text
juegodenaves/
├── .gitattributes
├── .gitignore
├── LICENSE
├── README.md
├── CHANGELOG.md
├── src/main.cpp
├── docs/
│   ├── InformeEEST1_LPR2026_ACT08_FrickerJulian_v1.0.0.pdf
│   └── manuales/
│       ├── manual_programador_v1.0.0.pdf
│       └── manual_usuario_v1.0.0.pdf
└── capturas/
```

## Repositorio

https://github.com/M0l4dora/juegodenaves.git

## Nota sobre la funcionalidad adicional

El PDF principal de la consigna remite a un anexo de 15 funcionalidades que no estaba incluido entre los archivos recibidos. Se implementó el disparo triple como ampliación funcional propia. Confirmar con el docente si corresponde a una de las opciones del anexo oficial.

## Ejecutable de Windows

El repositorio incluye un flujo de GitHub Actions que compila `juegodenaves.exe` en Windows y lo publica como artefacto descargable. El entorno de preparación no contaba con un compilador cruzado de Windows, por lo que no se adjunta un `.exe` sin verificar. Consultar la pestaña **Actions** del repositorio y descargar el artefacto `juegodenaves-windows-x64` cuando la compilación termine correctamente.

## Pruebas

Ver `docs/PRUEBAS.md` para los casos ejecutados y el estado de validación del ejecutable Windows. La captura real de consola debe agregarse en `capturas/combate_consola.png` después de ejecutar el juego en Windows.
