
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define TAM 40
#define F_VEHICULOS "vehiculos.txt"
#define F_CLIENTES  "clientes.txt"
#define F_VENTAS    "ventas.txt"

typedef struct {
    int id;
    char tipo[TAM], marca[TAM], modelo[TAM], estado[TAM]; /* estado: nuevo/usado */
    int anio;
    float precio;
    int vendido;                                          /* 0 = disponible */
} Vehiculo;

typedef struct {
    Vehiculo *datos;          /* arreglo dinamico */
    int total, capacidad;
} Inventario;

typedef struct {              /* "" o 0 significa "cualquiera" */
    char tipo[TAM], marca[TAM], estado[TAM];
    float presupuesto;
} Filtro;

void leerTexto(const char *msg, char *dest);
int leerEntero(const char *msg, int min, int max);
float leerDecimal(const char *msg, float min);

void cargarInventario(Inventario *inv);
int guardarInventario(const Inventario *inv);
void agregarVehiculo(Inventario *inv);
void listarInventario(const Inventario *inv);
int buscar(const Inventario *inv, const Filtro *f);
Vehiculo *porId(const Inventario *inv, int id);
void modificarPrecio(Inventario *inv);

void atenderCliente(Inventario *inv);
void verArchivo(const char *nombre, const char *encabezado);

/* Prototipos arriba, implementacion abajo */

/* Lee una linea; quita el salto y los ';' (separador de los archivos) */
static void leerLinea(char *buf, int n) {
    if (!fgets(buf, n, stdin)) exit(0);
    if (!strchr(buf, '\n')) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
    buf[strcspn(buf, "\r\n")] = '\0';
    for (char *p = buf; *p; p++)
        if (*p == ';') *p = ' ';
}

void leerTexto(const char *msg, char *dest) {
    printf("%s", msg);
    leerLinea(dest, TAM);
}

int leerEntero(const char *msg, int min, int max) {
    char buf[TAM], extra;
    int v;
    for (;;) {
        leerTexto(msg, buf);
        if (sscanf(buf, "%d %c", &v, &extra) == 1 && v >= min && v <= max) return v;
        printf("  Valor no valido.\n");
    }
}

float leerDecimal(const char *msg, float min) {
    char buf[TAM], extra;
    float v;
    for (;;) {
        leerTexto(msg, buf);
        if (sscanf(buf, "%f %c", &v, &extra) == 1 && v >= min) return v;
        printf("  Valor no valido (escriba sin separador de miles, ej: 14000).\n");
    }
}

static void insertar(Inventario *inv, Vehiculo v) {
    if (inv->total == inv->capacidad) {
        int nueva = inv->capacidad ? inv->capacidad * 2 : 8;
        Vehiculo *tmp = realloc(inv->datos, nueva * sizeof(Vehiculo));
        if (!tmp) { printf("Sin memoria.\n"); exit(1); }
        inv->datos = tmp;
        inv->capacidad = nueva;
    }
    inv->datos[inv->total++] = v;
}

int guardarInventario(const Inventario *inv) {
    FILE *f = fopen(F_VEHICULOS, "w");
    if (!f) { printf("ERROR: no se pudo guardar el inventario.\n"); return 0; }
    for (int i = 0; i < inv->total; i++) {
        const Vehiculo *v = &inv->datos[i];
        fprintf(f, "%d;%s;%s;%s;%s;%d;%.2f;%d\n", v->id, v->tipo, v->marca,
                v->modelo, v->estado, v->anio, v->precio, v->vendido);
    }
    return fclose(f) == 0;
}

/* Datos de ejemplo para la primera ejecucion */
static void datosIniciales(Inventario *inv) {
    Vehiculo base[] = {
        {1, "camioneta", "Chevrolet", "LUV D-Max", "usado", 2012, 13500, 0},
        {2, "camioneta", "Chevrolet", "LUV 2.2",   "usado", 2005,  9800, 0},
        {3, "camioneta", "Chevrolet", "D-Max",     "usado", 2018, 21000, 0},
        {4, "camioneta", "Chevrolet", "D-Max",     "nuevo", 2026, 32000, 0},
        {5, "camioneta", "Toyota",    "Hilux",     "usado", 2010, 13900, 0},
        {6, "sedan",     "Chevrolet", "Aveo",      "usado", 2015,  9000, 0},
        {7, "suv",       "Kia",       "Sportage",  "nuevo", 2026, 28000, 0}
    };
    for (int i = 0; i < (int)(sizeof base / sizeof base[0]); i++)
        insertar(inv, base[i]);
    guardarInventario(inv);
}

void cargarInventario(Inventario *inv) {
    FILE *f = fopen(F_VEHICULOS, "r");
    if (!f) { datosIniciales(inv); return; }
    Vehiculo v;
    while (fscanf(f, " %d;%39[^;];%39[^;];%39[^;];%39[^;];%d;%f;%d", &v.id, v.tipo,
                  v.marca, v.modelo, v.estado, &v.anio, &v.precio, &v.vendido) == 8)
        insertar(inv, v);
    fclose(f);
}

static void encabezado(void) {
    printf("\n%-4s %-10s %-10s %-11s %-6s %-5s %10s\n",
           "ID", "TIPO", "MARCA", "MODELO", "ESTADO", "ANIO", "PRECIO");
}

static void fila(const Vehiculo *v) {
    printf("%-4d %-10s %-10s %-11s %-6s %-5d %10.2f%s\n", v->id, v->tipo, v->marca,
           v->modelo, v->estado, v->anio, v->precio, v->vendido ? "  VENDIDO" : "");
}

void listarInventario(const Inventario *inv) {
    encabezado();
    for (int i = 0; i < inv->total; i++) fila(&inv->datos[i]);
}

/* Comparacion sin distinguir mayusculas; filtro vacio acepta todo */
static int coincide(const char *filtro, const char *valor) {
    if (!*filtro) return 1;
    while (*filtro && tolower((unsigned char)*filtro) == tolower((unsigned char)*valor))
        filtro++, valor++;
    return !*filtro && !*valor;
}

int buscar(const Inventario *inv, const Filtro *fl) {
    int n = 0;
    encabezado();
    for (int i = 0; i < inv->total; i++) {
        const Vehiculo *v = &inv->datos[i];
        if (!v->vendido && coincide(fl->tipo, v->tipo) && coincide(fl->marca, v->marca)
            && coincide(fl->estado, v->estado)
            && (fl->presupuesto <= 0 || v->precio <= fl->presupuesto)) {
            fila(v);
            n++;
        }
    }
    if (!n) printf("(sin resultados)\n");
    return n;
}

Vehiculo *porId(const Inventario *inv, int id) {
    for (int i = 0; i < inv->total; i++)
        if (inv->datos[i].id == id) return &inv->datos[i];
    return NULL;
}

void agregarVehiculo(Inventario *inv) {
    Vehiculo v = {0};
    for (int i = 0; i < inv->total; i++)
        if (inv->datos[i].id > v.id) v.id = inv->datos[i].id;
    v.id++;
    do leerTexto("Tipo (camioneta/sedan/suv): ", v.tipo); while (!*v.tipo);
    do leerTexto("Marca: ", v.marca); while (!*v.marca);
    do leerTexto("Modelo: ", v.modelo); while (!*v.modelo);
    strcpy(v.estado, leerEntero("Estado (1=nuevo, 2=usado): ", 1, 2) == 1 ? "nuevo" : "usado");
    v.anio = leerEntero("Anio: ", 1950, 2027);
    v.precio = leerDecimal("Precio: ", 1);
    insertar(inv, v);
    if (guardarInventario(inv)) printf("Vehiculo registrado con ID %d.\n", v.id);
}

void modificarPrecio(Inventario *inv) {
    listarInventario(inv);
    Vehiculo *v = porId(inv, leerEntero("ID a modificar (0 cancela): ", 0, 1000000));
    if (!v || v->vendido) { printf("No se modifico nada.\n"); return; }
    v->precio = leerDecimal("Nuevo precio: ", 1);
    if (guardarInventario(inv)) printf("Precio actualizado.\n");
}

void atenderCliente(Inventario *inv) {
    char nombre[TAM], fecha[11];
    Filtro f;

    do leerTexto("Nombre del cliente: ", nombre); while (!*nombre);
    int edad = leerEntero("Edad: ", 18, 110);
    printf("Preferencias (Enter = cualquiera)\n");
    leerTexto("Tipo: ", f.tipo);
    leerTexto("Marca: ", f.marca);
    leerTexto("Estado (nuevo/usado): ", f.estado);

    printf("\n--- Modelos disponibles segun preferencias ---");
    f.presupuesto = 0;
    buscar(inv, &f);

    f.presupuesto = leerDecimal("\nPresupuesto del cliente (0 = sin limite): ", 0);

    /* Se persiste el requerimiento del cliente, compre o no */
    FILE *fc = fopen(F_CLIENTES, "a");
    if (fc) {
        fprintf(fc, "%s;%d;%s;%s;%s;%.2f\n", nombre, edad, f.tipo, f.marca,
                f.estado, f.presupuesto);
        fclose(fc);
    } else printf("ERROR: no se pudo guardar el cliente.\n");

    printf("\n--- Opciones dentro del presupuesto ---");
    if (!buscar(inv, &f)) {
        if (!*f.marca) return;
        printf("\n--- Alternativas de otras marcas ---");
        f.marca[0] = '\0';
        if (!buscar(inv, &f)) return;
    }

    Vehiculo *v;
    for (;;) {
        int id = leerEntero("\nID que desea comprar (0 = no compra): ", 0, 1000000);
        if (id == 0) return;
        v = porId(inv, id);
        if (v && !v->vendido && (f.presupuesto <= 0 || v->precio <= f.presupuesto)) break;
        printf("Ese vehiculo no existe, ya se vendio o supera el presupuesto.\n");
    }
    if (leerEntero("Confirmar venta (1=si, 0=no): ", 0, 1) == 0) return;

    FILE *fv = fopen(F_VENTAS, "a");
    if (!fv) { printf("ERROR: no se pudo registrar la venta.\n"); return; }
    time_t t = time(NULL);
    strftime(fecha, sizeof fecha, "%Y-%m-%d", localtime(&t));
    fprintf(fv, "%s;%s;%d;%d;%s %s;%.2f\n", fecha, nombre, edad, v->id,
            v->marca, v->modelo, v->precio);
    fclose(fv);

    v->vendido = 1;
    if (guardarInventario(inv))
        printf("Venta registrada: %s compro %s %s por $%.2f\n",
               nombre, v->marca, v->modelo, v->precio);
}

void verArchivo(const char *nombre, const char *encabezado) {
    char linea[256];
    FILE *f = fopen(nombre, "r");
    if (!f) { printf("Aun no hay registros.\n"); return; }
    printf("\n%s\n", encabezado);
    while (fgets(linea, sizeof linea, f)) printf("%s", linea);
    fclose(f);
}

int main(void) {
    Inventario inv = {NULL, 0, 0};
    int op;
    cargarInventario(&inv);
    do {
        printf("\n===== CONCESIONARIA RUEDAS DE ORO =====\n"
               "1. Atender cliente (buscar y vender)\n"
               "2. Ver inventario\n"
               "3. Agregar vehiculo\n"
               "4. Modificar precio\n"
               "5. Ver ventas\n"
               "6. Ver clientes y requerimientos\n"
               "0. Salir\n");
        op = leerEntero("Opcion: ", 0, 6);
        switch (op) {
            case 1: atenderCliente(&inv); break;
            case 2: listarInventario(&inv); break;
            case 3: agregarVehiculo(&inv); break;
            case 4: modificarPrecio(&inv); break;
            case 5: verArchivo(F_VENTAS, "fecha;cliente;edad;id;vehiculo;precio"); break;
            case 6: verArchivo(F_CLIENTES, "nombre;edad;tipo;marca;estado;presupuesto"); break;
        }
    } while (op != 0);
    free(inv.datos);
    return 0;
}
