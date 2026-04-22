#include <stdio.h>

int main() {
    char a[100], b[1000]; 

    printf("Ingrese la cadena a: ");
    gets(a);

    printf("Ingrese la cadena b: ");
    gets(b);

    int esta_contenida = 0, coincide = 0;
    int i, j;
   
    for (i = 0; b[i] != '\0' && !esta_contenida; i++) {
        j = 0;
        while (a[j] != '\0' && b[i + j] == a[j]) {
            j++;
        }
        if (a[j] == '\0') {
            esta_contenida = 1;
            coincide = 1;
        } else {
            if (coincide) {
                i -= j;
                coincide = 0;
            }
        }
    }

    if (esta_contenida == 1) 
        printf("La cadena 'a' esta contenida en la cadena 'b'.\n");
	else 
        printf("La cadena 'a' no esta contenida en la cadena 'b'.\n");
    
    return 0;
}
