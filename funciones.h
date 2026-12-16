typedef struct{
    int ID;
    char nombre[100];
}Carrera;

typedef struct{
    int ID;
    char nombre[100];
    int edad;
    //Carrera *carrera;
    int idCarrera;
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
int imprimirCarreras(Carrera *carreras);
Materia crearMateria(int cont);
void imprimirMaterias(Materia *materias, int cont);
Estudiante crearEstudiante(Carrera *carreras, int contE);
int imprimirEstudiantes(Estudiante *estudiantes);
void editarCarrera(Carrera *carreras);
void guardarCarrera(Carrera *carrera);
int leerTodaslasCarreras(Carrera *carreras);
void guardarEstudiante(Estudiante *estudiante);
int leerTodaslosEstudiantes(Estudiante *estudiantes);
void leerCarreraID(Carrera *carrera, int ID);
void actualizarCarrera(Carrera *carrera);