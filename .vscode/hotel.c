#include <stdio.h>
#include <string.h>

#define NUM_HABITACIONES 5
#define MAX_CEDULA 20
#define MAX_PAGOS 100
#define TARIFA_NOCHE 25.00
#define NOCHES_DESC_MEDIO 3
#define NOCHES_DESC_ALTO 7
#define DESC_MEDIO 0.10
#define DESC_ALTO 0.20
#define DIA_MIN 1
#define DIA_MAX 31

char cedulas[NUM_HABITACIONES][MAX_CEDULA];
int diasIngreso[NUM_HABITACIONES];
int ocupada[NUM_HABITACIONES];

char pagosCedula[MAX_PAGOS][MAX_CEDULA];
double pagosValor[MAX_PAGOS];
int totalPagos = 0;

void limpiarBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int leerEntero(int *valor) {
    if (scanf("%d", valor) != 1) {
        limpiarBuffer();
        return 0;
    }
    limpiarBuffer();
    return 1;
}

int pedirHabitacion(void) {
    int hab;
    printf("Numero de habitacion (0-%d): ", NUM_HABITACIONES - 1);
    if (!leerEntero(&hab)) {
        printf("Error: debe ingresar un numero entero.\n");
        return -1;
    }
    if (hab < 0 || hab > NUM_HABITACIONES - 1) {
        printf("Error: habitacion fuera de rango (debe estar entre 0 y %d).\n",
               NUM_HABITACIONES - 1);
        return -1;
    }
    return hab;
}

int pedirDia(const char *mensaje, int diaMinimo) {
    int dia;
    while (1) {
        printf("%s (%d-%d): ", mensaje, DIA_MIN, DIA_MAX);
        if (!leerEntero(&dia)) {
            printf("Error: debe ingresar un numero entero.\n");
            continue;
        }
        if (dia < DIA_MIN || dia > DIA_MAX) {
            printf("Error: dia fuera de rango (debe estar entre %d y %d).\n",
                   DIA_MIN, DIA_MAX);
            continue;
        }
        if (dia < diaMinimo) {
            printf("Error: el dia de salida (%d) no puede ser menor al dia de ingreso (%d).\n",
                   dia, diaMinimo);
            continue;
        }
        return dia;
    }
}

double porcentajeDescuento(int noches) {
    if (noches >= NOCHES_DESC_ALTO) {
        return DESC_ALTO;
    }
    if (noches >= NOCHES_DESC_MEDIO) {
        return DESC_MEDIO;
    }
    return 0.0;
}

void inicializar(void) {
    int i;
    for (i = 0; i < NUM_HABITACIONES; i++) {
        ocupada[i] = 0;
        diasIngreso[i] = 0;
        cedulas[i][0] = '\0';
    }
}

void mostrarMenu(void) {
    printf("\n===== HOTEL =====\n");
    printf("1. Mostrar habitaciones\n");
    printf("2. Ingreso de huesped\n");
    printf("3. Salida de huesped\n");
    printf("4. Mostrar pagos\n");
    printf("5. Salir\n");
    printf("Seleccione una opcion: ");
}

void mostrarHabitaciones(void) {
    int i;
    printf("\n--- Estado de las habitaciones ---\n");
    for (i = 0; i < NUM_HABITACIONES; i++) {
        if (ocupada[i]) {
            printf("Habitacion %d: OCUPADA (cedula: %s, ingreso dia %d)\n",
                   i, cedulas[i], diasIngreso[i]);
        } else {
            printf("Habitacion %d: LIBRE\n", i);
        }
    }
}

void ingresoHuesped(void) {
    char cedula[MAX_CEDULA];
    int hab, dia;

    printf("\n--- Ingreso de huesped ---\n");
    printf("Cedula (max. 19 caracteres, sin espacios): ");
    if (scanf("%19s", cedula) != 1) {
        limpiarBuffer();
        printf("Error: cedula no valida.\n");
        return;
    }
    limpiarBuffer();

    hab = pedirHabitacion();
    if (hab == -1) {
        return;
    }
    if (ocupada[hab]) {
        printf("Error: la habitacion %d ya esta ocupada.\n", hab);
        return;
    }

    dia = pedirDia("Dia de ingreso", DIA_MIN);

    strcpy(cedulas[hab], cedula);
    diasIngreso[hab] = dia;
    ocupada[hab] = 1;
    printf("Ingreso registrado: cedula %s en la habitacion %d (dia %d).\n",
           cedula, hab, dia);
}

void salidaHuesped(void) {
    int hab, diaSalida, noches, nochesCobradas;
    double subtotal, porcentaje, descuento, total;

    printf("\n--- Salida de huesped ---\n");
    hab = pedirHabitacion();
    if (hab == -1) {
        return;
    }
    if (!ocupada[hab]) {
        printf("Error: la habitacion %d no tiene huesped.\n", hab);
        return;
    }
    if (totalPagos >= MAX_PAGOS) {
        printf("Error: el historial de pagos esta lleno.\n");
        return;
    }

    diaSalida = pedirDia("Dia de salida", diasIngreso[hab]);

    noches = diaSalida - diasIngreso[hab];
    nochesCobradas = (noches < 1) ? 1 : noches;
    subtotal = nochesCobradas * TARIFA_NOCHE;
    porcentaje = porcentajeDescuento(nochesCobradas);
    descuento = subtotal * porcentaje;
    total = subtotal - descuento;

    printf("\nCedula: %s\n", cedulas[hab]);
    printf("Noches cobradas: %d\n", nochesCobradas);
    printf("Subtotal: $%.2f\n", subtotal);
    printf("Descuento (%.0f%%): $%.2f\n", porcentaje * 100, descuento);
    printf("Total a pagar: $%.2f\n", total);

    strcpy(pagosCedula[totalPagos], cedulas[hab]);
    pagosValor[totalPagos] = total;
    totalPagos++;

    ocupada[hab] = 0;
    diasIngreso[hab] = 0;
    cedulas[hab][0] = '\0';
    printf("La habitacion %d ha quedado libre.\n", hab);
}

void mostrarPagos(void) {
    int i;
    double recaudado = 0.0;

    if (totalPagos == 0) {
        printf("\nNo hay pagos registrados: ningun huesped se ha retirado.\n");
        return;
    }

    printf("\n--- Pagos realizados ---\n");
    printf("%-22s %s\n", "Cedula", "Pago");
    printf("-----------------------------------\n");
    for (i = 0; i < totalPagos; i++) {
        printf("%-22s $%.2f\n", pagosCedula[i], pagosValor[i]);
        recaudado += pagosValor[i];
    }
    printf("-----------------------------------\n");
    printf("%-22s $%.2f\n", "TOTAL RECAUDADO", recaudado);
}

int main(void) {
    int opcion;

    inicializar();

    do {
        mostrarMenu();
        if (!leerEntero(&opcion)) {
            opcion = -1;
        }

        switch (opcion) {
            case 1:
                mostrarHabitaciones();
                break;
            case 2:
                ingresoHuesped();
                break;
            case 3:
                salidaHuesped();
                break;
            case 4:
                mostrarPagos();
                break;
            case 5:
                printf("\nSaliendo del programa. Hasta luego.\n");
                break;
            default:
                printf("\nOpcion inexistente. Intente de nuevo.\n");
        }
    } while (opcion != 5);

    return 0;
}
