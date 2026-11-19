#include <stdio.h>
#include <stdlib.h>
#include "parqueo.h"

int main(void) {
    int mapa[FILAS][COLUMNAS];
    int opcion;
    int fila, columna;

    inicializarMatriz(mapa);
    if (cargarMapa(ARCHIVO_MAPA, mapa)) {
        printf("Parking data loaded successfully.\n");
    } else {
        inicializarMatriz(mapa);
        printf("No saved parking data found. Starting with an empty parking lot.\n");
    }
    
    do {
        mostrarMenu();
        opcion = leerEntero("Select an option: ");

        switch (opcion) {
            case 1:
               mostrarMapa(mapa);
               break;

            case 2:
                if (pedirPosicion(&fila, &columna)) {
                    if (ocuparEspacio(mapa, fila, columna)) {
                        printf("Parking space occupied successfully.\n");
                    } else {
                        printf("This parking space is already occupied.\n");
                    }
                }
                break;

            case 3:
                if (pedirPosicion(&fila, &columna)) {
                    if (liberarEspacio(mapa, fila, columna)) {
                        printf("Parking space released successfully.\n");
                    } else {
                        printf("This parking space is already available.\n");
                    }
                }
                break;

            case 4: {
                int libres, ocupados;
                float porcentaje;

                calcularResumen(mapa, &libres, &ocupados, &porcentaje);
                mostrarResumen(libres, ocupados, porcentaje);
                break;
            }

            case 5:
                if (guardarMapa(ARCHIVO_MAPA, mapa)) {
                    printf("Parking data saved successfully.\n");
                } else {
                    printf("Error saving parking data.\n");
                }
                printf("Exiting Find My Spot...\n");
                break;

            default:
            printf("Invalid option. Please try again.\n");


        }
    } while (opcion != 5);

    return 0;
}

void mostrarMenu(void) {
    printf("\n======== FIND MY SPOT ========\n");
    printf("1. View Parking Map\n");
    printf("2. Occupy Parking Space\n");
    printf("3. Release Parking Space\n");
    printf("4. View Parking Summary\n");
    printf("5. Save and Exit\n");
    printf("================================\n");
}

int leerEntero(const char *mensaje) {
    char entrada[100];
    int numero;
    char extra;

    while (1) {
        printf("%s", mensaje);

        if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
            printf("\nInput closed. Exiting without saving.\n");
            exit(EXIT_FAILURE);
        }

        if (sscanf(entrada, " %d %c", &numero, &extra) == 1) {
            return numero;
        }

        printf("Invalid input. Please enter a whole number.\n");
    }
}

void inicializarMatriz(int mapa[FILAS][COLUMNAS]) {
    for (int i = 0; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {
            mapa[i][j] = LIBRE;
        }
    }
}

int pedirPosicion(int *fila, int *columna) {
    int f, c;

    f = leerEntero("Enter row (1-5): ");
    c = leerEntero("Enter column (1-8): ");

    if (f < 1 || f > FILAS || c < 1 || c > COLUMNAS) {
        printf("Invalid position. Please try again.\n");
        return 0;
    }

    *fila = f - 1;
    *columna = c - 1;

    return 1;
}