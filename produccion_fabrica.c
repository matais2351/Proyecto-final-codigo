#include <stdio.h>
#include <stdlib.h>

#define MAX_PRODUCTOS 5
#define LONG_NOMBRE   50
#define LONG_LINEA    128

int longitudCadena(const char *s) {
    int n = 0;
    while (*(s + n) != '\0') n++;
    return n;
}

void copiarCadena(char *destino, const char *origen, int max) {
    int i = 0;
    while (*(origen + i) != '\0' && i < max - 1) {
        *(destino + i) = *(origen + i);
        i++;
    }
    *(destino + i) = '\0';
}

char aMinuscula(char c) {
    if (c >= 'A' && c <= 'Z') return (char)(c + 32);
    return c;
}

int cadenasIguales(const char *a, const char *b) {
    int i = 0;
    while (*(a + i) != '\0' && *(b + i) != '\0') {
        if (aMinuscula(*(a + i)) != aMinuscula(*(b + i))) return 0;
        i++;
    }
    return *(a + i) == '\0' && *(b + i) == '\0';
}

void leerTexto(const char *mensaje, char *destino, int max) {
    char linea[LONG_LINEA];
    int valido = 0;
    while (!valido) {
        printf("%s", mensaje);
        if (fgets(linea, LONG_LINEA, stdin) == NULL) {
            destino[0] = '\0';
            return;
        }
        int len = longitudCadena(linea);
        if (len > 0 && linea[len - 1] == '\n') linea[len - 1] = '\0';
        if (longitudCadena(linea) == 0) {
            printf("  [!] El texto no puede estar vacio.\n");
        } else {
            copiarCadena(destino, linea, max);
            valido = 1;
        }
    }
}

int leerEntero(const char *mensaje, int minimo, int maximo) {
    char linea[LONG_LINEA];
    char *fin;
    long valor;
    while (1) {
        printf("%s", mensaje);
        if (fgets(linea, LONG_LINEA, stdin) == NULL) return minimo;
        valor = strtol(linea, &fin, 10);
        if (fin == linea || (*fin != '\n' && *fin != '\0')) {
            printf("  [!] Ingrese un numero entero valido.\n");
        } else if (valor < minimo || valor > maximo) {
            printf("  [!] El valor debe estar entre %d y %d.\n", minimo, maximo);
        } else {
            return (int)valor;
        }
    }
}

double leerDecimalPositivo(const char *mensaje) {
    char linea[LONG_LINEA];
    char *fin;
    double valor;
    while (1) {
        printf("%s", mensaje);
        if (fgets(linea, LONG_LINEA, stdin) == NULL) return 1.0;
        valor = strtod(linea, &fin);
        if (fin == linea || (*fin != '\n' && *fin != '\0')) {
            printf("  [!] Ingrese un numero valido.\n");
        } else if (valor <= 0) {
            printf("  [!] El valor debe ser mayor que 0.\n");
        } else {
            return valor;
        }
    }
}

int buscarProducto(char nombres[][LONG_NOMBRE], int n, const char *buscado) {
    int i;
    for (i = 0; i < n; i++) {
        if (cadenasIguales(nombres[i], buscado)) return i;
    }
    return -1;
}

void agregarProducto(char nombres[][LONG_NOMBRE], double *tiempo,
                     double *recurso, int *demanda, int *n) {
    char nombre[LONG_NOMBRE];

    if (*n >= MAX_PRODUCTOS) {
        printf("\n[!] Ya se ingresaron los %d productos permitidos.\n", MAX_PRODUCTOS);
        return;
    }

    printf("\n--- Agregar producto (%d/%d) ---\n", *n + 1, MAX_PRODUCTOS);
    leerTexto("Nombre del producto: ", nombre, LONG_NOMBRE);

    if (buscarProducto(nombres, *n, nombre) != -1) {
        printf("[!] Ya existe un producto con ese nombre.\n");
        return;
    }

    copiarCadena(nombres[*n], nombre, LONG_NOMBRE);
    *(tiempo + *n)  = leerDecimalPositivo("Tiempo de fabricacion por unidad (horas): ");
    *(recurso + *n) = leerDecimalPositivo("Recursos requeridos por unidad: ");
    *(demanda + *n) = leerEntero("Cantidad demandada (unidades): ", 1, 1000000);
    (*n)++;
    printf("Producto agregado correctamente.\n");
}

void listarProductos(char nombres[][LONG_NOMBRE], double *tiempo,
                     double *recurso, int *demanda, int n) {
    int i;
    if (n == 0) {
        printf("\n[!] No hay productos registrados.\n");
        return;
    }
    printf("\n%-3s %-20s %-14s %-14s %-10s\n",
           "#", "Producto", "Tiempo/u (h)", "Recurso/u", "Demanda");
    printf("-------------------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%-3d %-20s %-14.2f %-14.2f %-10d\n",
               i + 1, nombres[i], *(tiempo + i), *(recurso + i), *(demanda + i));
    }
}

void editarProducto(char nombres[][LONG_NOMBRE], double *tiempo,
                    double *recurso, int *demanda, int n) {
    char buscado[LONG_NOMBRE], nuevo[LONG_NOMBRE];
    int idx, opcion;

    if (n == 0) {
        printf("\n[!] No hay productos para editar.\n");
        return;
    }

    printf("\n--- Editar producto ---\n");
    leerTexto("Nombre del producto a editar: ", buscado, LONG_NOMBRE);
    idx = buscarProducto(nombres, n, buscado);
    if (idx == -1) {
        printf("[!] Producto no encontrado.\n");
        return;
    }

    printf("Editando: %s\n", nombres[idx]);
    printf("1. Nombre\n2. Tiempo por unidad\n3. Recursos por unidad\n");
    printf("4. Cantidad demandada\n5. Todos los datos\n");
    opcion = leerEntero("Seleccione que editar: ", 1, 5);

    if (opcion == 1 || opcion == 5) {
        leerTexto("Nuevo nombre: ", nuevo, LONG_NOMBRE);
        int otro = buscarProducto(nombres, n, nuevo);
        if (otro != -1 && otro != idx) {
            printf("[!] Ya existe otro producto con ese nombre. Se conserva el anterior.\n");
        } else {
            copiarCadena(nombres[idx], nuevo, LONG_NOMBRE);
        }
    }
    if (opcion == 2 || opcion == 5)
        *(tiempo + idx) = leerDecimalPositivo("Nuevo tiempo por unidad (horas): ");
    if (opcion == 3 || opcion == 5)
        *(recurso + idx) = leerDecimalPositivo("Nuevos recursos por unidad: ");
    if (opcion == 4 || opcion == 5)
        *(demanda + idx) = leerEntero("Nueva cantidad demandada: ", 1, 1000000);

    printf("Producto actualizado correctamente.\n");
}

void eliminarProducto(char nombres[][LONG_NOMBRE], double *tiempo,
                      double *recurso, int *demanda, int *n) {
    char buscado[LONG_NOMBRE];
    int idx, i;

    if (*n == 0) {
        printf("\n[!] No hay productos para eliminar.\n");
        return;
    }

    printf("\n--- Eliminar producto ---\n");
    leerTexto("Nombre del producto a eliminar: ", buscado, LONG_NOMBRE);
    idx = buscarProducto(nombres, *n, buscado);
    if (idx == -1) {
        printf("[!] Producto no encontrado.\n");
        return;
    }

    for (i = idx; i < *n - 1; i++) {
        copiarCadena(nombres[i], nombres[i + 1], LONG_NOMBRE);
        *(tiempo + i)  = *(tiempo + i + 1);
        *(recurso + i) = *(recurso + i + 1);
        *(demanda + i) = *(demanda + i + 1);
    }
    (*n)--;
    printf("Producto eliminado correctamente.\n");
}

void analizarProduccion(char nombres[][LONG_NOMBRE], double *tiempo,
                        double *recurso, int *demanda, int n,
                        double tiempoDisp, double recursoDisp) {
    int i;
    double tiempoTotal = 0.0, recursoTotal = 0.0;
    double tProd, rProd;

    if (n == 0) {
        printf("\n[!] No hay productos registrados para analizar.\n");
        return;
    }
    if (tiempoDisp <= 0 || recursoDisp <= 0) {
        printf("\n[!] Primero configure el tiempo y los recursos disponibles (opcion 5).\n");
        return;
    }

    printf("\n================ ANALISIS DE PRODUCCION ================\n");
    printf("%-20s %-8s %-14s %-14s\n", "Producto", "Demanda", "Tiempo (h)", "Recursos");
    printf("---------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        tProd = (double)*(demanda + i) * *(tiempo + i);
        rProd = (double)*(demanda + i) * *(recurso + i);
        tiempoTotal  += tProd;
        recursoTotal += rProd;
        printf("%-20s %-8d %-14.2f %-14.2f\n", nombres[i], *(demanda + i), tProd, rProd);
    }
    printf("---------------------------------------------------------\n");
    printf("TOTAL requerido:                 %-14.2f %-14.2f\n", tiempoTotal, recursoTotal);
    printf("DISPONIBLE:                      %-14.2f %-14.2f\n", tiempoDisp, recursoDisp);
    printf("Uso de la capacidad:             %-13.1f%% %-13.1f%%\n",
           tiempoTotal / tiempoDisp * 100.0, recursoTotal / recursoDisp * 100.0);

    printf("\n--- Resultado ---\n");
    if (tiempoTotal <= tiempoDisp)
        printf("Tiempo:   SUFICIENTE (sobran %.2f h)\n", tiempoDisp - tiempoTotal);
    else
        printf("Tiempo:   INSUFICIENTE (faltan %.2f h)\n", tiempoTotal - tiempoDisp);

    if (recursoTotal <= recursoDisp)
        printf("Recursos: SUFICIENTES (sobran %.2f)\n", recursoDisp - recursoTotal);
    else
        printf("Recursos: INSUFICIENTES (faltan %.2f)\n", recursoTotal - recursoDisp);

    if (tiempoTotal <= tiempoDisp && recursoTotal <= recursoDisp)
        printf("\n>>> La fabrica SI puede cumplir con la demanda.\n");
    else
        printf("\n>>> La fabrica NO puede cumplir con la demanda.\n");
}

void mostrarMenu(void) {
    printf("\n=========== FABRICA DE COMPONENTES ELECTRONICOS ===========\n");
    printf("1. Agregar producto\n");
    printf("2. Listar productos\n");
    printf("3. Editar producto\n");
    printf("4. Eliminar producto\n");
    printf("5. Configurar tiempo y recursos disponibles\n");
    printf("6. Calcular produccion y verificar factibilidad\n");
    printf("0. Salir\n");
}

int main(void) {
    char   nombres[MAX_PRODUCTOS][LONG_NOMBRE];
    double tiempo[MAX_PRODUCTOS];
    double recurso[MAX_PRODUCTOS];
    int    demanda[MAX_PRODUCTOS];
    int    n = 0;
    double tiempoDisp = 0.0, recursoDisp = 0.0;
    int    opcion;

    do {
        mostrarMenu();
        opcion = leerEntero("Seleccione una opcion: ", 0, 6);

        switch (opcion) {
            case 1: agregarProducto(nombres, tiempo, recurso, demanda, &n); break;
            case 2: listarProductos(nombres, tiempo, recurso, demanda, n);  break;
            case 3: editarProducto(nombres, tiempo, recurso, demanda, n);   break;
            case 4: eliminarProducto(nombres, tiempo, recurso, demanda, &n); break;
            case 5:
                tiempoDisp  = leerDecimalPositivo("Tiempo de produccion disponible (horas): ");
                recursoDisp = leerDecimalPositivo("Recursos disponibles (unidades): ");
                printf("Limites configurados.\n");
                break;
            case 6:
                analizarProduccion(nombres, tiempo, recurso, demanda, n,
                                   tiempoDisp, recursoDisp);
                break;
            case 0: printf("\nPrograma finalizado.\n"); break;
        }
    } while (opcion != 0);

    return 0;
}
