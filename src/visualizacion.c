/*
 * visualizacion.c - Feature 3: Parking Visualization
 * -------------------------------------------------------------
 * Muestra el mapa y el resumen en la consola. Reemplazar el cuerpo de cada
 * funcion (STUB) SIN cambiar su nombre ni sus parametros; los prototipos
 * estan en parqueo.h.
 */

#include <stdio.h>
#include "parqueo.h"

void mostrarMapa(int mapa[FILAS][COLUMNAS])
{
    printf("\n========== PARKING MAP ==========\n\n");

    printf("         ");
    for (int j = 0; j < COLUMNAS; j++) {
        printf(" %d ", j + 1);
    }
    printf("\n");

    for (int i = 0; i < FILAS; i++) {
        printf("Row %-3d ", i + 1);

        for (int j = 0; j < COLUMNAS; j++) {
            if (mapa[i][j] == LIBRE) {
                printf("[ ] ");
            } else {
                printf("[X] ");
            }
        }

        printf("\n");
    }

    printf("\n[ ] = Available\n");
    printf("[X] = Occupied\n\n");
}

void mostrarResumen(int libres, int ocupados, float porcentaje)
{
    printf("\n========== PARKING SUMMARY ==========\n\n");

    printf("Total parking spaces: %d\n", FILAS * COLUMNAS);
    printf("Available spaces:     %d\n", libres);
    printf("Occupied spaces:      %d\n", ocupados);
    printf("Occupancy percentage: %.2f%%\n", porcentaje);

    printf("\n=====================================\n\n");

}
