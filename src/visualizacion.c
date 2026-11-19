/*
 * visualizacion.c - Feature 3: Parking Visualization
 * -------------------------------------------------------------
 * Este archivo contiene las funciones encargadas de mostrar
 * la informacion de los estacionamientos en la consola.
 *
 * Permite visualizar el estado de cada espacio mediante
 * una matriz y presentar un resumen de disponibilidad.
 *
 * Los prototipos de estas funciones estan en parqueo.h.
 */

#include <stdio.h>
#include "parqueo.h"

/*
 * mostrarMapa()
 * -------------------------------------------------------------
 * Muestra una representacion visual del estacionamiento
 * utilizando filas y columnas.
 *
 * Cada espacio se representa mediante un simbolo:
 *   [ ] = Espacio disponible (LIBRE)
 *   [X] = Espacio ocupado (OCUPADO)
 *
 * Parametro:
 *   mapa - Matriz que contiene el estado de los estacionamientos.
 *
 * No devuelve valores porque su funcion es mostrar
 * informacion directamente en la consola.
 */
void mostrarMapa(int mapa[FILAS][COLUMNAS])
{
    // Mostramos el titulo del mapa de estacionamientos.
    printf("\n========== PARKING MAP ==========\n\n");

    // Imprimimos los numeros de las columnas.
    // Sumamos 1 porque el usuario ve posiciones desde 1,
    // aunque los indices internos comienzan en 0.
    printf("         ");
    for (int j = 0; j < COLUMNAS; j++) {
        printf(" %d ", j + 1);
    }
    printf("\n");

    // El primer ciclo recorre las filas del estacionamiento.
    for (int i = 0; i < FILAS; i++) {

        // Mostramos el numero de la fila correspondiente.
        // %-3d reserva espacio para alinear las filas.
        printf("Row %-3d ", i + 1);

        // El segundo ciclo recorre las columnas de cada fila.
        for (int j = 0; j < COLUMNAS; j++) {

            // Verificamos el estado de cada estacionamiento.
            if (mapa[i][j] == LIBRE) {

                // Representamos un espacio disponible.
                printf("[ ] ");
            } else {

                // Representamos un espacio ocupado.
                printf("[X] ");
            }
        }

        // Al terminar una fila, comenzamos una nueva linea.
        printf("\n");
    }

     // Mostramos la leyenda para interpretar los simbolos.
    printf("\n[ ] = Available\n");
    printf("[X] = Occupied\n\n");
}

/*
 * mostrarResumen()
 * -------------------------------------------------------------
 * Presenta las estadisticas generales del estacionamiento.
 *
 * Muestra la cantidad total de espacios, cuantos estan
 * disponibles, cuantos estan ocupados y el porcentaje
 * de ocupacion.
 *
 * Parametros:
 *   libres     - Cantidad de espacios disponibles.
 *   ocupados   - Cantidad de espacios ocupados.
 *   porcentaje - Porcentaje de ocupacion calculado.
 *
 * Los valores se reciben desde calcularResumen(),
 * que realiza los calculos en operaciones.c.
 */
void mostrarResumen(int libres, int ocupados, float porcentaje)
{
    // Mostramos el titulo del resumen.
    printf("\n========== PARKING SUMMARY ==========\n\n");

    // Calculamos el total multiplicando filas por columnas.
    printf("Total parking spaces: %d\n", FILAS * COLUMNAS);

    // Mostramos las cantidades calculadas anteriormente.
    printf("Available spaces:     %d\n", libres);
    printf("Occupied spaces:      %d\n", ocupados);

    // %.2f muestra el porcentaje con dos cifras decimales.
    // %% permite imprimir el simbolo de porcentaje.
    printf("Occupancy percentage: %.2f%%\n", porcentaje);

    // Imprimimos una linea para cerrar el resumen visualmente.
    printf("\n=====================================\n\n");

}
