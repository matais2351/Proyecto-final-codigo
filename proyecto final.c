/*
 * =============================================================================
 *  CASO 7: Cálculo de costos de platos en un restaurante
 *  Archivo único: restaurante.c
 *
 *  Compilar:  gcc -Wall -std=c99 -o restaurante restaurante.c
 *  Ejecutar:  ./restaurante
 * =============================================================================
 *
 *  ESTRUCTURA INTERNA (en orden de aparición):
 *   1. Includes y constantes globales
 *   2. Definición de estructuras (Ingrediente, Plato, RelacionPlatoIngrediente)
 *   3. Arreglos globales y contadores
 *   4. Utilidades de entrada segura (fgets + validaciones)
 *   5. Módulo de Ingredientes (RF1)
 *   6. Módulo de Platos (RF2)
 *   7. Módulo de Relaciones plato-ingrediente (RF3)
 *   8. Módulo de Reportes y cálculo de costos (RF4)
 *   9. Módulo de Persistencia en CSV (RF5)
 *  10. Menús y main (RF6)
 */

/* ============================================================================
   1. INCLUDES Y CONSTANTES
   ============================================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INGREDIENTES  200
#define MAX_PLATOS        200
#define MAX_RELACIONES    1000

#define MAX_NOMBRE        60
#define MAX_CODIGO        15
#define MAX_UNIDAD        15
#define MAX_CATEGORIA     30
#define MAX_LINEA         512

#define ARCHIVO_INGREDIENTES  "ingredientes.csv"
#define ARCHIVO_PLATOS        "platos.csv"
#define ARCHIVO_RELACIONES    "plato_ingredientes.csv"


typedef struct {
    char  codigo_ing[MAX_CODIGO];
    char  nombre_ing[MAX_NOMBRE];
    float costo_unitario;
    char  unidad_medida[MAX_UNIDAD];
    int   activo;
} Ingrediente;


typedef struct {
    char  codigo_plato[MAX_CODIGO];
    char  nombre_plato[MAX_NOMBRE];
    char  categoria[MAX_CATEGORIA];
    float impuesto_porcentaje;
    float servicio_porcentaje;
    float ganancia_porcentaje;
    int   activo;
} Plato;


typedef struct {
    char  codigo_plato[MAX_CODIGO];
    char  codigo_ing[MAX_CODIGO];
    float cantidad_usada;
    int   activo;
} RelacionPlatoIngrediente;


Ingrediente              listaIngredientes[MAX_INGREDIENTES];
int                      totalIngredientes = 0;

Plato                    listaPlatos[MAX_PLATOS];
int                      totalPlatos = 0;

RelacionPlatoIngrediente listaRelaciones[MAX_RELACIONES];
int                      totalRelaciones = 0;


void leerCadena(char *destino, int tam) {
    if (fgets(destino, tam, stdin) != NULL) {
        size_t len = strlen(destino);
        if (len > 0 && destino[len - 1] == '\n') {
            destino[len - 1] = '\0';
        } else {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) { }
        }
    } else {
        destino[0] = '\0';
        printf("\n[Fin de entrada detectado. Cerrando el programa...]\n");
        exit(0);
    }
}


float leerFloat(const char *mensaje) {
    char buffer[64];
    float valor;
    int valido;
    do {
        printf("%s", mensaje);
        leerCadena(buffer, sizeof(buffer));
        valido = (sscanf(buffer, "%f", &valor) == 1);
        if (!valido) printf("  -> Entrada invalida. Ingrese un numero (ej: 12.5)\n");
    } while (!valido);
    return valor;
}


float leerFloatPositivo(const char *mensaje) {
    float valor;
    do {
        valor = leerFloat(mensaje);
        if (valor <= 0) printf("  -> El valor debe ser mayor a 0.\n");
    } while (valor <= 0);
    return valor;
}


float leerPorcentaje(const char *mensaje, float limite) {
    float valor;
    do {
        valor = leerFloat(mensaje);
        if (valor < 0 || valor >= limite)
            printf("  -> El porcentaje debe estar entre 0 y %.0f.\n", limite);
    } while (valor < 0 || valor >= limite);
    return valor;
}


int leerOpcionMenu(const char *mensaje, int min, int max) {
    char buffer[32];
    int valor, valido;
    do {
        printf("%s", mensaje);
        leerCadena(buffer, sizeof(buffer));
        valido = (sscanf(buffer, "%d", &valor) == 1) && valor >= min && valor <= max;
        if (!valido)
            printf("  -> Opcion invalida. Ingrese un numero entre %d y %d.\n", min, max);
    } while (!valido);
    return valor;
}


int confirmar(const char *mensaje) {
    char buffer[16];
    printf("%s (s/n): ", mensaje);
    leerCadena(buffer, sizeof(buffer));
    return (buffer[0] == 's' || buffer[0] == 'S');
}


int contieneSubcadena(const char *texto, const char *sub) {
    char t[256], s[256];
    int i;
    for (i = 0; texto[i] && i < 255; i++) t[i] = (char)tolower((unsigned char)texto[i]);
    t[i] = '\0';
    for (i = 0; sub[i] && i < 255; i++)  s[i] = (char)tolower((unsigned char)sub[i]);
    s[i] = '\0';
    return strstr(t, s) != NULL;
}


int existeCodigoIngrediente(const char *codigo) {
    int i;
    for (i = 0; i < totalIngredientes; i++)
        if (listaIngredientes[i].activo &&
            strcmp(listaIngredientes[i].codigo_ing, codigo) == 0) return 1;
    return 0;
}

/
int buscarIndiceIngrediente(const char *codigo) {
    int i;
    for (i = 0; i < totalIngredientes; i++)
        if (listaIngredientes[i].activo &&
            strcmp(listaIngredientes[i].codigo_ing, codigo) == 0) return i;
    return -1;
}


Ingrediente *obtenerIngredientePorCodigo(const char *codigo) {
    int idx = buscarIndiceIngrediente(codigo);
    return (idx == -1) ? NULL : &listaIngredientes[idx];
}

void registrarIngrediente(void) {
    if (totalIngredientes >= MAX_INGREDIENTES) {
        printf("\nNo se pueden registrar mas ingredientes (limite alcanzado).\n");
        return;
    }

    Ingrediente nuevo;
    char buffer[MAX_CODIGO];

    printf("\n--- Registrar nuevo ingrediente ---\n");

    do {
        printf("Codigo del ingrediente: ");
        leerCadena(buffer, MAX_CODIGO);
        if (existeCodigoIngrediente(buffer))
            printf("  -> Ese codigo ya existe. Ingrese uno distinto.\n");
    } while (existeCodigoIngrediente(buffer));
    strcpy(nuevo.codigo_ing, buffer);

    printf("Nombre del ingrediente: ");
    leerCadena(nuevo.nombre_ing, MAX_NOMBRE);

    nuevo.costo_unitario = leerFloatPositivo("Costo unitario (> 0): ");

    printf("Unidad de medida (ej: kg, lt, unidad): ");
    leerCadena(nuevo.unidad_medida, MAX_UNIDAD);

    nuevo.activo = 1;
    listaIngredientes[totalIngredientes++] = nuevo;
    printf("\nIngrediente registrado correctamente.\n");
}


void listarIngredientes(void) {
    int i, mostrados = 0;
    printf("\n%-12s %-25s %-15s %-12s\n", "CODIGO", "NOMBRE", "COSTO UNIT.", "UNIDAD");
    printf("--------------------------------------------------------------\n");
    for (i = 0; i < totalIngredientes; i++) {
        if (!listaIngredientes[i].activo) continue;
        printf("%-12s %-25s %-15.2f %-12s\n",
               listaIngredientes[i].codigo_ing,
               listaIngredientes[i].nombre_ing,
               listaIngredientes[i].costo_unitario,
               listaIngredientes[i].unidad_medida);
        mostrados++;
    }
    if (mostrados == 0) printf("(No hay ingredientes registrados)\n");
}

void buscarIngrediente(void) {
    char buffer[MAX_NOMBRE];
    int i, encontrados = 0, opcion;

    printf("\nBuscar por (1) Codigo  (2) Nombre/subcadena: ");
    opcion = leerOpcionMenu("", 1, 2);
    printf("Ingrese el texto a buscar: ");
    leerCadena(buffer, MAX_NOMBRE);

    printf("\n%-12s %-25s %-15s %-12s\n", "CODIGO", "NOMBRE", "COSTO UNIT.", "UNIDAD");
    printf("--------------------------------------------------------------\n");
    for (i = 0; i < totalIngredientes; i++) {
        if (!listaIngredientes[i].activo) continue;
        int coincide = (opcion == 1)
            ? strcmp(listaIngredientes[i].codigo_ing, buffer) == 0
            : contieneSubcadena(listaIngredientes[i].nombre_ing, buffer);
        if (coincide) {
            printf("%-12s %-25s %-15.2f %-12s\n",
                   listaIngredientes[i].codigo_ing,
                   listaIngredientes[i].nombre_ing,
                   listaIngredientes[i].costo_unitario,
                   listaIngredientes[i].unidad_medida);
            encontrados++;
        }
    }
    if (encontrados == 0) printf("(Sin resultados)\n");
}

void actualizarIngrediente(void) {
    char codigo[MAX_CODIGO];
    int idx, opcion;
    Ingrediente *ing;

    printf("\n--- Actualizar ingrediente ---\n");
    printf("Codigo del ingrediente a actualizar: ");
    leerCadena(codigo, MAX_CODIGO);

    idx = buscarIndiceIngrediente(codigo);
    if (idx == -1) { printf("No existe un ingrediente con ese codigo.\n"); return; }

    ing = &listaIngredientes[idx];

    printf("Editando '%s' (codigo no se puede modificar)\n", ing->nombre_ing);
    printf("1. Nombre        (actual: %s)\n", ing->nombre_ing);
    printf("2. Costo unitario(actual: %.2f)\n", ing->costo_unitario);
    printf("3. Unidad medida (actual: %s)\n", ing->unidad_medida);
    printf("4. Cancelar\n");
    opcion = leerOpcionMenu("Que desea modificar? ", 1, 4);

    switch (opcion) {
        case 1: printf("Nuevo nombre: "); leerCadena(ing->nombre_ing, MAX_NOMBRE); break;
        case 2: ing->costo_unitario = leerFloatPositivo("Nuevo costo (> 0): "); break;
        case 3: printf("Nueva unidad: "); leerCadena(ing->unidad_medida, MAX_UNIDAD); break;
        case 4: printf("Cancelado.\n"); return;
    }
    printf("Ingrediente actualizado correctamente.\n");
}

int ingredienteEnUso(const char *codigo_ing);


void eliminarIngrediente(void) {
    char codigo[MAX_CODIGO];
    int idx;

    printf("\n--- Eliminar ingrediente ---\n");
    printf("Codigo del ingrediente a eliminar: ");
    leerCadena(codigo, MAX_CODIGO);

    idx = buscarIndiceIngrediente(codigo);
    if (idx == -1) { printf("No existe un ingrediente con ese codigo.\n"); return; }

    if (ingredienteEnUso(codigo)) {
        printf("No se puede eliminar: el ingrediente esta asociado a uno o mas platos.\n");
        printf("Primero quite esas asociaciones desde el menu 3.\n");
        return;
    }

    printf("Ingrediente: %s - %s\n",
           listaIngredientes[idx].codigo_ing, listaIngredientes[idx].nombre_ing);
    if (confirmar("Esta seguro que desea eliminarlo?")) {
        
        listaIngredientes[idx].activo = 0;
        printf("Ingrediente eliminado correctamente.\n");
    } else {
        printf("Operacion cancelada.\n");
    }
}


void eliminarRelacionesDePlato(const char *codigo_plato);
float calcularCostoIngredientes(const char *codigo_plato);
float calcularCostoFinal(const char *codigo_plato);

int existeCodigoPlato(const char *codigo) {
    int i;
    for (i = 0; i < totalPlatos; i++)
        if (listaPlatos[i].activo &&
            strcmp(listaPlatos[i].codigo_plato, codigo) == 0) return 1;
    return 0;
}

int buscarIndicePlato(const char *codigo) {
    int i;
    for (i = 0; i < totalPlatos; i++)
        if (listaPlatos[i].activo &&
            strcmp(listaPlatos[i].codigo_plato, codigo) == 0) return i;
    return -1;
}

Plato *obtenerPlatoPorCodigo(const char *codigo) {
    int idx = buscarIndicePlato(codigo);
    return (idx == -1) ? NULL : &listaPlatos[idx];
}

void registrarPlato(void) {
    if (totalPlatos >= MAX_PLATOS) {
        printf("\nNo se pueden registrar mas platos (limite alcanzado).\n");
        return;
    }

    Plato nuevo;
    char buffer[MAX_CODIGO];

    printf("\n--- Registrar nuevo plato ---\n");

    do {
        printf("Codigo del plato: ");
        leerCadena(buffer, MAX_CODIGO);
        if (existeCodigoPlato(buffer))
            printf("  -> Ese codigo ya existe. Ingrese uno distinto.\n");
    } while (existeCodigoPlato(buffer));
    strcpy(nuevo.codigo_plato, buffer);

    printf("Nombre del plato: ");
    leerCadena(nuevo.nombre_plato, MAX_NOMBRE);

    printf("Categoria (ej: entrada, fuerte, postre): ");
    leerCadena(nuevo.categoria, MAX_CATEGORIA);

    nuevo.impuesto_porcentaje = leerPorcentaje("Impuesto (%, 0-99): ", 100);
    nuevo.servicio_porcentaje = leerPorcentaje("Servicio (%, 0-99): ", 100);
    nuevo.ganancia_porcentaje = leerPorcentaje("Ganancia (%, 0-99): ", 100);

    nuevo.activo = 1;
    listaPlatos[totalPlatos++] = nuevo;
    printf("\nPlato registrado. Asocie ingredientes desde el menu 3.\n");
}


void listarPlatos(void) {
    int i, mostrados = 0;
    printf("\n%-10s %-22s %-12s %-14s %-12s\n",
           "CODIGO", "NOMBRE", "CATEGORIA", "COSTO ING.", "COSTO FINAL");
    printf("------------------------------------------------------------------------\n");
    for (i = 0; i < totalPlatos; i++) {
        if (!listaPlatos[i].activo) continue;
        printf("%-10s %-22s %-12s %-14.2f %-12.2f\n",
               listaPlatos[i].codigo_plato,
               listaPlatos[i].nombre_plato,
               listaPlatos[i].categoria,
               calcularCostoIngredientes(listaPlatos[i].codigo_plato),
               calcularCostoFinal(listaPlatos[i].codigo_plato));
        mostrados++;
    }
    if (mostrados == 0) printf("(No hay platos registrados)\n");
}


void buscarPlato(void) {
    char buffer[MAX_NOMBRE];
    int i, encontrados = 0, opcion;

    printf("\nBuscar por (1) Codigo  (2) Nombre/subcadena: ");
    opcion = leerOpcionMenu("", 1, 2);
    printf("Ingrese el texto a buscar: ");
    leerCadena(buffer, MAX_NOMBRE);

    printf("\n%-10s %-22s %-12s %-14s %-12s\n",
           "CODIGO", "NOMBRE", "CATEGORIA", "COSTO ING.", "COSTO FINAL");
    printf("------------------------------------------------------------------------\n");
    for (i = 0; i < totalPlatos; i++) {
        if (!listaPlatos[i].activo) continue;
        int coincide = (opcion == 1)
            ? strcmp(listaPlatos[i].codigo_plato, buffer) == 0
            : contieneSubcadena(listaPlatos[i].nombre_plato, buffer);
        if (coincide) {
            printf("%-10s %-22s %-12s %-14.2f %-12.2f\n",
                   listaPlatos[i].codigo_plato,
                   listaPlatos[i].nombre_plato,
                   listaPlatos[i].categoria,
                   calcularCostoIngredientes(listaPlatos[i].codigo_plato),
                   calcularCostoFinal(listaPlatos[i].codigo_plato));
            encontrados++;
        }
    }
    if (encontrados == 0) printf("(Sin resultados)\n");
}


void actualizarPlato(void) {
    char codigo[MAX_CODIGO];
    int idx, opcion;
    Plato *p;

    printf("\n--- Actualizar plato ---\n");
    printf("Codigo del plato a actualizar: ");
    leerCadena(codigo, MAX_CODIGO);

    idx = buscarIndicePlato(codigo);
    if (idx == -1) { printf("No existe un plato con ese codigo.\n"); return; }

    p = &listaPlatos[idx];
    printf("Editando '%s'\n", p->nombre_plato);
    printf("1. Nombre        (actual: %s)\n", p->nombre_plato);
    printf("2. Categoria     (actual: %s)\n", p->categoria);
    printf("3. Impuesto %%   (actual: %.2f)\n", p->impuesto_porcentaje);
    printf("4. Servicio %%   (actual: %.2f)\n", p->servicio_porcentaje);
    printf("5. Ganancia %%   (actual: %.2f)\n", p->ganancia_porcentaje);
    printf("6. Cancelar\n");
    opcion = leerOpcionMenu("Que desea modificar? ", 1, 6);

    switch (opcion) {
        case 1: printf("Nuevo nombre: "); leerCadena(p->nombre_plato, MAX_NOMBRE); break;
        case 2: printf("Nueva categoria: "); leerCadena(p->categoria, MAX_CATEGORIA); break;
        case 3: p->impuesto_porcentaje = leerPorcentaje("Nuevo impuesto (0-99): ", 100); break;
        case 4: p->servicio_porcentaje = leerPorcentaje("Nuevo servicio (0-99): ", 100); break;
        case 5: p->ganancia_porcentaje = leerPorcentaje("Nueva ganancia (0-99): ", 100); break;
        case 6: printf("Cancelado.\n"); return;
    }
    printf("Plato actualizado correctamente.\n");
}

void eliminarPlato(void) {
    char codigo[MAX_CODIGO];
    int idx;

    printf("\n--- Eliminar plato ---\n");
    printf("Codigo del plato a eliminar: ");
    leerCadena(codigo, MAX_CODIGO);

    idx = buscarIndicePlato(codigo);
    if (idx == -1) { printf("No existe un plato con ese codigo.\n"); return; }

    printf("Plato: %s - %s\n", listaPlatos[idx].codigo_plato, listaPlatos[idx].nombre_plato);
    printf("ADVERTENCIA: se eliminaran tambien todas sus relaciones con ingredientes.\n");

    if (confirmar("Esta seguro?")) {
        eliminarRelacionesDePlato(codigo);  /* cascada */
        listaPlatos[idx].activo = 0;
        printf("Plato y sus relaciones eliminados correctamente.\n");
    } else {
        printf("Operacion cancelada.\n");
    }
}


int existeRelacion(const char *codigo_plato, const char *codigo_ing) {
    int i;
    for (i = 0; i < totalRelaciones; i++)
        if (listaRelaciones[i].activo &&
            strcmp(listaRelaciones[i].codigo_plato, codigo_plato) == 0 &&
            strcmp(listaRelaciones[i].codigo_ing, codigo_ing) == 0) return 1;
    return 0;
}

int buscarIndiceRelacion(const char *codigo_plato, const char *codigo_ing) {
    int i;
    for (i = 0; i < totalRelaciones; i++)
        if (listaRelaciones[i].activo &&
            strcmp(listaRelaciones[i].codigo_plato, codigo_plato) == 0 &&
            strcmp(listaRelaciones[i].codigo_ing, codigo_ing) == 0) return i;
    return -1;
}


int ingredienteEnUso(const char *codigo_ing) {
    int i;
    for (i = 0; i < totalRelaciones; i++)
        if (listaRelaciones[i].activo &&
            strcmp(listaRelaciones[i].codigo_ing, codigo_ing) == 0) return 1;
    return 0;
}


void eliminarRelacionesDePlato(const char *codigo_plato) {
    int i;
    for (i = 0; i < totalRelaciones; i++)
        if (listaRelaciones[i].activo &&
            strcmp(listaRelaciones[i].codigo_plato, codigo_plato) == 0)
            listaRelaciones[i].activo = 0;
}


void asociarIngredienteAPlato(void) {
    if (totalRelaciones >= MAX_RELACIONES) {
        printf("\nNo se pueden registrar mas relaciones (limite alcanzado).\n");
        return;
    }

    char codigoPlato[MAX_CODIGO], codigoIng[MAX_CODIGO];
    RelacionPlatoIngrediente nueva;

    printf("\n--- Asociar ingrediente a un plato ---\n");

    printf("Codigo del plato: ");
    leerCadena(codigoPlato, MAX_CODIGO);
    if (obtenerPlatoPorCodigo(codigoPlato) == NULL) {
        printf("No existe un plato con ese codigo.\n"); return;
    }

    printf("Codigo del ingrediente: ");
    leerCadena(codigoIng, MAX_CODIGO);
    if (obtenerIngredientePorCodigo(codigoIng) == NULL) {
        printf("No existe un ingrediente con ese codigo.\n"); return;
    }

    if (existeRelacion(codigoPlato, codigoIng)) {
        printf("Este ingrediente ya esta asociado a ese plato.\n");
        printf("Use la opcion 'Actualizar cantidad usada' si desea cambiar la cantidad.\n");
        return;
    }

    strcpy(nueva.codigo_plato, codigoPlato);
    strcpy(nueva.codigo_ing, codigoIng);
    nueva.cantidad_usada = leerFloatPositivo("Cantidad usada (> 0): ");
    nueva.activo = 1;

    listaRelaciones[totalRelaciones++] = nueva;
    printf("Ingrediente '%s' asociado al plato '%s' correctamente.\n",
           obtenerIngredientePorCodigo(codigoIng)->nombre_ing,
           obtenerPlatoPorCodigo(codigoPlato)->nombre_plato);
}


void listarIngredientesDePlato(void) {
    char codigoPlato[MAX_CODIGO];
    int i, encontrados = 0;
    float totalCosto = 0;
    Plato *p;

    printf("\n--- Listar ingredientes de un plato ---\n");
    printf("Codigo del plato: ");
    leerCadena(codigoPlato, MAX_CODIGO);

    p = obtenerPlatoPorCodigo(codigoPlato);
    if (p == NULL) { printf("No existe un plato con ese codigo.\n"); return; }

    printf("\nIngredientes de '%s':\n", p->nombre_plato);
    printf("%-12s %-22s %-10s %-10s %-14s\n",
           "COD.ING.", "NOMBRE", "CANTIDAD", "UNIDAD", "COSTO PARCIAL");
    printf("----------------------------------------------------------------------\n");

    for (i = 0; i < totalRelaciones; i++) {
        Ingrediente *ing;
        float costoParcial;
        if (!listaRelaciones[i].activo) continue;
        if (strcmp(listaRelaciones[i].codigo_plato, codigoPlato) != 0) continue;

        ing = obtenerIngredientePorCodigo(listaRelaciones[i].codigo_ing);
        if (ing == NULL) continue;

        costoParcial = ing->costo_unitario * listaRelaciones[i].cantidad_usada;
        totalCosto += costoParcial;

        printf("%-12s %-22s %-10.2f %-10s %-14.2f\n",
               ing->codigo_ing, ing->nombre_ing,
               listaRelaciones[i].cantidad_usada, ing->unidad_medida,
               costoParcial);
        encontrados++;
    }

    if (encontrados == 0) {
        printf("(Este plato no tiene ingredientes asociados todavia)\n");
    } else {
        printf("----------------------------------------------------------------------\n");
        printf("Costo total de ingredientes: %.2f\n", totalCosto);
    }
}


void actualizarCantidadUsada(void) {
    char codigoPlato[MAX_CODIGO], codigoIng[MAX_CODIGO];
    int idx;

    printf("\n--- Actualizar cantidad usada ---\n");
    printf("Codigo del plato: ");      leerCadena(codigoPlato, MAX_CODIGO);
    printf("Codigo del ingrediente: "); leerCadena(codigoIng, MAX_CODIGO);

    idx = buscarIndiceRelacion(codigoPlato, codigoIng);
    if (idx == -1) { printf("No existe esa asociacion plato-ingrediente.\n"); return; }

    printf("Cantidad actual: %.2f\n", listaRelaciones[idx].cantidad_usada);
    listaRelaciones[idx].cantidad_usada = leerFloatPositivo("Nueva cantidad (> 0): ");
    printf("Cantidad actualizada correctamente.\n");
}

void eliminarIngredienteDePlato(void) {
    char codigoPlato[MAX_CODIGO], codigoIng[MAX_CODIGO];
    int idx;

    printf("\n--- Eliminar ingrediente de un plato ---\n");
    printf("Codigo del plato: ");      leerCadena(codigoPlato, MAX_CODIGO);
    printf("Codigo del ingrediente: "); leerCadena(codigoIng, MAX_CODIGO);

    idx = buscarIndiceRelacion(codigoPlato, codigoIng);
    if (idx == -1) { printf("No existe esa asociacion plato-ingrediente.\n"); return; }

    if (confirmar("Quitar este ingrediente del plato (el ingrediente NO se borra)?")) {
        listaRelaciones[idx].activo = 0;
        printf("Relacion eliminada correctamente.\n");
    } else {
        printf("Operacion cancelada.\n");
    }
}


float calcularCostoIngredientes(const char *codigo_plato) {
    int i;
    float total = 0.0f;
    for (i = 0; i < totalRelaciones; i++) {
        Ingrediente *ing;
        if (!listaRelaciones[i].activo) continue;
        if (strcmp(listaRelaciones[i].codigo_plato, codigo_plato) != 0) continue;
        ing = obtenerIngredientePorCodigo(listaRelaciones[i].codigo_ing);
        if (ing == NULL) continue;
        total += ing->costo_unitario * listaRelaciones[i].cantidad_usada;
    }
    return total;
}

float calcularCostoFinal(const char *codigo_plato) {
    float costoIng, impuesto, servicio, ganancia;
    Plato *p = obtenerPlatoPorCodigo(codigo_plato);
    if (p == NULL) return 0.0f;
    costoIng = calcularCostoIngredientes(codigo_plato);
    impuesto = costoIng * (p->impuesto_porcentaje / 100.0f);
    servicio = costoIng * (p->servicio_porcentaje / 100.0f);
    ganancia = costoIng * (p->ganancia_porcentaje / 100.0f);
    return costoIng + impuesto + servicio + ganancia;
}

void reporteDetalladoPlato(void) {
    char codigo[MAX_CODIGO];
    float costoIng, impuesto, servicio, ganancia, costoFinal;
    Plato *p;

    printf("\n--- Reporte detallado de un plato ---\n");
    printf("Codigo del plato: ");
    leerCadena(codigo, MAX_CODIGO);

    p = obtenerPlatoPorCodigo(codigo);
    if (p == NULL) { printf("No existe un plato con ese codigo.\n"); return; }

    costoIng   = calcularCostoIngredientes(codigo);
    impuesto   = costoIng * (p->impuesto_porcentaje / 100.0f);
    servicio   = costoIng * (p->servicio_porcentaje / 100.0f);
    ganancia   = costoIng * (p->ganancia_porcentaje / 100.0f);
    costoFinal = costoIng + impuesto + servicio + ganancia;

    printf("\n===========================================\n");
    printf(" Plato    : %s (%s)\n", p->nombre_plato, p->codigo_plato);
    printf(" Categoria: %s\n", p->categoria);
    printf("===========================================\n");
    printf(" Costo ingredientes :  %10.2f\n", costoIng);
    printf(" Impuesto  (%5.2f%%) :  %10.2f\n", p->impuesto_porcentaje, impuesto);
    printf(" Servicio  (%5.2f%%) :  %10.2f\n", p->servicio_porcentaje, servicio);
    printf(" Ganancia  (%5.2f%%) :  %10.2f\n", p->ganancia_porcentaje, ganancia);
    printf("-------------------------------------------\n");
    printf(" COSTO FINAL         :  %10.2f\n", costoFinal);
    printf("===========================================\n");
}


void reporteGeneralPlatos(void) {
    int i, mostrados = 0;
    printf("\n=== Reporte general de todos los platos ===\n");
    printf("%-10s %-22s %-12s %-12s %-12s\n",
           "CODIGO", "NOMBRE", "COSTO ING.", "COSTO FINAL", "MARGEN");
    printf("------------------------------------------------------------------------\n");
    for (i = 0; i < totalPlatos; i++) {
        float costoIng, costoFinal;
        if (!listaPlatos[i].activo) continue;
        costoIng   = calcularCostoIngredientes(listaPlatos[i].codigo_plato);
        costoFinal = calcularCostoFinal(listaPlatos[i].codigo_plato);
        printf("%-10s %-22s %-12.2f %-12.2f %-12.2f\n",
               listaPlatos[i].codigo_plato,
               listaPlatos[i].nombre_plato,
               costoIng, costoFinal, costoFinal - costoIng);
        mostrados++;
    }
    if (mostrados == 0) printf("(No hay platos registrados)\n");
}


void cargarIngredientes(void) {
    FILE *f = fopen(ARCHIVO_INGREDIENTES, "r");
    char linea[MAX_LINEA];
    int primeraLinea = 1;

    if (f == NULL) {
        printf("Aviso: no se encontro %s. Se creara al guardar.\n", ARCHIVO_INGREDIENTES);
        return;
    }
    while (fgets(linea, sizeof(linea), f) != NULL) {
        char *token;
        Ingrediente ing;
        if (primeraLinea) { primeraLinea = 0; continue; }
        linea[strcspn(linea, "\r\n")] = '\0';
        if (strlen(linea) == 0) continue;

        token = strtok(linea, ","); if (!token) continue;
        strncpy(ing.codigo_ing, token, MAX_CODIGO - 1); ing.codigo_ing[MAX_CODIGO-1] = '\0';

        token = strtok(NULL, ","); if (!token) continue;
        strncpy(ing.nombre_ing, token, MAX_NOMBRE - 1); ing.nombre_ing[MAX_NOMBRE-1] = '\0';

        token = strtok(NULL, ","); if (!token) continue;
        ing.costo_unitario = (float)atof(token);

        token = strtok(NULL, ","); if (!token) continue;
        strncpy(ing.unidad_medida, token, MAX_UNIDAD - 1); ing.unidad_medida[MAX_UNIDAD-1] = '\0';

        ing.activo = 1;
        if (totalIngredientes < MAX_INGREDIENTES)
            listaIngredientes[totalIngredientes++] = ing;
    }
    fclose(f);
    printf("Cargados %d ingrediente(s) desde %s\n", totalIngredientes, ARCHIVO_INGREDIENTES);
}

void cargarPlatos(void) {
    FILE *f = fopen(ARCHIVO_PLATOS, "r");
    char linea[MAX_LINEA];
    int primeraLinea = 1;

    if (f == NULL) {
        printf("Aviso: no se encontro %s. Se creara al guardar.\n", ARCHIVO_PLATOS);
        return;
    }
    while (fgets(linea, sizeof(linea), f) != NULL) {
        char *token;
        Plato p;
        if (primeraLinea) { primeraLinea = 0; continue; }
        linea[strcspn(linea, "\r\n")] = '\0';
        if (strlen(linea) == 0) continue;

        token = strtok(linea, ","); if (!token) continue;
        strncpy(p.codigo_plato, token, MAX_CODIGO - 1); p.codigo_plato[MAX_CODIGO-1] = '\0';

        token = strtok(NULL, ","); if (!token) continue;
        strncpy(p.nombre_plato, token, MAX_NOMBRE - 1); p.nombre_plato[MAX_NOMBRE-1] = '\0';

        token = strtok(NULL, ","); if (!token) continue;
        strncpy(p.categoria, token, MAX_CATEGORIA - 1); p.categoria[MAX_CATEGORIA-1] = '\0';

        token = strtok(NULL, ","); if (!token) continue;
        p.impuesto_porcentaje = (float)atof(token);

        token = strtok(NULL, ","); if (!token) continue;
        p.servicio_porcentaje = (float)atof(token);

        token = strtok(NULL, ","); if (!token) continue;
        p.ganancia_porcentaje = (float)atof(token);

        p.activo = 1;
        if (totalPlatos < MAX_PLATOS)
            listaPlatos[totalPlatos++] = p;
    }
    fclose(f);
    printf("Cargados %d plato(s) desde %s\n", totalPlatos, ARCHIVO_PLATOS);
}

void cargarRelaciones(void) {
    FILE *f = fopen(ARCHIVO_RELACIONES, "r");
    char linea[MAX_LINEA];
    int primeraLinea = 1;

    if (f == NULL) {
        printf("Aviso: no se encontro %s. Se creara al guardar.\n", ARCHIVO_RELACIONES);
        return;
    }
    while (fgets(linea, sizeof(linea), f) != NULL) {
        char *token;
        RelacionPlatoIngrediente r;
        if (primeraLinea) { primeraLinea = 0; continue; }
        linea[strcspn(linea, "\r\n")] = '\0';
        if (strlen(linea) == 0) continue;

        token = strtok(linea, ","); if (!token) continue;
        strncpy(r.codigo_plato, token, MAX_CODIGO - 1); r.codigo_plato[MAX_CODIGO-1] = '\0';

        token = strtok(NULL, ","); if (!token) continue;
        strncpy(r.codigo_ing, token, MAX_CODIGO - 1); r.codigo_ing[MAX_CODIGO-1] = '\0';

        token = strtok(NULL, ","); if (!token) continue;
        r.cantidad_usada = (float)atof(token);

        r.activo = 1;
        if (totalRelaciones < MAX_RELACIONES)
            listaRelaciones[totalRelaciones++] = r;
    }
    fclose(f);
    printf("Cargadas %d relacion(es) desde %s\n", totalRelaciones, ARCHIVO_RELACIONES);
}

void guardarIngredientes(void) {
    int i;
    FILE *f = fopen(ARCHIVO_INGREDIENTES, "w");
    if (f == NULL) { printf("ERROR: no se pudo escribir %s\n", ARCHIVO_INGREDIENTES); return; }
    fprintf(f, "codigo_ing,nombre_ing,costo_unitario,unidad_medida\n");
    for (i = 0; i < totalIngredientes; i++) {
        if (!listaIngredientes[i].activo) continue;
        fprintf(f, "%s,%s,%.2f,%s\n",
                listaIngredientes[i].codigo_ing,
                listaIngredientes[i].nombre_ing,
                listaIngredientes[i].costo_unitario,
                listaIngredientes[i].unidad_medida);
    }
    fclose(f);
}

void guardarPlatos(void) {
    int i;
    FILE *f = fopen(ARCHIVO_PLATOS, "w");
    if (f == NULL) { printf("ERROR: no se pudo escribir %s\n", ARCHIVO_PLATOS); return; }
    fprintf(f, "codigo_plato,nombre_plato,categoria,impuesto_porcentaje,servicio_porcentaje,ganancia_porcentaje\n");
    for (i = 0; i < totalPlatos; i++) {
        if (!listaPlatos[i].activo) continue;
        fprintf(f, "%s,%s,%s,%.2f,%.2f,%.2f\n",
                listaPlatos[i].codigo_plato,
                listaPlatos[i].nombre_plato,
                listaPlatos[i].categoria,
                listaPlatos[i].impuesto_porcentaje,
                listaPlatos[i].servicio_porcentaje,
                listaPlatos[i].ganancia_porcentaje);
    }
    fclose(f);
}

void guardarRelaciones(void) {
    int i;
    FILE *f = fopen(ARCHIVO_RELACIONES, "w");
    if (f == NULL) { printf("ERROR: no se pudo escribir %s\n", ARCHIVO_RELACIONES); return; }
    fprintf(f, "codigo_plato,codigo_ing,cantidad_usada\n");
    for (i = 0; i < totalRelaciones; i++) {
        if (!listaRelaciones[i].activo) continue;
        fprintf(f, "%s,%s,%.2f\n",
                listaRelaciones[i].codigo_plato,
                listaRelaciones[i].codigo_ing,
                listaRelaciones[i].cantidad_usada);
    }
    fclose(f);
}


void cargarTodosLosArchivos(void) {
    printf("\n--- Cargando datos ---\n");
    cargarIngredientes();
    cargarPlatos();
    cargarRelaciones();
    printf("----------------------\n");
}

void guardarTodosLosArchivos(void) {
    guardarIngredientes();
    guardarPlatos();
    guardarRelaciones();
    printf("\nCambios guardados correctamente en los 3 archivos .csv\n");
}

void menuIngredientes(void) {
    int opcion;
    do {
        printf("\n=== Gestion de ingredientes ===\n");
        printf("1. Registrar ingrediente\n");
        printf("2. Listar ingredientes\n");
        printf("3. Buscar ingrediente\n");
        printf("4. Actualizar ingrediente\n");
        printf("5. Eliminar ingrediente\n");
        printf("6. Volver al menu principal\n");
        opcion = leerOpcionMenu("Seleccione: ", 1, 6);
        switch (opcion) {
            case 1: registrarIngrediente(); break;
            case 2: listarIngredientes();   break;
            case 3: buscarIngrediente();    break;
            case 4: actualizarIngrediente(); break;
            case 5: eliminarIngrediente();  break;
        }
    } while (opcion != 6);
}

void menuPlatos(void) {
    int opcion;
    do {
        printf("\n=== Gestion de platos ===\n");
        printf("1. Registrar plato\n");
        printf("2. Listar platos\n");
        printf("3. Buscar plato\n");
        printf("4. Actualizar plato\n");
        printf("5. Eliminar plato\n");
        printf("6. Volver al menu principal\n");
        opcion = leerOpcionMenu("Seleccione: ", 1, 6);
        switch (opcion) {
            case 1: registrarPlato();   break;
            case 2: listarPlatos();     break;
            case 3: buscarPlato();      break;
            case 4: actualizarPlato();  break;
            case 5: eliminarPlato();    break;
        }
    } while (opcion != 6);
}

void menuRelaciones(void) {
    int opcion;
    do {
        printf("\n=== Gestion de ingredientes por plato ===\n");
        printf("1. Asociar ingrediente a un plato\n");
        printf("2. Listar ingredientes de un plato\n");
        printf("3. Actualizar cantidad usada\n");
        printf("4. Eliminar ingrediente de un plato\n");
        printf("5. Volver al menu principal\n");
        opcion = leerOpcionMenu("Seleccione: ", 1, 5);
        switch (opcion) {
            case 1: asociarIngredienteAPlato();   break;
            case 2: listarIngredientesDePlato();  break;
            case 3: actualizarCantidadUsada();    break;
            case 4: eliminarIngredienteDePlato(); break;
        }
    } while (opcion != 5);
}

void menuReportes(void) {
    int opcion;
    do {
        printf("\n=== Calculo y reportes ===\n");
        printf("1. Reporte detallado de un plato\n");
        printf("2. Reporte general de todos los platos\n");
        printf("3. Volver al menu principal\n");
        opcion = leerOpcionMenu("Seleccione: ", 1, 3);
        switch (opcion) {
            case 1: reporteDetalladoPlato();  break;
            case 2: reporteGeneralPlatos();   break;
        }
    } while (opcion != 3);
}

int main(void) {
    int opcion;

    printf("============================================\n");
    printf(" SISTEMA DE COSTOS DE PLATOS - RESTAURANTE \n");
    printf("============================================\n");


    cargarTodosLosArchivos();

    do {
        printf("\n========== MENU PRINCIPAL ==========\n");
        printf("1. Gestion de ingredientes\n");
        printf("2. Gestion de platos\n");
        printf("3. Gestion de ingredientes por plato\n");
        printf("4. Calculo y reportes\n");
        printf("5. Guardar cambios\n");
        printf("6. Salir\n");
        opcion = leerOpcionMenu("Seleccione: ", 1, 6);

        switch (opcion) {
            case 1: menuIngredientes(); break;
            case 2: menuPlatos();       break;
            case 3: menuRelaciones();   break;
            case 4: menuReportes();     break;
            case 5: guardarTodosLosArchivos(); break;
            case 6:
                if (confirmar("Guardar cambios antes de salir?"))
                    guardarTodosLosArchivos();
                printf("Hasta luego!\n");
                break;
        }
    } while (opcion != 6);

    return 0;
}