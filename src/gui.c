#include <stddef.h>
#include <stdio.h>
#include "raylib.h"
#include "parqueo.h"

// Dibujar una tarjeta de estadisticas
void dibujarTarjeta(Font regular, Font bold, int x, int y, const char *titulo, const char *valor, Color panel, Color colorValor) {
    DrawRectangleRounded(
        (Rectangle){x, y, 215, 90},
        0.12f, 10, panel
    );

    DrawTextEx(regular, titulo,
    (Vector2){x + 16, y + 10},
    17, 1, LIGHTGRAY);

    DrawTextEx(bold, valor,
    (Vector2){x + 16, y + 38},
    33, 1, colorValor);
}

// Dibujar texto centrado dentro de un rectangulo
void dibujarTextoCentrado(Font fuente, const char *texto,
                         Rectangle area, float tamano, Color color) {

    Vector2 medida = MeasureTextEx(fuente, texto, tamano, 1);

    Vector2 posicion = {
        area.x + (area.width - medida.x) / 2,
        area.y + (area.height - medida.y) / 2
    };

    DrawTextEx(fuente, texto, posicion, tamano, 1, color);
}

// Dibujar un boton de la interfaz
void dibujarBoton(Font fuente, Rectangle boton,
                  const char *texto, Color color,
                  Vector2 mouse) {

    int hover = CheckCollisionPointRec(mouse, boton);

    if (hover) {
        color = ColorBrightness(color, 0.30f);
    }

    DrawRectangleRounded(boton, 0.15f, 8, color);

    if (hover) {
        DrawRectangleRoundedLinesEx(
            boton, 0.15f, 8, 2.0f, RAYWHITE
        );
    }

    dibujarTextoCentrado(fuente, texto, boton, 18, WHITE);
}

int main(void) {

    // Variables para las estadisticas
    int libres;
    int ocupados;
    float porcentaje;

    // Variables para seleccionar un estacionamiento
    int filaSeleccionada = -1;
    int columnaSeleccionada = -1;

    // Botones de operaciones
    Rectangle botonOcupar = {560, 670, 175, 45};
    Rectangle botonLiberar = {755, 670, 175, 45};
    Rectangle botonGuardar = {675, 35, 155, 45};
    Rectangle botonSalir = {845, 35, 115, 45};

    // Variable para cerrar el programa
    int salir = 0;

    // Mensaje de las operaciones
    const char *mensaje = "Select a parking space.";

    // Dimensiones de la ventana
    const int ancho = 1000;
    const int alto = 800;

    // Colores de la interfaz
    Color fondo = {20, 27, 40, 255};
    Color panel = {32, 43, 60, 255};
    Color disponible = {46, 160, 100, 255};
    Color ocupado = {210, 70, 75, 255};
    Color azul = {54, 93, 148, 255};
    Color gris = {57, 70, 90, 255};

    // Colores para los mensajes de las operaciones
    Color exito = {82, 211, 148, 255};
    Color advertencia = {245, 199, 107, 255};
    Color error = {241, 123, 128, 255};

    Color colorMensaje = LIGHTGRAY;

    // Matriz del estacionamiento
    int mapa[FILAS][COLUMNAS] = {0};

    // Cargar el mapa guardado
    if (cargarMapa(ARCHIVO_MAPA, mapa)) {
        mensaje = "Parking map loaded successfully.";
        colorMensaje = exito;
    }
    else {
        // Inicializar el mapa si no se pudo cargar
        for (int i = 0; i < FILAS; i++) {
            for (int j = 0; j < COLUMNAS; j++) {
                mapa[i][j] = LIBRE;
            }
        }

        mensaje = "Starting with an empty parking map.";
        colorMensaje = advertencia;
    }

    // Dimensiones y posicion del estacionamiento
    const int inicioX = 90;
    const int inicioY = 315;
    const int anchoEspacio = 85;
    const int altoEspacio = 42;
    const int separacionX = 15;
    const int separacionY = 12;

    // Permitir que la ventana cambie de tamano
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);

    // Inicializar la ventana grafica
    InitWindow(ancho, alto, "Find My Spot - Campus Parking Simulator");

    // Maximizar la ventana
    MaximizeWindow();

    // Establecer los frames por segundo
    SetTargetFPS(60);

    // Camara para ajustar la interfaz a la ventana
    Camera2D camara = {0};
    camara.zoom = 1.0f;

    // Cargar las fuentes de la interfaz
    Font fuenteRegular = LoadFontEx("assets/fonts/Inter-Regular.otf", 64, NULL, 0);
    Font fuenteBold = LoadFontEx("assets/fonts/Inter-Bold.otf", 64, NULL, 0);

    // Suavizar la visualizacion del texto
    SetTextureFilter(fuenteRegular.texture, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(fuenteBold.texture, TEXTURE_FILTER_BILINEAR);

    // Ciclo principal de la interfaz
    while (!WindowShouldClose() && !salir) {

        // Calcular la escala de la interfaz
        float escalaX = (float)GetScreenWidth() / ancho;
        float escalaY = (float)GetScreenHeight() / alto;

        // Mantener las proporciones originales
        if (escalaX < escalaY) {
            camara.zoom = escalaX;
        }
        else {
            camara.zoom = escalaY;
        }

        // Centralizar la interfaz en la ventana
        camara.offset.x = (GetScreenWidth() - ancho * camara.zoom) / 2;
        camara.offset.y = (GetScreenHeight() - alto * camara.zoom) / 2;

        // Obtener la posicion del mouse en la interfaz
        Vector2 mouse = GetScreenToWorld2D(
            GetMousePosition(), camara
        );

        // Cambiar el cursor cuando esta sobre un boton
        if (CheckCollisionPointRec(mouse, botonOcupar) ||
            CheckCollisionPointRec(mouse, botonLiberar) ||
            CheckCollisionPointRec(mouse, botonGuardar) ||
            CheckCollisionPointRec(mouse, botonSalir)) {

            SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        }
        else {
            SetMouseCursor(MOUSE_CURSOR_DEFAULT);
        }

        // Detectar la seleccion de un estacionamiento
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {

            for (int i = 0; i < FILAS; i++) {
                for (int j = 0; j < COLUMNAS; j++) {

                    int x = inicioX + j * (anchoEspacio + separacionX);
                    int y = inicioY + i * (altoEspacio + separacionY);

                    Rectangle espacio = {
                        x, y, anchoEspacio, altoEspacio
                    };

                   if (CheckCollisionPointRec(mouse, espacio)) {
                        filaSeleccionada = i;
                        columnaSeleccionada = j;

                        mensaje = "Parking space selected.";
                        colorMensaje = LIGHTGRAY;
                    }
                }
            }
        }

        // Detectar las operaciones de los botones
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {

            if (CheckCollisionPointRec(mouse, botonOcupar)) {

                if (filaSeleccionada == -1 ||
                    columnaSeleccionada == -1) {

                    mensaje = "Select a parking space first.";
                    colorMensaje = advertencia;
                }
                else if (ocuparEspacio(mapa, filaSeleccionada,
                                    columnaSeleccionada)) {

                    mensaje = "Space occupied successfully.";
                    colorMensaje = exito;
                }
                else {
                    mensaje = "Space is already occupied.";
                    colorMensaje = advertencia;
                }
            }
            else if (CheckCollisionPointRec(mouse, botonLiberar)) {

                if (filaSeleccionada == -1 ||
                    columnaSeleccionada == -1) {

                    mensaje = "Select a parking space first.";
                    colorMensaje = advertencia;
                }
                else if (liberarEspacio(mapa, filaSeleccionada,
                                    columnaSeleccionada)) {

                    mensaje = "Space released successfully.";
                    colorMensaje = exito;
                }
                else {
                    mensaje = "Space is already available.";
                    colorMensaje = advertencia;
                }
            }
        }

        // Guardar el mapa al presionar el boton
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(mouse, botonGuardar)) {

            if (guardarMapa(ARCHIVO_MAPA, mapa)) {
                mensaje = "Parking map saved successfully.";
                colorMensaje = exito;
            }
            else {
                mensaje = "Error: Could not save parking map.";
                colorMensaje = error;
            }
        }

        // Cerrar el programa al presionar Exit
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(mouse, botonSalir)) {

            salir = 1;
        }

        calcularResumen(mapa, &libres, &ocupados, &porcentaje);

        BeginDrawing();

        ClearBackground(fondo);

        BeginMode2D(camara);

        // Encabezado
        DrawTextEx(fuenteBold, "Find My Spot",
                (Vector2){40, 20}, 34, 1, RAYWHITE);

        DrawTextEx(fuenteRegular, "UPRM Campus Parking Simulator",
        (Vector2){42, 65}, 19, 1, LIGHTGRAY);

        // Dibujar los botones del encabezado
        dibujarBoton(fuenteBold, botonGuardar,
                    "Save Map", azul, mouse);

        dibujarBoton(fuenteBold, botonSalir,
                    "Exit", gris, mouse);

        DrawLine(40, 105, 960, 105, GRAY);

        // Panel del estacionamiento
        DrawRectangleRounded(
            (Rectangle){40, 235, 920, 365},
            0.04f, 10, panel
        );

        DrawTextEx(fuenteBold, "Parking Map",
        (Vector2){65, 250}, 24, 1, RAYWHITE);

        // Barra de ocupacion del estacionamiento
        DrawTextEx(fuenteRegular, "Occupancy",
                (Vector2){680, 245}, 15, 1, LIGHTGRAY);

        DrawTextEx(fuenteBold, TextFormat("%.1f%%", porcentaje),
                (Vector2){870, 245}, 15, 1, RAYWHITE);

        // Fondo de la barra
        DrawRectangleRounded(
            (Rectangle){680, 268, 250, 10},
            0.5f, 8, gris
        );

        // Calcular el ancho de la barra
        float anchoBarra = 250.0f * porcentaje / 100.0f;

        // Dibujar el porcentaje ocupado
        if (anchoBarra > 0) {
            DrawRectangleRounded(
                (Rectangle){680, 268, anchoBarra, 10},
                0.5f, 8, (Color){131, 185, 245, 255}
            );
        }

        // Tarjetas de estadisticas
        dibujarTarjeta(fuenteRegular, fuenteBold,
                    40, 125, "Total Spaces",
                    TextFormat("%d", FILAS * COLUMNAS),
                    panel, RAYWHITE);

        dibujarTarjeta(fuenteRegular, fuenteBold,
                    275, 125, "Available",
                    TextFormat("%d", libres),
                    panel, (Color){82, 211, 148, 255});

        dibujarTarjeta(fuenteRegular, fuenteBold,
                    510, 125, "Occupied",
                    TextFormat("%d", ocupados),
                    panel, (Color){241, 123, 128, 255});

        dibujarTarjeta(fuenteRegular, fuenteBold,
                    745, 125, "Occupancy Rate",
                    TextFormat("%.1f%%", porcentaje),
                    panel, (Color){131, 185, 245, 255});

        // Numeros de las columnas
        for (int j = 0; j < COLUMNAS; j++) {
            int x = inicioX + j * (anchoEspacio + separacionX);

            dibujarTextoCentrado(
                fuenteRegular,
                TextFormat("%d", j + 1),
                (Rectangle){x, 280, anchoEspacio, 30},
                18,
                LIGHTGRAY
            );
        }

        // Recorrer las filas
        for (int i = 0; i < FILAS; i++) {
            int y = inicioY + i * (altoEspacio + separacionY);

            dibujarTextoCentrado(
                fuenteRegular,
                TextFormat("%d", i + 1),
                (Rectangle){45, y, 40, altoEspacio},
                18,
                LIGHTGRAY
            );

            // Recorrer las columnas
            for (int j = 0; j < COLUMNAS; j++) {
                int x = inicioX + j * (anchoEspacio + separacionX);

                Color colorEspacio;

                if (mapa[i][j] == LIBRE) {
                    colorEspacio = disponible;
                }
                else {
                    colorEspacio = ocupado;
                }

                Rectangle espacio = {x, y, anchoEspacio, altoEspacio};

                DrawRectangleRounded(espacio, 0.15f, 8, colorEspacio);

                // Resaltar el estacionamiento seleccionado
                if (i == filaSeleccionada && j == columnaSeleccionada) {
                    DrawRectangleRoundedLinesEx(
                        espacio, 0.15f, 8, 3.0f, RAYWHITE
                    );
                }

                dibujarTextoCentrado(
                    fuenteBold,
                    TextFormat("%d-%d", i + 1, j + 1),
                    espacio,
                    18,
                    WHITE
                );
            }
        }

        // Leyenda
        DrawRectangle(65, 620, 20, 20, disponible);
        DrawTextEx(fuenteRegular, "Available",
                (Vector2){95, 620}, 20, 1, LIGHTGRAY);

        DrawRectangle(240, 620, 20, 20, ocupado);
        DrawTextEx(fuenteRegular, "Occupied",
                (Vector2){270, 620}, 20, 1, LIGHTGRAY);

        // Panel de operaciones
        DrawRectangleRounded(
            (Rectangle){40, 655, 920, 115},
            0.08f, 10, panel
        );

        // Informacion del espacio seleccionado
        if (filaSeleccionada != -1 &&
            columnaSeleccionada != -1) {

            DrawTextEx(
                fuenteBold,
                TextFormat("Selected Space: %d-%d",
                        filaSeleccionada + 1,
                        columnaSeleccionada + 1),
                (Vector2){60, 670},
                22, 1, RAYWHITE
            );

            if (mapa[filaSeleccionada][columnaSeleccionada] == LIBRE) {
                DrawTextEx(fuenteRegular, "Status: Available",
                        (Vector2){60, 700}, 18, 1, disponible);
            }
            else {
                DrawTextEx(fuenteRegular, "Status: Occupied",
                        (Vector2){60, 700}, 18, 1, ocupado);
            }
        }
        else {
            DrawTextEx(fuenteRegular, "No space selected",
                    (Vector2){60, 670}, 22, 1, LIGHTGRAY);
        }

        // Dibujar los botones
        dibujarBoton(fuenteBold, botonOcupar,
                    "Occupy Space", ocupado, mouse);

        dibujarBoton(fuenteBold, botonLiberar,
                    "Release Space", disponible, mouse);

        // Mostrar el resultado de la operacion
        DrawTextEx(fuenteRegular, mensaje,
                (Vector2){60, 740}, 17, 1, colorMensaje);

        // Identificacion del proyecto
        DrawTextEx(fuenteRegular, "INGE 3016 | Find My Spot",
                (Vector2){775, 780}, 12, 1,
                (Color){132, 146, 166, 255});

        EndMode2D();

        EndDrawing();

    }

    // Guardar el mapa antes de cerrar el programa
    if (guardarMapa(ARCHIVO_MAPA, mapa)) {
        printf("Parking map saved successfully.\n");
    }
    else {
        fprintf(stderr, "Error: Could not save parking map.\n");
    }

    // Liberar los recursos de las fuentes
    UnloadFont(fuenteRegular);
    UnloadFont(fuenteBold);

    // Cerrar la ventana
    CloseWindow();

    return 0;
}