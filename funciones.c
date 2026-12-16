#include <stdio.h>
#include <string.h>
#include "funciones.h"

static int cargarRegistros(const char *archivo, void *registros,
                           size_t tamRegistro, int capacidad) {
    FILE *f;
    size_t leidos;

    if (registros == NULL || capacidad <= 0) {
        return 0;
    }

    f = fopen(archivo, "rb");
    if (f == NULL) {
        return 0;
    }

    leidos = fread(registros, tamRegistro, (size_t)capacidad, f);
    fclose(f);
    return (int)leidos;
}

static int siguienteID(const char *archivo, size_t tamRegistro) {
    FILE *f = fopen(archivo, "rb");
    long bytes;
    int total;

    if (f == NULL) {
        return 0;
    }

    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        return -1;
    }
    bytes = ftell(f);
    fclose(f);
    if (bytes < 0 || bytes % (long)tamRegistro != 0) {
        return -1;
    }

    total = (int)(bytes / (long)tamRegistro);
    return total < MAX_REGISTROS ? total : -1;
}

static int guardarNuevo(const char *archivo, void *registro,
                        size_t tamRegistro, int *id) {
    FILE *f;
    int nuevoID = siguienteID(archivo, tamRegistro);

    if (nuevoID < 0) {
        return 0;
    }

    f = fopen(archivo, "ab");
    if (f == NULL) {
        return 0;
    }

    *id = nuevoID;
    if (fwrite(registro, tamRegistro, 1, f) != 1) {
        fclose(f);
        return 0;
    }
    return fclose(f) == 0;
}

static int actualizarRegistro(const char *archivo, const void *registro,
                              size_t tamRegistro, int id) {
    FILE *f = fopen(archivo, "rb+");
    unsigned char buffer[sizeof(Estudiante)];
    long posicion = 0;
    int encontrado = 0;

    if (f == NULL || tamRegistro > sizeof(buffer)) {
        if (f != NULL) {
            fclose(f);
        }
        return 0;
    }

    while (fread(buffer, tamRegistro, 1, f) == 1) {
        int registroID;
        memcpy(&registroID, buffer, sizeof(registroID));
        if (registroID == id) {
            if (fseek(f, posicion, SEEK_SET) == 0 &&
                fwrite(registro, tamRegistro, 1, f) == 1) {
                encontrado = 1;
            }
            break;
        }
        posicion += (long)tamRegistro;
    }

    fclose(f);
    return encontrado;
}

int cargarCarreras(Carrera *carreras, int capacidad) {
    return cargarRegistros("carreras.dat", carreras, sizeof(*carreras), capacidad);
}

int guardarCarrera(Carrera *carrera) {
    if (carrera == NULL) {
        return 0;
    }
    return guardarNuevo("carreras.dat", carrera, sizeof(*carrera), &carrera->ID);
}

int actualizarCarrera(const Carrera *carrera) {
    return carrera != NULL && actualizarRegistro(
        "carreras.dat", carrera, sizeof(*carrera), carrera->ID);
}

int cargarEstudiantes(Estudiante *estudiantes, int capacidad) {
    return cargarRegistros("estudiantes.dat", estudiantes,
                           sizeof(*estudiantes), capacidad);
}

int guardarEstudiante(Estudiante *estudiante) {
    if (estudiante == NULL) {
        return 0;
    }
    return guardarNuevo("estudiantes.dat", estudiante,
                        sizeof(*estudiante), &estudiante->ID);
}

int cargarMaterias(Materia *materias, int capacidad) {
    return cargarRegistros("materias.dat", materias, sizeof(*materias), capacidad);
}

int guardarMateria(Materia *materia) {
    if (materia == NULL) {
        return 0;
    }
    return guardarNuevo("materias.dat", materia, sizeof(*materia), &materia->ID);
}