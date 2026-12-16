# Juegos en C sobre libbgd3core

`pacman.c` (de `games/bgd-pacman`) y `galaxian.c` (de `games/bgd-galaxian`) son los juegos de BennuGD escritos en C puro con la API del core:
sin DCB ni intérprete. Cada proceso del `.prg` es una instancia (`bgdcore/process.h`).

    pacman   [--assets <directorio del juego>] [--auto N]
    galaxian [--assets <directorio del juego>] [--auto N]

`--assets` es el directorio del juego original con sus gráficos y sonidos (p. ej. `games/bgd-pacman`). `--auto N` juega solo N frames
e imprime un resumen (para pruebas). Se compilan con el resto de ejemplos (`cmake -S bgdcore -B build`; objetivos `pacman` y `galaxian`).
