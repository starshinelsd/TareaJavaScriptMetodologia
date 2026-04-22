#include <stdio.h>
#include <stdlib.h> // Necesario para la función rand

int main() {
    int filas, columnas;

    // Solicitar al usuario el tamaño de la matriz
    printf("Ingrese el tamaño de la matriz (filas x columnas): ");
    scanf("%d %d", &filas, &columnas);

    int matriz[filas][columnas];

    int opcion;
    printf("Ingrese 1 para escribir el estado inicial manualmente o 2 para generar aleatoriamente: ");
    scanf("%d", &opcion);

    if (opcion == 1) {
        // Solicitar al usuario el patrón inicial de la matriz
        printf("Ingrese el patrón inicial (0 para muerta, 1 para viva):\n");
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < columnas; j++) {
                scanf("%d", &matriz[i][j]);
            }
        }
    } else if (opcion == 2) {
        // Generar patrón inicial aleatorio
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < columnas; j++) {
                matriz[i][j] = (rand() % 2); // 0 o 1 aleatorio
            }
        }
    } else {
        printf("Opcion invalida\n");
        return 1;
    }

    int generaciones;
    // Solicitar al usuario el número de generaciones a simular
    printf("Ingrese el numero de generaciones: ");
    scanf("%d", &generaciones);

    // Ciclo principal para simular las generaciones del Juego de la Vida
    for (int gen = 0; gen < generaciones; gen++) {
        printf("Generacion %d:\n", gen);
        // Imprimir el estado actual de la matriz
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < columnas; j++) {
                // Imprimir el estado de la célula (viva 'x' o muerta '.')
                printf("%c ", matriz[i][j] ? 'x' : '.');
            }
            printf("\n");
        }

        // Crear una nueva matriz para almacenar la siguiente generación
        int nueva_matriz[filas][columnas];

        // Aplicar las reglas del Juego de la Vida para cada célula
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < columnas; j++) {
                // Contar vecinos vivos
                int vecinos = 0;

                // Recorrer los vecinos de la célula actual (incluyéndose a sí misma)
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        // Ignorar la celda actual
                        if (k == 0 && l == 0) continue;

                        // Coordenadas del vecino
                        int vecino_fila = i + k;
                        int vecino_columna = j + l;

                        // Verificar límites de la matriz y contar vecinos vivos
                        if (vecino_fila >= 0 && vecino_fila < filas && vecino_columna >= 0 && vecino_columna < columnas) {
                            vecinos += matriz[vecino_fila][vecino_columna];
                        }
                    }
                }

                // Aplicar las reglas del Juego de la Vida
                if (matriz[i][j] == 1) { // Célula viva
                    if (vecinos < 2 || vecinos > 3) {
                        nueva_matriz[i][j] = 0; // Muere por soledad o sobrepoblación
                    } else {
                        nueva_matriz[i][j] = 1; // Permanece viva
                    }
                } else { // Célula muerta
                    if (vecinos == 3) {
                        nueva_matriz[i][j] = 1; // Revive por reproducción
                    } else {
                        nueva_matriz[i][j] = 0; // Permanece muerta
                    }
                }
            }
        }

        // Actualizar la matriz original con la nueva generación
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < columnas; j++) {
                matriz[i][j] = nueva_matriz[i][j];
            }
        }
    }

    return 0;
}
