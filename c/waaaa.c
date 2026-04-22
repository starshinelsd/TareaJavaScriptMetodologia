#include<stdio.h>
#include<stdlib.h>
#include<time.h>

void llenar_vector(int b[], int m);
int eliminar_valores(int b[], int m);
int buscar_vector_matriz(int **a, int n, int b[], int m);
void cuantas_veces(int **a, int n, int b[], int m);
void valor_mas_repetido(int **a, int n, int b[], int m);

int main() {
    int n, i, j, m, resultado;
    srand(time(NULL));

    printf("Ingrese el tamaño de la matriz NxN con N > 5: ");
    scanf("%d", &n);

    while(n <= 5) {
        printf("\nERROR: El tamaño de la matriz debe ser mayor a 5\n");
        printf("\nVuelva a ingresar el tamaño de la matriz: ");
        scanf("%d", &n);
    }

    // Asignación dinámica de la matriz
    int **a = (int **)malloc(n * sizeof(int *));
    for(i = 0; i < n; i++) {
        a[i] = (int *)malloc(n * sizeof(int));
    }

    for(i = 0; i < n; i++) {
        for(j = 0; j < n; j++) {
            a[i][j] = 20 + rand() % 61;
        }
    }

    printf("\nIngrese el tamaño del vector como máximo %d: ", (n / 2) + 1);
    scanf("%d", &m);

    while(m > (n / 2) + 1 || m <= 0) {
        if(m > (n / 2) + 1) {
            printf("\nERROR: El tamaño del vector debe ser como máximo %d\n", (n / 2) + 1);
            printf("\nVuelva a ingresar el tamaño del vector: ");
            scanf("%d", &m);
        }
        if(m <= 0) {
            printf("\nERROR: El tamaño del vector debe ser mayor a 0\n");
            printf("\nVuelva a ingresar el tamaño del vector: ");
            scanf("%d", &m);
        }
    }

    int b[m];
    printf("\nIngrese los números al vector (estos deben estar entre 20 y 80):\n");
    llenar_vector(b, m);
    m = eliminar_valores(b, m);

    resultado = buscar_vector_matriz(a, n, b, m);
    if(resultado == 0) {
        printf("\nEl vector no se encuentra en la matriz\n");
    }

    cuantas_veces(a, n, b, m);
    valor_mas_repetido(a, n, b, m);

    // Liberar memoria dinámica
    for(i = 0; i < n; i++) {
        free(a[i]);
    }
    free(a);

    return 0;
}

void llenar_vector(int b[], int m) {
    int i, valido;
    do {
        valido = 1;
        for(i = 0; i < m; i++) {
            scanf("%d", &b[i]);
            if(b[i] < 20 || b[i] > 80) {
                printf("\nEl valor está fuera del rango. Debe ingresar todos los valores nuevamente\n");
                valido = 0;
                break;
            }
        }
    } while(valido == 0);
}

int eliminar_valores(int b[], int m) {
    int i, j, k;
    for(i = 0; i < m; i++) {
        for(j = i + 1; j < m; j++) {
            if(b[i] == b[j]) {
                for(k = j; k < m - 1; k++) {
                    b[k] = b[k + 1];
                }
                m = m - 1;
                j = j - 1;
            }
        }
    }
    return m;
}

int buscar_vector_matriz(int **a, int n, int b[], int m) {
    int i, j, k, encontrado;
    for(i = 0; i < n; i++) {
        for(j = 0; j <= n - m; j++) {
            encontrado = 1;
            for(k = 0; k < m; k++) {
                if(a[i][j + k] != b[k]) {
                    encontrado = 0;
                    break;
                }
            }
            if(encontrado == 1) {
                printf("El vector se encuentra en la matriz desde [%d][%d] hasta [%d][%d].\n", i, j, i, j + m - 1);
                return 1;
            }
        }
    }
    return 0;
}

void cuantas_veces(int **a, int n, int b[], int m) {
    int i, k, j, cont;
    for(k = 0; k < m; k++) {
        cont = 0;
        for(i = 0; i < n; i++) {
            for(j = 0; j < n; j++) {
                if(a[i][j] == b[k]) {
                    cont++;
                }
            }
        }
        printf("\nEl elemento %d del vector se encuentra %d veces en la matriz\n", b[k], cont);
    }
}

void valor_mas_repetido(int **a, int n, int b[], int m) {
    int i, j, k, cont, mayor_frecuencia = 0, valor_mas_frecuente = b[0];
    for(k = 0; k < m; k++) {
        cont = 0;
        for(i = 0; i < n; i++) {
            for(j = 0; j < n; j++) {
                if(a[i][j] == b[k]) {
                    cont++;
                }
            }
        }
        if(cont > mayor_frecuencia) {
            mayor_frecuencia = cont;
            valor_mas_frecuente = b[k];
        }
    }
    printf("\nEl valor más repetido en el arreglo es %d, y se repite %d veces\n", valor_mas_frecuente, mayor_frecuencia);
}

