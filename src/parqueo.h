/*
 * parqueo.h - Definiciones compartidas de Find My Spot
 * -------------------------------------------------------------
 * Este archivo contiene las constantes y los prototipos
 * de las funciones utilizadas por los diferentes modulos.
 *
 * Permite que main.c, operaciones.c y visualizacion.c
 * compartan las mismas definiciones.
 *
 * REPRESENTACION DE LA MATRIZ:
 *   0 = LIBRE   -> se muestra como [ ]
 *   1 = OCUPADO -> se muestra como [X]
 *
 * CONVENCION DE POSICIONES:
 *   - El usuario ve filas y columnas desde 1.
 *   - Los indices internos de la matriz comienzan en 0.
 *   - main.c valida y convierte las posiciones antes de
 *     llamar a ocuparEspacio() y liberarEspacio().
 *
 * FORMATO DE mapa.txt:
 *   - Contiene FILAS lineas.
 *   - Cada linea tiene COLUMNAS numeros (0 o 1).
 *   - Los numeros estan separados por espacios.
 */

// Evita que este archivo se incluya varias veces
// durante la compilacion.
#ifndef PARQUEO_H
#define PARQUEO_H

/* ---------- Constantes compartidas ---------- */

// Dimensiones de la matriz de estacionamientos.
#define FILAS 5                  
#define COLUMNAS 8

// Nombre del archivo utilizado para guardar y cargar el mapa.
#define ARCHIVO_MAPA "mapa.txt"  

// Valores que representan el estado de cada espacio.
#define LIBRE 0
#define OCUPADO 1

/* ---------- Feature 1: Core Simulation - main.c ---------- */

// Muestra las cinco opciones del menu principal.
void mostrarMenu(void);

// Solicita un numero entero y valida la entrada.
// mensaje: texto que se muestra al usuario.
// Devuelve el numero ingresado.
int leerEntero(const char *mensaje);

// Solicita una fila y columna y verifica sus limites.
// Los punteros permiten guardar ambas posiciones.
// Devuelve 1 si son validas y 0 si no lo son.
int pedirPosicion(int *fila, int *columna);

// Inicializa todos los espacios de la matriz como LIBRE.
void inicializarMatriz(int mapa[FILAS][COLUMNAS]);

/* ---------- Feature 2: Parking Operations - operaciones.c ---------- */

// Marca un espacio como OCUPADO.
// fila y columna representan indices internos de la matriz.
// Devuelve 1 si lo ocupo y 0 si ya estaba ocupado.
int ocuparEspacio(int mapa[FILAS][COLUMNAS], int fila, int columna);

// Marca un espacio como LIBRE.
// Devuelve 1 si lo libero y 0 si ya estaba disponible.
int liberarEspacio(int mapa[FILAS][COLUMNAS], int fila, int columna);

// Cuenta los espacios libres y ocupados.
// Calcula el porcentaje de ocupacion.
// Los punteros permiten devolver los tres resultados
// a las variables de la funcion que la llama.
void calcularResumen(int mapa[FILAS][COLUMNAS], int *libres, int *ocupados,
                     float *porcentaje);

// Intenta cargar los datos guardados en mapa.txt.
// nombreArchivo indica el archivo que se desea leer.
// Devuelve 1 si la carga fue exitosa y 0 si fallo.
int cargarMapa(const char *nombreArchivo, int mapa[FILAS][COLUMNAS]);

// Guarda el estado actual de la matriz en un archivo.
// Devuelve 1 si se guardo correctamente y 0 si fallo.
int guardarMapa(const char *nombreArchivo, int mapa[FILAS][COLUMNAS]);

/* ---------- Feature 3: Parking Visualization - visualizacion.c ---------- */

// Muestra la matriz en consola.
// [ ] representa un espacio libre y [X] uno ocupado.
void mostrarMapa(int mapa[FILAS][COLUMNAS]);

// Muestra el resumen de disponibilidad.
// Recibe los resultados calculados por calcularResumen().
void mostrarResumen(int libres, int ocupados, float porcentaje);

#endif /* PARQUEO_H */
