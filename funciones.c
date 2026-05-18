#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "config.h"
#include "gestion.h"
#include "produccion.h"
//Validaciones
// Limpia el exceso de caracteres en el búfer de entrada (evita bucles infinitos)
void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Valida entradas de menú (enteros en un rango)
int leerEntero(int min, int max) {
    int num, status;
    while (1) {
        status = scanf("%d", &num);
        if (status == 1 && num >= min && num <= max) {
            limpiarBuffer();
            return num;
        }
        printf("Entrada invalida. Ingrese un numero entre %d y %d: ", min, max);
        limpiarBuffer();
    }
}

// Valida que los datos de producción sean números positivos (float)
float leerFloatPositivo() {
    float num;
    int status;
    while (1) {
        status = scanf("%f", &num);
        if (status == 1 && num >= 0) {
            limpiarBuffer();
            return num;
        }
        printf("Entrada invalida. Ingrese un valor numerico positivo: ");
        limpiarBuffer();
    }
}

//Tranformar todos los caracteres de una cadena en mayusculas
void estandarizarCadena(char *cadena) {
    while (*cadena) {
        *cadena = toupper((unsigned char)*cadena);
        cadena++;
    }
}

//Validad que una cadena tenga por lo menos una letra
int validarNombre(const char *cadena) {
    if (strlen(cadena) == 0) return 0;
    while (*cadena) {
        if (isalpha((unsigned char)*cadena)) return 1;
        cadena++;
    }
    return 0;
}

//gestion

void inicializarSistema(float datos[MAX_PROD][COLS_DATOS]){
    for (int i=0; i< MAX_PROD;i++){
        datos[i][COL_DEMANDA]=VACIO;
    }
}

void ingresarProducto (char nombres[MAX_PROD][MAX_NOMBRE], float datos[MAX_PROD][COLS_DATOS]){
    for (int i=0; i< MAX_PROD;i++){
        if (datos[i][COL_DEMANDA]==VACIO){
            char nombreTemp[MAX_NOMBRE];
            printf("\n---Ingreso de Producto %d ---\n",i+1);
            do{
                printf("Nombre del Producto:");
                scanf(" %49[^\n]", nombreTemp);
                limpiarBuffer();
                if(!validarNombre(nombreTemp)) printf("Error: Nombre invalido.\n");
            }while(!validarNombre(nombreTemp));
            estandarizarCadena(nombreTemp);
            strcpy(nombres[i], nombreTemp);
            
            printf("Cantidad demandada(unidades): ");
            datos[i][COL_DEMANDA] = leerFloatPositivo();
            
            printf("Tiempo de fabricacion unitario(s): ");
            datos[i][COL_TIEMPO] = leerFloatPositivo();
            
            printf("Recursos requeridos unitario($): ");
            datos[i][COL_RECURSOS] = leerFloatPositivo();
            
            printf("Producto registrado con exito.\n");
            return;
        }
    }
    printf("\nError: Sin espacio disponible.\n");
}

int buscarProducto(char nombres[MAX_PROD][MAX_NOMBRE],float datos[MAX_PROD][COLS_DATOS],const char *nombreBuscado){
    char temp[MAX_NOMBRE];
    strcpy(temp, nombreBuscado);
    estandarizarCadena(temp);
    
    for (int i=0;i<MAX_PROD;i++){
        if (datos[i][COL_DEMANDA] != VACIO && strcmp(nombres[i],temp)==0){
            return i;
        }
    }
    return -1;
}

void editarProducto(char nombres[MAX_PROD][MAX_NOMBRE], float datos[MAX_PROD][COLS_DATOS]){
    char nombreBusq[MAX_NOMBRE];
    printf ("\nIngrese el nombre del producto a editar:");
    scanf(" %49[^\n]",nombreBusq);
    limpiarBuffer();
    int idx=buscarProducto(nombres,datos,nombreBusq);
    if (idx != -1){
        printf("Editando: %s. Ingrese nuevos datos.\n", nombres[idx]);
         do{
            printf("Nuevo nombre: ");
            scanf(" %49[^\n]", nombreBusq);
            limpiarBuffer();
            if(!validarNombre(nombreBusq)) printf("Error: Nombre invalido.\n");
            }while(!validarNombre(nombreBusq));
        estandarizarCadena(nombreBusq);
        strcpy(nombres[idx], nombreBusq);
        printf("Nueva demanda(unidades): ");
        datos[idx][COL_DEMANDA] = leerFloatPositivo();
        printf("Nuevo tiempo(s): ");
        datos[idx][COL_TIEMPO] = leerFloatPositivo();
        printf("Nuevos recursos($): ");
        datos[idx][COL_RECURSOS] = leerFloatPositivo();
    }else{
        printf("No se encontro el producto.\n");
    }
}

void eliminarProducto(char nombres[MAX_PROD][MAX_NOMBRE],float datos[MAX_PROD][COLS_DATOS]){
    char nombreBusq[MAX_NOMBRE];
    printf("\nNombre del producto a eliminar:");
    scanf(" %49[^\n]", nombreBusq);
    limpiarBuffer();
    
    int idx = buscarProducto(nombres, datos, nombreBusq);
    if (idx != -1) {
        datos[idx][COL_DEMANDA] = VACIO;
        printf("Producto eliminado.\n");
    } else {
        printf("No encontrado.\n");
    }
}

void mostrarInventario(char nombres[MAX_PROD][MAX_NOMBRE], float datos[MAX_PROD][COLS_DATOS]) {
    printf("\n--- INVENTARIO ---\n");
    for (int i = 0; i < MAX_PROD; i++) {
        if (datos[i][COL_DEMANDA] != VACIO) {
            printf("-Nombre: %-15s | Demanda(unidades): %6.2f | Tiempo de produccion(s): %6.2f | Recursos necesarios($): %6.2f\n", 
                   nombres[i], datos[i][COL_DEMANDA], datos[i][COL_TIEMPO], datos[i][COL_RECURSOS]);
        }
    }
}

//produccion
void calcularTotales(float datos[MAX_PROD][COLS_DATOS],float *tiempoTotal, float *recursosTotales){
    *tiempoTotal=0; *recursosTotales=0;
    for (int i=0;i<MAX_PROD;i++){
        if (datos[i][COL_DEMANDA]!=VACIO){
            *tiempoTotal +=(datos[i][COL_DEMANDA] * datos[i][COL_TIEMPO]);
            *recursosTotales += (datos[i][COL_DEMANDA] * datos[i][COL_RECURSOS]);
        }
    }
}

void evaluarViabilidad(float tiempoTotal,float recursosTotales, float limiteTiempo, float limiteRecursos){
    printf ("\n---EVALUACION---\n");
    printf("Tiempo(s): %8.2f / %8.2f\n",tiempoTotal,limiteTiempo);
    printf("Recursos($): %8.2f / %8.2f\n", recursosTotales, limiteRecursos);
    if (tiempoTotal <= limiteTiempo && recursosTotales <= limiteRecursos)
        printf(">> STATUS: VIABLE\n");
    else
        printf(">> STATUS: NO VIABLE\n");
}
