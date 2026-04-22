#include<stdio.h>

int main() {
    int cantidad_numeros, a[12], par[6], imp[6], n, cant_par = 0, cant_imp = 0, i;
    float prom_par, prom_imp, suma_par= 0 , suma_imp= 0;

    do {
        printf("Ingrese la cantidad de numeros en el arreglo (entre 8 y 12): ");
        scanf("%d", &cantidad_numeros);

        if (cantidad_numeros < 8 || cantidad_numeros > 12) {
            printf("La cantidad de numeros ingresada no esta dentro del rango.\n");
        }
    } while (cantidad_numeros < 8 || cantidad_numeros > 12);

    for (i = 0; i < cantidad_numeros; i++) {
        printf("Ingrese numeros en el arreglo en el indice [%d]:  ",i);
        scanf("%d", &n);
        a[i] = n;
    }

    for (i = 0; i < cantidad_numeros; i++) {
        if (a[i] % 2 == 0) {
            par[cant_par] = a[i];
            cant_par = cant_par + 1;
        } else {
            imp[cant_imp] = a[i];
            cant_imp = cant_imp + 1;
        }
    }
    for (i = 0; i < cant_par; i++) {
        suma_par = suma_par + par[i];
    }
    prom_par = suma_par / cant_par;
    
    for (i = 0; i < cant_imp; i++) {
       suma_imp = suma_imp + imp[i];
    }
    prom_imp = suma_imp / cant_imp;

    printf("Los numeros pares fueron: ");
    for (i = 0; i < cant_par; i++) {
        printf("%d ", par[i]);
    }
    printf("\n");

    printf("Los numeros impares fueron: ");
    for (i = 0; i < cant_imp; i++) {
        printf("%d ", imp[i]);
    }
    printf("\n");
    
    printf("El promedio de los numeros pares fue de: %.2f.\n",prom_par);
    printf("El promedio de los numeros impares fue de: %.2f.\n",prom_imp);
	
    return 0;
}

