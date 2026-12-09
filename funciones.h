typedef struct{
    int ID;
    char nombre[100];
}Carrera;

typedef struct{
    int ID;
    char nombre[100];
    int edad;
    Carrera *carrera;
}Estudiante;

typedef struct{
    int ID;
    char nombre[100];
    int creditos;
}Materia;

typedef struct{
    Materia materia;
    Estudiante estudiante;
    float notas[3];
    float promedio;
    int estado;
}Calificacion;
float validarFloatRango(float a, float b);
void leerCadena(char *cadena, int n);
Carrera crearCarrera(int cont);
void imprimirCarreras(Carrera *carreras, int cont);
Materia crearMateria(int cont);
void imprimirMaterias(Materia *materias, int cont);
Estudiante crearEstudiante(Carrera *carreras, int contC, int contE);
void imprimirEstudiantes(Estudiante *estudiantes, int cont);
void editarCarrera(Carrera *carreras, int contC);