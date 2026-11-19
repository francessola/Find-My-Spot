/*
 * operaciones.c - Feature 2: Parking Operations
 * -------------------------------------------------------------
 * Ocupar y liberar espacios, calcular el resumen y manejar el archivo
 * del mapa. Reemplazar el cuerpo de cada funcion (STUB) SIN cambiar su
 * nombre ni sus parametros; los prototipos estan en parqueo.h.
 */

#include <stdio.h>
#include "parqueo.h"

int ocuparEspacio(int mapa[FILAS][COLUMNAS], int fila, int columna) {
    if (mapa[fila][columna] == LIBRE) {
        mapa[fila][columna] = OCUPADO;
        return 1;
    }

    return 0;
}

int liberarEspacio(int mapa[FILAS][COLUMNAS], int fila, int columna)
{
    if (mapa[fila][columna] == OCUPADO) {
        mapa[fila][columna] = LIBRE;
        return 1;
    }

    return 0;
}

void calcularResumen(int mapa[FILAS][COLUMNAS], int *libres, int *ocupados,
                     float *porcentaje)
{
    *libres = 0;
    *ocupados = 0;

    for (int i = 0; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {
            if (mapa[i][j] == LIBRE) {
                (*libres)++;
            } else if (mapa[i][j] == OCUPADO) {
                (*ocupados)++;
            }   
        }
    }

    int total = FILAS * COLUMNAS;
    *porcentaje = ((float)(*ocupados) / total) * 100;
}


int cargarMapa(const char *nombreArchivo, int mapa[FILAS][COLUMNAS])
{
    FILE *archivo = fopen(nombreArchivo, "r");

    if (archivo == NULL) {
        return 0;
    }
    int valor;

    for (int i = 0; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {
            if (fscanf(archivo, "%d", &valor) != 1 ||
                (valor != LIBRE && valor != OCUPADO)) {
                    fclose(archivo);
                    return 0;
                }

                mapa[i][j] = valor;
        }
    }

    fclose(archivo);
    return 1;
}

int guardarMapa(const char *nombreArchivo, int mapa[FILAS][COLUMNAS])
{
    FILE *archivo = fopen(nombreArchivo, "w");

    if (archivo == NULL) {
        return 0;
    }

    for (int i = 0; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {
            if (fprintf(archivo, "%d ", mapa[i][j]) < 0) {
                fclose(archivo);
                return 0;
            }
        }

        if (fprintf(archivo, "\n") < 0) {
            fclose(archivo);
            return 0;
        }
    }

    if (fclose(archivo) != 0) {
        return 0;
    }

    return 1;
}
