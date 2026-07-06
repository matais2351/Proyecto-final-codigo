#include <stdio.h>

#define ASIGNATURAS 3
#define NOTA_APROBACION 6

int main() {
    int estudiantes;

    printf("Ingrese el numero de estudiantes: ");
    scanf("%d", &estudiantes);

    while (estudiantes <= 0) {
        printf("Error. Ingrese un numero valido de estudiantes: ");
        scanf("%d", &estudiantes);
    }

    float calificaciones[estudiantes][ASIGNATURAS];

    // Ingreso y validacion de notas
    for (int i = 0; i < estudiantes; i++) {
        printf("\nEstudiante %d\n", i + 1);

        for (int j = 0; j < ASIGNATURAS; j++) {
            do {
                printf("Ingrese la calificacion de la asignatura %d: ", j + 1);
                scanf("%f", &calificaciones[i][j]);

                if (calificaciones[i][j] < 0 || calificaciones[i][j] > 10) {
                    printf("Error: la nota debe estar entre 0 y 10.\n");
                }

            } while (calificaciones[i][j] < 0 || calificaciones[i][j] > 10);
        }
    }

    printf("\n===== RESULTADOS POR ESTUDIANTE =====\n");

    for (int i = 0; i < estudiantes; i++) {
        float suma = 0;
        float mayor = calificaciones[i][0];
        float menor = calificaciones[i][0];

        for (int j = 0; j < ASIGNATURAS; j++) {
            suma += calificaciones[i][j];

            if (calificaciones[i][j] > mayor) {
                mayor = calificaciones[i][j];
            }

            if (calificaciones[i][j] < menor) {
                menor = calificaciones[i][j];
            }
        }

        float promedio = suma / ASIGNATURAS;

        printf("\nEstudiante %d\n", i + 1);
        printf("Promedio: %.2f\n", promedio);
        printf("Nota mas alta: %.2f\n", mayor);
        printf("Nota mas baja: %.2f\n", menor);
    }

    printf("\n===== RESULTADOS POR ASIGNATURA =====\n");

    for (int j = 0; j < ASIGNATURAS; j++) {
        float suma = 0;
        float mayor = calificaciones[0][j];
        float menor = calificaciones[0][j];
        int aprobados = 0;
        int reprobados = 0;

        for (int i = 0; i < estudiantes; i++) {
            suma += calificaciones[i][j];

            if (calificaciones[i][j] > mayor) {
                mayor = calificaciones[i][j];
            }

            if (calificaciones[i][j] < menor) {
                menor = calificaciones[i][j];
            }

            if (calificaciones[i][j] >= NOTA_APROBACION) {
                aprobados++;
            } else {
                reprobados++;
            }
        }

        float promedio = suma / estudiantes;

        printf("\nAsignatura %d\n", j + 1);
        printf("Promedio: %.2f\n", promedio);
        printf("Nota mas alta: %.2f\n", mayor);
        printf("Nota mas baja: %.2f\n", menor);
        printf("Aprobados: %d\n", aprobados);
        printf("Reprobados: %d\n", reprobados);
    }

    return 0;
}