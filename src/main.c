#include <stdio.h>

#define ESTUDIANTES 4
#define EXAMENES 3

int totalEstudiante(int m[][EXAMENES], int fila)
{
    int suma = 0;

    for (int examen = 0; examen < EXAMENES; examen++)
    {
        suma += m[fila][examen];
    }

    return suma;
}

double promedioExamen(int m[][EXAMENES], int filas, int columna)
{
    int suma = 0;

    for (int estudiante = 0; estudiante < filas; estudiante++)
    {
        suma += m[estudiante][columna];
    }

    return (double)suma / filas;
}

int main(void)
{
    int matriz[ESTUDIANTES][EXAMENES];

    for (int estudiante = 0; estudiante < ESTUDIANTES; estudiante++)
    {
        printf("Estudiante %d\n", estudiante + 1);

        for (int examen = 0; examen < EXAMENES; examen++)
        {
            printf("Nota %d: ", examen + 1);
            scanf("%d", &matriz[estudiante][examen]);
        }
    }

    printf("\n--- Totales por estudiante ---\n");

    for (int estudiante = 0; estudiante < ESTUDIANTES; estudiante++)
    {
        printf("Estudiante %d: %d\n",
               estudiante + 1,
               totalEstudiante(matriz, estudiante));
    }

    printf("\n--- Promedios por examen ---\n");

    for (int examen = 0; examen < EXAMENES; examen++)
    {
        printf("Examen %d: %.2f\n",
               examen + 1,
               promedioExamen(matriz, ESTUDIANTES, examen));
    }

    int maxima = matriz[0][0];
    int filaMax = 0;
    int columnaMax = 0;

    for (int estudiante = 0; estudiante < ESTUDIANTES; estudiante++)
    {
        for (int examen = 0; examen < EXAMENES; examen++)
        {
            if (matriz[estudiante][examen] > maxima)
            {
                maxima = matriz[estudiante][examen];
                filaMax = estudiante;
                columnaMax = examen;
            }
        }
    }

    printf("\nCalificacion maxima de la clase: %d\n", maxima);
    printf("Estudiante %d, Examen %d\n",
           filaMax + 1,
           columnaMax + 1);

    return 0;
}