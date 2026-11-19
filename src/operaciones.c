/*
 * operaciones.c - Feature 2: Parking Operations
 * -------------------------------------------------------------
 * Ocupar y liberar espacios, calcular el resumen y manejar el archivo
 * del mapa. Reemplazar el cuerpo de cada funcion (STUB) SIN cambiar su
 * nombre ni sus parametros; los prototipos estan en parqueo.h.
 */

#include <stdio.h>
#include "parqueo.h"

int ocuparEspacio(int mapa[FILAS][COLUMNAS], int fila, int columna)
{
    (void)mapa; (void)fila; (void)columna;
    /* TODO (Feature 2): si esta LIBRE, poner OCUPADO y devolver 1;
     * si ya estaba OCUPADO, devolver 0. */
    printf("[pendiente] ocuparEspacio\n");
    return 0;
}

int liberarEspacio(int mapa[FILAS][COLUMNAS], int fila, int columna)
{
    (void)mapa; (void)fila; (void)columna;
    /* TODO (Feature 2): si esta OCUPADO, poner LIBRE y devolver 1;
     * si ya estaba LIBRE, devolver 0. */
    printf("[pendiente] liberarEspacio\n");
    return 0;
}

void calcularResumen(int mapa[FILAS][COLUMNAS], int *libres, int *ocupados,
                     float *porcentaje)
{
    (void)mapa;
    /* TODO (Feature 2): recorrer la matriz, contar y calcular el porcentaje. */
    *libres = 0;
    *ocupados = 0;
    *porcentaje = 0.0f;
}

int cargarMapa(const char *nombreArchivo, int mapa[FILAS][COLUMNAS])
{
    (void)nombreArchivo; (void)mapa;
    /* TODO (Feature 2): fopen en modo "r", validar que no devuelva NULL,
     * leer FILAS x COLUMNAS valores con fscanf, fclose. Devolver 1 o 0. */
    return 0;
}

int guardarMapa(const char *nombreArchivo, int mapa[FILAS][COLUMNAS])
{
    (void)nombreArchivo; (void)mapa;
    /* TODO (Feature 2): fopen en modo "w", validar que no devuelva NULL,
     * escribir la matriz con fprintf, fclose. Devolver 1 o 0. */
    return 0;
}
