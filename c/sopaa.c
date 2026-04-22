#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void ingresarLetras(char palabras[][100], int k, int n, char a[100][100]);
void llenarMatrizAleatoria(char a[100][100], int n);
void generarMatrizNula(char a[100][100], int n);
void convertirMayusculas(char palabra[]);
void colocarPalabraAleatoria(char a[100][100], char palabra[], int n);
int compararPalabras(char palabra1[], char palabra2[]);
int buscarPalabra(char a[100][100], int n, char palabra[], int *inicioX, int *inicioY, int *finX, int *finY, char *direccion);

int main() {
    int n, k, intentos = 3, encontradas = 0;
    char palabra[100];
    time_t inicio, fin;

    srand(time(NULL));

    printf("Ingrese la dimension de la matriz (Minimo 10 y Maximo 35): ");
    scanf("%d", &n);
    while (n < 10 || n > 35) {
        printf("\nError: la dimension de la matriz debe ser (Minimo 10 y Maximo 35)\n");
        printf("\nVuelva a ingresar la dimension de la matriz: ");
        scanf("%d", &n);
    }

    char a[100][100];
    generarMatrizNula(a, n);

    printf("\nIngrese cuantas palabras ingresar (Minimo %d y como Maximo %d): ", n / 2, 2 * n);
    scanf("%d", &k);
    while (k < n / 2 || k > 2 * n) {
        printf("\nError: la cantidad de palabras a ingresar debe ser (Minimo %d y como Maximo %d)\n", n / 2, 2 * n);
        printf("\nVuelva a ingresar la cantidad de palabras a ingresar: ");
        scanf("%d", &k);
    }

    char palabras[k][100];
    printf("\nIngrese las %d palabras (estas deben ser de tamaño mayor o igual a 2 o menor o igual a %d):\n", k, n);
    ingresarLetras(palabras, k, n, a);

    llenarMatrizAleatoria(a, n);

    printf("\nSopa de letras generada:\n");
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%c ", a[i][j]);
        }
        printf("\n");
    }

    time(&inicio);

    while (intentos > 0 && encontradas < k) {
        int inicioX, inicioY, finX, finY;
        char direccion[10];  // Modificado para usar una cadena

        printf("\nIngrese una palabra para buscar: ");
        scanf("%s", palabra);
        convertirMayusculas(palabra);

        int encontrada = 0;
        for (i = 0; i < k; i++) {
            if (compararPalabras(palabra, palabras[i]) && buscarPalabra(a, n, palabra, &inicioX, &inicioY, &finX, &finY, direccion)) {
                encontrada = 1;
                printf("Palabra encontrada en posición inicial (%d, %d) y posición final (%d, %d) en dirección %s\n", inicioX + 1, inicioY + 1, finX + 1, finY + 1, direccion);
                encontradas++;
                break;
            }
        }

        if (!encontrada) {
            printf("Palabra no encontrada o ya ha sido encontrada previamente. Intento incorrecto.\n");
            intentos--;
        }
        printf("Intentos restantes: %d\n", intentos);
    }

    time(&fin);

    if (encontradas == k) {
        printf("\n¡Felicidades! Has encontrado todas las palabras.\n");
    } else {
        printf("\nJuego terminado. Has agotado tus intentos.\n");
    }

    double tiempoTotal = difftime(fin, inicio);
    printf("Tiempo total de juego: %.2f segundos\n", tiempoTotal);

    return 0;
}

void ingresarLetras(char palabras[][100], int k, int n, char a[100][100]) {
    int i;
    for (i = 0; i < k; i++) {
        printf("Palabra %d: ", i + 1);
        scanf("%s", palabras[i]);
        while (strlen(palabras[i]) > n || strlen(palabras[i]) < 2) {
            printf("\nError: el tamaño de la palabra debe ser de tamaño mayor o igual a 2 o menor o igual a %d\n", n);
            printf("\nVuelva a ingresar la palabra:\n");
            scanf("%s", palabras[i]);
        }
        convertirMayusculas(palabras[i]);
        colocarPalabraAleatoria(a, palabras[i], n);
    }
}

void convertirMayusculas(char palabra[]) {
    int i = 0;
    while (palabra[i] != '\0') {
        if (palabra[i] >= 'a' && palabra[i] <= 'z') {
            palabra[i] -= ('a' - 'A');
        }
        i++;
    }
}

void generarMatrizNula(char a[100][100], int n) {
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            a[i][j] = '@';
        }
    }
}

void llenarMatrizAleatoria(char a[100][100], int n) {
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (a[i][j] == '@') {
                a[i][j] = 'A' + rand() % 26;
            }
        }
    }
}

int compararPalabras(char palabra1[], char palabra2[]) {
    int i = 0;
    while (palabra1[i] != '\0' && palabra2[i] != '\0') {
        if (palabra1[i] != palabra2[i]) {
            return 0;
        }
        i++;
    }
    return palabra1[i] == '\0' && palabra2[i] == '\0';
}

int buscarPalabra(char a[100][100], int n, char palabra[], int *inicioX, int *inicioY, int *finX, int *finY, char *direccion) {
    int len = strlen(palabra);
    int i, j, dir, l;

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            for (dir = 0; dir < 4; dir++) {
                int match = 1;

                for (l = 0; l < len; l++) {
                    int x = i + (dir == 1 ? l : dir == 3 ? -l : 0);
                    int y = j + (dir == 0 ? l : dir == 2 ? -l : 0);

                    if (x < 0 || x >= n || y < 0 || y >= n || a[x][y] != palabra[l]) {
                        match = 0;
                        break;
                    }
                }

                if (match) {
                    *inicioX = i;
                    *inicioY = j;
                    *finX = i + (dir == 1 ? len - 1 : dir == 3 ? -(len - 1) : 0);
                    *finY = j + (dir == 0 ? len - 1 : dir == 2 ? -(len - 1) : 0);

                    // Asignar dirección
                    if (dir == 0) {
                        strcpy(direccion, "derecha");
                    } else if (dir == 1) {
                        strcpy(direccion, "abajo");
                    } else if (dir == 2) {
                        strcpy(direccion, "izquierda");
                    } else {
                        strcpy(direccion, "arriba");
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

void colocarPalabraAleatoria(char a[100][100], char palabra[], int n) {
    int len = strlen(palabra);
    int direccion = rand() % 4;
    int x, y, valido = 0;
    int i;

    while (!valido) {
        x = rand() % n;
        y = rand() % n;
        valido = 1;

        for (i = 0; i < len; i++) {
            int newX = x + (direccion == 1 ? i : direccion == 3 ? -i : 0);
            int newY = y + (direccion == 0 ? i : direccion == 2 ? -i : 0);

            if (newX < 0 || newX >= n || newY < 0 || newY >= n || a[newX][newY] != '@') {
                valido = 0;
                break;
            }
        }
    }

    for (i = 0; i < len; i++) {
        int newX = x + (direccion == 1 ? i : direccion == 3 ? -i : 0);
        int newY = y + (direccion == 0 ? i : direccion == 2 ? -i : 0);
        a[newX][newY] = palabra[i];
    }
}

