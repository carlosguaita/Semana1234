#ifndef FUNCIONES_H
#define FUNCIONES_H

#define MAX_REGISTROS 10
#define TAM_NOMBRE 100

typedef struct {
    int ID;
    char nombre[TAM_NOMBRE];
} Carrera;

typedef struct {
    int ID;
    char nombre[TAM_NOMBRE];
    int edad;
    int idCarrera;
} Estudiante;

typedef struct {
    int ID;
    char nombre[TAM_NOMBRE];
    int creditos;
} Materia;

typedef struct {
    Materia materia;
    Estudiante estudiante;
    float notas[3];
    float promedio;
    int estado;
} Calificacion;

int cargarCarreras(Carrera *carreras, int capacidad);
int guardarCarrera(Carrera *carrera);
int actualizarCarrera(const Carrera *carrera);

int cargarEstudiantes(Estudiante *estudiantes, int capacidad);
int guardarEstudiante(Estudiante *estudiante);

int cargarMaterias(Materia *materias, int capacidad);
int guardarMateria(Materia *materia);

#endif