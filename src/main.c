/*
 * main.c - Programa principal de Find My Spot
 * -------------------------------------------------------------
 * Este archivo controla el menu principal y la interaccion
 * del usuario con el sistema de estacionamientos.
 *
 * Permite visualizar, ocupar y liberar espacios, consultar
 * estadisticas y guardar los cambios realizados.
 */

#include <stdio.h>
#include <stdlib.h>
#include "parqueo.h"

int main(void) {
     // Matriz que almacena el estado de cada estacionamiento.
    // Cada posicion contiene LIBRE (0) u OCUPADO (1).
    int mapa[FILAS][COLUMNAS];

    // Variables para guardar la opcion del menu y la posicion elegida.
    int opcion;
    int fila, columna;

    // Inicializamos todos los espacios como disponibles.
    inicializarMatriz(mapa);

    // Intentamos recuperar los datos guardados anteriormente.
    // Si el archivo no existe o contiene datos invalidos,
    // comenzamos con todos los estacionamientos disponibles.
    if (cargarMapa(ARCHIVO_MAPA, mapa)) {
        printf("Parking data loaded successfully.\n");
    } else {
        inicializarMatriz(mapa);
        printf("No saved parking data found. Starting with an empty parking lot.\n");
    }
    
    // El menu se repite hasta que el usuario seleccione la opcion 5.
    do {
        mostrarMenu();

        // Solicitamos una opcion y verificamos que sea un numero entero.
        opcion = leerEntero("Select an option: ");

        // Ejecutamos una accion dependiendo de la opcion seleccionada.
        switch (opcion) {
            case 1:
                // Muestra la matriz con los espacios libres y ocupados.
               mostrarMapa(mapa);
               break;

            case 2:
                // Solicita una fila y columna validas.
                // Si la posicion es valida, intenta ocupar el espacio.
                if (pedirPosicion(&fila, &columna)) {
                    if (ocuparEspacio(mapa, fila, columna)) {
                        printf("Parking space occupied successfully.\n");
                    } else {
                        printf("This parking space is already occupied.\n");
                    }
                }
                break;

            case 3:
                // Solicita una posicion valida e intenta liberar el espacio.
                // No permite liberar un espacio que ya esta disponible.
                if (pedirPosicion(&fila, &columna)) {
                    if (liberarEspacio(mapa, fila, columna)) {
                        printf("Parking space released successfully.\n");
                    } else {
                        printf("This parking space is already available.\n");
                    }
                }
                break;

            case 4: {
                // Variables para almacenar las estadisticas del estacionamiento.
                int libres, ocupados;
                float porcentaje;

                 // Calcula los espacios libres, ocupados y el porcentaje.
                // Los resultados se guardan mediante punteros.
                calcularResumen(mapa, &libres, &ocupados, &porcentaje);

                // Muestra las estadisticas calculadas en la consola.
                mostrarResumen(libres, ocupados, porcentaje);
                break;
            }

            case 5:
                 // Guarda el estado actual de la matriz antes de salir.
                if (guardarMapa(ARCHIVO_MAPA, mapa)) {
                    printf("Parking data saved successfully.\n");
                } else {
                    printf("Error saving parking data.\n");
                }
                printf("Exiting Find My Spot...\n");
                break;

            default:
                 // Maneja las opciones que no pertenecen al menu.
                printf("Invalid option. Please try again.\n");
        }
    } while (opcion != 5);

    // Indica que el programa termino normalmente.
    return 0;
}

/*
 * mostrarMenu()
 * -------------------------------------------------------------
 * Presenta las cinco opciones disponibles en la consola.
 * No recibe parametros ni devuelve valores.
 */
void mostrarMenu(void) {
    printf("\n======== FIND MY SPOT ========\n");
    printf("1. View Parking Map\n");
    printf("2. Occupy Parking Space\n");
    printf("3. Release Parking Space\n");
    printf("4. View Parking Summary\n");
    printf("5. Save and Exit\n");
    printf("================================\n");
}

/*
 * leerEntero()
 * -------------------------------------------------------------
 * Solicita un numero entero al usuario y valida la entrada.
 *
 * Parametro:
 *   mensaje - Texto que se muestra antes de solicitar el numero.
 *
 * Retorno:
 *   Numero entero ingresado correctamente.
 */
int leerEntero(const char *mensaje) {
    char entrada[100];
    int numero;
    char extra;

     // Repetimos la solicitud hasta recibir una entrada valida.
    while (1) {
        printf("%s", mensaje);

         // fgets() lee la entrada como texto para poder validarla.
        // Si se cierra la entrada, el programa termina sin guardar.
        if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
            printf("\nInput closed. Exiting without saving.\n");
            exit(EXIT_FAILURE);
        }

         // sscanf() intenta leer un entero y detectar caracteres extra.
        // Si encuentra solamente un entero valido, lo devuelve.
        if (sscanf(entrada, " %d %c", &numero, &extra) == 1) {
            return numero;
        }

        // Si la entrada no es valida, se solicita nuevamente.
        printf("Invalid input. Please enter a whole number.\n");
    }
}

/*
 * inicializarMatriz()
 * -------------------------------------------------------------
 * Recorre la matriz y establece todos los espacios como LIBRE.
 *
 * Parametro:
 *   mapa - Matriz que almacena el estado de los estacionamientos.
 */
void inicializarMatriz(int mapa[FILAS][COLUMNAS]) {

    // El primer ciclo recorre las filas.
    for (int i = 0; i < FILAS; i++) {

        // El segundo ciclo recorre las columnas de cada fila.
        for (int j = 0; j < COLUMNAS; j++) {

            // Asignamos LIBRE (0) a cada posicion.
            mapa[i][j] = LIBRE;
        }
    }
}

/*
 * pedirPosicion()
 * -------------------------------------------------------------
 * Solicita una fila y columna y verifica que esten dentro
 * de los limites de la matriz.
 *
 * Parametros:
 *   fila    - Puntero donde se guardara la fila seleccionada.
 *   columna - Puntero donde se guardara la columna seleccionada.
 *
 * Retorno:
 *   1 si la posicion es valida.
 *   0 si la posicion esta fuera de los limites.
 */
int pedirPosicion(int *fila, int *columna) {
    int f, c;

    // El usuario utiliza posiciones que comienzan en 1.
    f = leerEntero("Enter row (1-5): ");
    c = leerEntero("Enter column (1-8): ");

    // Verificamos que la fila y columna existan en la matriz.
    if (f < 1 || f > FILAS || c < 1 || c > COLUMNAS) {
        printf("Invalid position. Please try again.\n");
        return 0;
    }

    // Los arreglos de C comienzan en el indice 0.
    // Restamos 1 para convertir la posicion del usuario
    // a los indices utilizados internamente por la matriz.
    *fila = f - 1;
    *columna = c - 1;

    return 1;
}