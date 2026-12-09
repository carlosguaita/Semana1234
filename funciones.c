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
    return carrera;
}

void editarCarrera(Carrera *carreras, int contC){
    int idCar=0;
    Carrera *carrera;
    printf("Seleccione la carrera a editar:\n");
    imprimirCarreras(carreras,contC);
    printf(">> ");
    idCar = validarFloatRango(0,contC-1);
    carrera = (carreras + idCar);
    printf("Ingrese el nuevo nombre: ");
    leerCadena(carrera->nombre,100);
    printf("Carrera Editada\n");
}

Estudiante crearEstudiante(Carrera *carreras, int contC, int contE){
    Estudiante estudiante;
    int idCar=0;
    printf("Ingrese los datos del estudiante:\n");
    estudiante.ID = contE;
    printf("Nombre: ");
    leerCadena(estudiante.nombre,100);
    printf("Edad: ");
    estudiante.edad = validarFloatRango(1,40);
    printf("Seleccione una carrera:\n");
    imprimirCarreras(carreras,contC);
    printf(">> ");
    idCar = validarFloatRango(0,contC-1);
    estudiante.carrera = (carreras + idCar);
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

void imprimirCarreras(Carrera *carreras, int cont){
    printf("ID\t\tNombre\n");
    for (int i = 0; i < cont; i++)
    {
        printf("%d\t\t%s\n",(carreras + i)->ID,
                            (carreras + i)->nombre);
    }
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

void imprimirEstudiantes(Estudiante *estudiantes, int cont){
    printf("ID\t\tNombre\t\tEdad\t\tCarrera\n");
    for (int i = 0; i < cont; i++)
    {
        printf("%d\t\t%s\t\t%d\t\t%s\n",(estudiantes + i)->ID,
                                        (estudiantes + i)->nombre,
                                        (estudiantes + i)->edad,
                                        (estudiantes + i)->carrera->nombre);
    }
}