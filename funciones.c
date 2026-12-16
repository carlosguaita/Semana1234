#include <stdio.h>
#include <string.h>
#include "funciones.h"

float validarFloatRango(float a, float b){
    float num;
    int val;
    do
    {
        val = scanf("%f",&num);
        while ((getchar())!='\n');
        if (num < a || num > b || val != 1)
        {
            printf("Error: el valor ingresado es incorrecto\n");
        }
    } while (num < a || num > b || val != 1);
    return num;
}

void leerCadena(char *cadena, int n){
    fgets(cadena,n,stdin);
    int len = strlen(cadena) - 1;
    cadena[len] = '\0';
}

Carrera crearCarrera(int cont){
    Carrera carrera;
    printf("Ingrese los datos de la carrera:\n");
    carrera.ID = cont;
    printf("Nombre: ");
    leerCadena(carrera.nombre,100);
    guardarCarrera(&carrera);
    return carrera;
}

void editarCarrera(Carrera *carreras){
    int idCar=0;
    Carrera *carrera;
    char nuevoNombre[100];
    printf("Seleccione la carrera a editar:\n");
    int contC = imprimirCarreras(carreras);
    printf(">> ");
    idCar = validarFloatRango(0,contC-1);
    carrera = (carreras + idCar);
    printf("Ingrese el nuevo nombre: ");
    leerCadena(nuevoNombre,100);
    strcpy(carrera->nombre,nuevoNombre);
    actualizarCarrera(carrera);
    printf("Carrera Editada\n");
}

Estudiante crearEstudiante(Carrera *carreras, int contE){
    Estudiante estudiante;
    int idCar=0;
    printf("Ingrese los datos del estudiante:\n");
    estudiante.ID = contE;
    printf("Nombre: ");
    leerCadena(estudiante.nombre,100);
    printf("Edad: ");
    estudiante.edad = validarFloatRango(1,40);
    printf("Seleccione una carrera:\n");
    int contC = imprimirCarreras(carreras);
    printf(">> ");
    idCar = validarFloatRango(0,contC-1);
    estudiante.idCarrera = (carreras + idCar)->ID;
    guardarEstudiante(&estudiante);
    return estudiante;
}

Materia crearMateria(int cont){
    Materia materia;
    printf("Ingrese los datos de la materia:\n");
    materia.ID = cont;
    printf("Nombre: ");
    leerCadena(materia.nombre,100);
    printf("Numero de Creditos: ");
    materia.creditos = validarFloatRango(1,4);
    return materia;
}

int imprimirCarreras(Carrera *carreras){
    int cont = leerTodaslasCarreras(carreras);
    printf("ID\t\tNombre\n");
    for (int i = 0; i < cont; i++)
    {
        printf("%d\t\t%s\n",(carreras + i)->ID,
                            (carreras + i)->nombre);
    }
    return cont;
}

void imprimirMaterias(Materia *materias, int cont){
    printf("ID\t\tNombre\t\tNum. Cred.\n");
    for (int i = 0; i < cont; i++)
    {
        printf("%d\t\t%s\t\t%d\n",(materias + i)->ID,
                                  (materias + i)->nombre,
                                  (materias + i)->creditos);
    }
}

int imprimirEstudiantes(Estudiante *estudiantes){
    int cont = leerTodaslosEstudiantes(estudiantes);
    printf("ID\t\tNombre\t\tEdad\t\tCarrera\n");
    for (int i = 0; i < cont; i++)
    {
        Carrera carrera;
        leerCarreraID(&carrera,(estudiantes + i)->idCarrera);
        printf("%d\t\t%s\t\t%d\t\t%s\n",(estudiantes + i)->ID,
                                        (estudiantes + i)->nombre,
                                        (estudiantes + i)->edad,
                                        carrera.nombre);
    }
    return cont;
}

void guardarCarrera(Carrera *carrera){
    FILE *f;
    f = fopen("carreras.dat","ab");
    fwrite(carrera,sizeof(Carrera),1,f);
    fclose(f);
}

void guardarEstudiante(Estudiante *estudiante){
    FILE *f;
    f = fopen("estudiantes.dat","ab");
    fwrite(estudiante,sizeof(Estudiante),1,f);
    fclose(f);
}


int leerTodaslasCarreras(Carrera *carreras){
    FILE *f;
    f = fopen("carreras.dat","rb");
    int cont = fread(carreras,sizeof(Carrera),10,f);
    fclose(f);
    return cont;
}

void leerCarreraID(Carrera *carrera, int ID){
    FILE *f;
    f = fopen("carreras.dat","rb");
    fseek(f,ID*sizeof(Carrera),SEEK_SET);
    fread(carrera,sizeof(Carrera),1,f);
    fclose(f);
}

void actualizarCarrera(Carrera *carrera){
    FILE *f;
    f = fopen("carreras.dat","rb+");
    fseek(f,carrera->ID*sizeof(Carrera),SEEK_SET);
    fwrite(carrera,sizeof(Carrera),1,f);
    fclose(f);
}

int leerTodaslosEstudiantes(Estudiante *estudiantes){
    FILE *f;
    f = fopen("estudiantes.dat","rb");
    int cont = fread(estudiantes,sizeof(Estudiante),10,f);
    fclose(f);
    return cont;
}