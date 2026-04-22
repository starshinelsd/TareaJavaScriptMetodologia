#include <stdio.h>
#include <string.h>

struct estudiante{
	char nombre[25];
	char identificacion[6];
	float calificaciones[5];
};

void agregarEstudiante(struct estudiante estudiantes[], int x){
	printf("Ingrese el nombre del estudiante: \n");
	scanf("%s",&estudiantes[x].nombre);
	printf("Ingrese la identificacion del estudiante: \n");
	scanf("%s",&estudiantes[x].identificacion);
	printf("Ingrese las calificaciones del estudiante: \n");
	for(int i=0;i<5;i++){
		printf("Ingrese la calificacion numero [%d]: \n",i+1);
		scanf("%f",&estudiantes[x].calificaciones[i]);
	}
}

void actualizarCalificaciones(struct estudiante estudiantes[], int cantidad){
	char id[6];
	printf("Ingrese la identificacion del estudiante: ");
	scanf("%s",&id);
	for(int i=0;i<cantidad;i++){
	    if (strcmp(estudiantes[i].identificacion, id) == 0){
	    	printf("Ingrese las nuevas calificaciones para el estudiante: \n");
	    	for(int j=0;j<5;j++){
				printf("Ingrese la calificacion numero [%d]: \n",j+1);
				scanf("%f",&estudiantes[i].calificaciones[j]);
			}
		return;
		}
	}
	printf("Estudiante no encontrado.\n");

}

void calcularPromedio(struct estudiante estudiantes[], int cantidad) {
	float suma=0,prom;
	for(int i=0;i<cantidad;i++){
		for(int j=0;j<5;j++){
			suma+=estudiantes[i].calificaciones[j];
		}
		prom=suma/5;
		printf("El promedio del estudiante %s es de: %2.f\n",estudiantes[i].nombre,prom);
		suma=0;
	}
}

void encontrarEstudiante(struct estudiante estudiantes[], int cantidad) {
    if (cantidad == 0) {
        printf("No hay estudiantes.\n");
        return;
    }
    int mejorIndice = 0, peorIndice = 0;
    float mejorPromedio = 0, peorPromedio = 10; 

    for (int i = 0; i < cantidad; i++) {
        float suma = 0;
        for (int j = 0; j < 5; j++) {
            suma += estudiantes[i].calificaciones[j];
        }
        float promedioActual = suma / 5;
        
        if (promedioActual > mejorPromedio) {
            mejorPromedio = promedioActual;
            mejorIndice = i;
        }
        if (promedioActual < peorPromedio) {
            peorPromedio = promedioActual;
            peorIndice = i;
        }
    }

    printf("Estudiante con mejor promedio: %s (%.2f)\n", estudiantes[mejorIndice].nombre, mejorPromedio);
    printf("Estudiante con peor promedio: %s (%.2f)\n", estudiantes[peorIndice].nombre, peorPromedio);
}

int main(){
	struct estudiante estudiantes[30];
	int op,x=0;
	do{
		printf("MENU\n");
		printf("Eliga una opcion: \n");
		printf("1.- Agregar a un estudiante\n");
		printf("2.- Actalizar calificaciones\n");
		printf("3.- Promedio de calificaciones por estudiante\n");
		printf("4.- Estudiante con promedio mas alto y mas bajo\n");
		printf("5.- Salir\n");
		scanf("%d",&op);
	if(op==1){
		agregarEstudiante(estudiantes,x);
		x++;
	}
	else if(op==2){
		actualizarCalificaciones(estudiantes,x);
	}
	else if(op==3){
		calcularPromedio(estudiantes,x);
	}
	else if(op==4){
		encontrarEstudiante(estudiantes,x);
	}
	else if(op!=5){
		printf("Opcion invalida.\n");
	}
	}while(op!=5);
	return 0;
}
