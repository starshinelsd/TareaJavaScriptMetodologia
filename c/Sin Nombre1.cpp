#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // para usar usleep en sistemas POSIX

// Tamaño de la cuadrícula
#define ROWS 10
#define COLS 10

// Función para imprimir la cuadrícula en la consola
void printGrid(int grid[ROWS][COLS]) {
    printf("\n");
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (grid[i][j] == 1)
                printf("# "); // célula viva
            else
                printf("  "); // célula muerta
        }
        printf("\n");
    }
}

// Función para contar los vecinos vivos de una célula en la posición (x, y)
int countNeighbors(int grid[ROWS][COLS], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if (!(i == 0 && j == 0)) { // excluye la propia célula
                int neighborX = x + i;
                int neighborY = y + j;
                // verifica si el vecino está dentro de los límites y es una célula viva
                if (neighborX >= 0 && neighborX < ROWS && neighborY >= 0 && neighborY < COLS) {
                    if (grid[neighborX][neighborY] == 1)
                        ++count;
                }
            }
        }
    }
    return count;
}

// Función para aplicar las reglas del Juego de la Vida de Conway
void applyRules(int grid[ROWS][COLS]) {
    int newGrid[ROWS][COLS];

    // Itera sobre cada célula en la cuadrícula
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            int neighbors = countNeighbors(grid, i, j);

            // Aplica las reglas del juego
            if (grid[i][j] == 1) { // célula viva
                if (neighbors < 2 || neighbors > 3)
                    newGrid[i][j] = 0; // muere por sobrepoblación o soledad
                else
                    newGrid[i][j] = 1; // sobrevive
            } else { // célula muerta
                if (neighbors == 3)
                    newGrid[i][j] = 1; // nace
                else
                    newGrid[i][j] = 0; // permanece muerta
            }
        }
    }

    // Copia el nuevo estado de la cuadrícula de vuelta a la cuadrícula original
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            grid[i][j] = newGrid[i][j];
        }
    }
}

int main() {
    // Inicializa la cuadrícula con un patrón estático inicial
    int grid[ROWS][COLS] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 1, 1, 0, 0, 0, 0},
        {0, 0, 0, 0, 1, 1, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    // Ejecuta el juego por 20 generaciones
    for (int generation = 0; generation < 20; ++generation) {
        printf("Generación %d:\n", generation);
        printGrid(grid);
        applyRules(grid);
        usleep(500000); // espera medio segundo entre generaciones (para sistemas POSIX)
        // Windows: usa Sleep(500) en lugar de usleep(500000)
        system("clear"); // limpia la consola para mostrar la nueva generación
    }

    return 0;
}

