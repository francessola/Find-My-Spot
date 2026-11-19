/*
 * operaciones.c - Feature 2: Parking Operations
 * -------------------------------------------------------------
 * Este archivo contiene las funciones encargadas de modificar
 * el estado de los estacionamientos, calcular estadisticas
 * y manejar los archivos donde se guarda la informacion.
 *
 * Permite ocupar y liberar espacios, calcular el porcentaje
 * de ocupacion y conservar los datos entre ejecuciones.
 *
 * Los prototipos de estas funciones estan en parqueo.h.
 */

#include <stdio.h>
#include "parqueo.h"

/*
 * ocuparEspacio()
 * -------------------------------------------------------------
 * Verifica si un estacionamiento esta disponible y, de ser
 * asi, cambia su estado de LIBRE (0) a OCUPADO (1).
 *
 * Parametros:
 *   mapa    - Matriz que contiene los estacionamientos.
 *   fila    - Indice de la fila seleccionada.
 *   columna - Indice de la columna seleccionada.
 *
 * Retorno:
 *   1 si el espacio se ocupo correctamente.
 *   0 si el espacio ya estaba ocupado.
 */
int ocuparEspacio(int mapa[FILAS][COLUMNAS], int fila, int columna) {

    // Verificamos que el espacio seleccionado este disponible.
    if (mapa[fila][columna] == LIBRE) {

        // Cambiamos su estado a OCUPADO.
        mapa[fila][columna] = OCUPADO;
        return 1;
    }

    // Si ya estaba ocupado, no realizamos cambios.
    return 0;
}

/*
 * liberarEspacio()
 * -------------------------------------------------------------
 * Verifica si un estacionamiento esta ocupado y, de ser
 * asi, cambia su estado de OCUPADO (1) a LIBRE (0).
 *
 * Parametros:
 *   mapa    - Matriz que contiene los estacionamientos.
 *   fila    - Indice de la fila seleccionada.
 *   columna - Indice de la columna seleccionada.
 *
 * Retorno:
 *   1 si el espacio se libero correctamente.
 *   0 si el espacio ya estaba disponible.
 */
int liberarEspacio(int mapa[FILAS][COLUMNAS], int fila, int columna)
{
    // Verificamos que el espacio seleccionado este ocupado.
    if (mapa[fila][columna] == OCUPADO) {

        // Cambiamos su estado a LIBRE.
        mapa[fila][columna] = LIBRE;
        return 1;
    }

     // Si ya estaba disponible, no realizamos cambios.
    return 0;
}

/*
 * calcularResumen()
 * -------------------------------------------------------------
 * Recorre la matriz para contar cuantos espacios estan
 * disponibles y cuantos estan ocupados.
 *
 * Tambien calcula el porcentaje de ocupacion.
 *
 * Parametros:
 *   mapa       - Matriz de estacionamientos.
 *   libres     - Puntero donde se guarda el total de espacios libres.
 *   ocupados   - Puntero donde se guarda el total de espacios ocupados.
 *   porcentaje - Puntero donde se guarda el porcentaje de ocupacion.
 *
 * No devuelve un valor directamente porque utiliza punteros
 * para modificar las variables de la funcion que la llama.
 */
void calcularResumen(int mapa[FILAS][COLUMNAS], int *libres, int *ocupados,
                     float *porcentaje)
{
     // Inicializamos ambos contadores en cero.
    *libres = 0;
    *ocupados = 0;

    // Recorremos todas las filas y columnas de la matriz.
    for (int i = 0; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {

            // Aumentamos el contador correspondiente
            // dependiendo del estado de cada espacio.
            if (mapa[i][j] == LIBRE) {
                (*libres)++;
            } else if (mapa[i][j] == OCUPADO) {
                (*ocupados)++;
            }   
        }
    }

    // Calculamos la cantidad total de estacionamientos.
    int total = FILAS * COLUMNAS;

    // Convertimos ocupados a float para obtener una division
    // decimal y multiplicamos por 100 para calcular el porcentaje.
    *porcentaje = ((float)(*ocupados) / total) * 100;
}

/*
 * cargarMapa()
 * -------------------------------------------------------------
 * Lee los estados de los estacionamientos desde un archivo
 * y los almacena en la matriz.
 *
 * Parametros:
 *   nombreArchivo - Nombre del archivo que se desea leer.
 *   mapa          - Matriz donde se guardaran los datos.
 *
 * Retorno:
 *   1 si los datos se cargaron correctamente.
 *   0 si el archivo no existe o contiene datos invalidos.
 */
int cargarMapa(const char *nombreArchivo, int mapa[FILAS][COLUMNAS])
{
     // Abrimos el archivo en modo lectura ("r").
    FILE *archivo = fopen(nombreArchivo, "r");

     // Si no se puede abrir, indicamos que la carga fallo.
    if (archivo == NULL) {
        return 0;
    }

    // Variable temporal para almacenar cada numero leido.
    int valor;

    // Recorremos la matriz para cargar cada estacionamiento.
    for (int i = 0; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {

            // fscanf() intenta leer un numero entero del archivo.
            // Tambien verificamos que el valor sea LIBRE u OCUPADO.
            if (fscanf(archivo, "%d", &valor) != 1 ||
                (valor != LIBRE && valor != OCUPADO)) {

                // Si encontramos datos invalidos, cerramos
                // el archivo y notificamos que la carga fallo.
                fclose(archivo);
                return 0;
            }

            // Guardamos el valor leido en la posicion correspondiente.
            mapa[i][j] = valor;
        }
    }

    // Cerramos el archivo despues de leer todos los datos.
    fclose(archivo);

    // Indicamos que la carga fue exitosa.
    return 1;
}

/*
 * guardarMapa()
 * -------------------------------------------------------------
 * Guarda el estado actual de los estacionamientos en un archivo.
 *
 * Cada fila de la matriz se escribe en una linea diferente,
 * utilizando 0 para LIBRE y 1 para OCUPADO.
 *
 * Parametros:
 *   nombreArchivo - Nombre del archivo donde se guardaran los datos.
 *   mapa          - Matriz que contiene los estacionamientos.
 *
 * Retorno:
 *   1 si los datos se guardaron correctamente.
 *   0 si ocurrio un error al abrir, escribir o cerrar el archivo.
 */
int guardarMapa(const char *nombreArchivo, int mapa[FILAS][COLUMNAS])
{
    // Abrimos el archivo en modo escritura ("w").
    // Si ya existe, su contenido anterior se reemplaza.
    FILE *archivo = fopen(nombreArchivo, "w");

    // Verificamos que el archivo se haya abierto correctamente.
    if (archivo == NULL) {
        return 0;
    }

     // Recorremos todas las posiciones de la matriz.
    for (int i = 0; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {

            // Escribimos el estado de cada espacio seguido
            // de un espacio para separar los valores.
            if (fprintf(archivo, "%d ", mapa[i][j]) < 0) {

                // Si ocurre un error de escritura, cerramos
                // el archivo y notificamos que fallo.
                fclose(archivo);
                return 0;
            }
        }

         // Al terminar cada fila, comenzamos una nueva linea.
        if (fprintf(archivo, "\n") < 0) {
            fclose(archivo);
            return 0;
        }
    }

    // Verificamos que el archivo se cierre correctamente.
    if (fclose(archivo) != 0) {
        return 0;
    }

     // Indicamos que los datos se guardaron exitosamente.
    return 1;
}
