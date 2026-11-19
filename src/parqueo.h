/*
 * Aqui estan las constantes, el formato del mapa y los PROTOTIPOS de todas
 *
 * Representacion de la matriz:
 *   0 = LIBRE   -> se muestra como [ ]
 *   1 = OCUPADO -> se muestra como [X]
 *
 * CONVENCION DE POSICIONES:
 *   - El usuario ve filas y columnas desde 1 (1..FILAS, 1..COLUMNAS).
 *   - Las funciones reciben indices desde 0 (0..FILAS-1, 0..COLUMNAS-1).
 *   - El menu (main.c) hace la conversion y valida el rango ANTES de
 *     llamar a las funciones, asi que ellas siempre reciben posiciones validas.
 *
 * FORMATO DE mapa.txt:
 *   FILAS lineas, cada una con COLUMNAS numeros (0 o 1) separados por espacio.
 */

#ifndef PARQUEO_H
#define PARQUEO_H

/* ---------- Constantes compartidas ---------- */
#define FILAS 5                  /* filas del estacionamiento */
#define COLUMNAS 8               /* columnas del estacionamiento */
#define ARCHIVO_MAPA "mapa.txt"  /* archivo donde se carga y guarda el mapa */

#define LIBRE 0
#define OCUPADO 1

/* ---------- Feature 1 (Simulation) - main.c ---------- */
void mostrarMenu(void);
int leerEntero(const char *mensaje);
int pedirPosicion(int *fila, int *columna);
void inicializarMatriz(int mapa[FILAS][COLUMNAS]);

/* ---------- Feature 2 (Parking Operations) - operaciones.c ---------- */

/* Marca el espacio (fila, columna) como OCUPADO.
 * Devuelve 1 si lo ocupo, 0 si ya estaba ocupado. */
int ocuparEspacio(int mapa[FILAS][COLUMNAS], int fila, int columna);

/* Marca el espacio (fila, columna) como LIBRE.
 * Devuelve 1 si lo libero, 0 si ya estaba libre. */
int liberarEspacio(int mapa[FILAS][COLUMNAS], int fila, int columna);

/* Cuenta los espacios y calcula el porcentaje de ocupacion.
 * Devuelve los resultados por los punteros (libres, ocupados, porcentaje). */
void calcularResumen(int mapa[FILAS][COLUMNAS], int *libres, int *ocupados,
                     float *porcentaje);

/* Lee el mapa desde un archivo hacia la matriz.
 * Devuelve 1 si cargo bien, 0 si fallo (por ejemplo, fopen devuelve NULL). */
int cargarMapa(const char *nombreArchivo, int mapa[FILAS][COLUMNAS]);

/* Guarda la matriz en un archivo.
 * Devuelve 1 si guardo bien, 0 si fallo. */
int guardarMapa(const char *nombreArchivo, int mapa[FILAS][COLUMNAS]);

/* ---------- Feature 3 (Parking Visualization) - visualizacion.c ---------- */

/* Imprime el mapa en consola: [ ] libre, [X] ocupado. */
void mostrarMapa(int mapa[FILAS][COLUMNAS]);

/* Imprime el resumen: libres, ocupados y porcentaje de ocupacion.
 * Recibe los valores ya calculados por calcularResumen. */
void mostrarResumen(int libres, int ocupados, float porcentaje);

#endif /* PARQUEO_H */
