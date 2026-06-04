#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "funciones.h"
#include "validaciones.h"

void inicializarSistema(float datos[MAX_PROD][COLS_DATOS]){
    for (int i=0; i< MAX_PROD; i++){
        datos[i][COL_DEMANDA]=VACIO;
    }
}

void ingresarProducto (char nombres[MAX_PROD][MAX_NOMBRE], float datos[MAX_PROD][COLS_DATOS]){
    for (int i=0; i< MAX_PROD; i++){
        if (datos[i][COL_DEMANDA] == VACIO){
            char nombreTemp[MAX_NOMBRE];
            printf("\n--- Ingreso de Producto %d ---\n", i+1);
            
            leerNombreNumValido("Nombre del Producto: ", nombreTemp, MAX_NOMBRE, 1);
            estandarizarCadena(nombreTemp);
            strcpy(nombres[i], nombreTemp);
            
            leerFloatValido("Cantidad demandada(unidades): ", 0.0, 9999999.0, &datos[i][COL_DEMANDA]);
            leerFloatValido("Tiempo de fabricacion unitario(s): ", 0.0, 9999999.0, &datos[i][COL_TIEMPO]);
            leerFloatValido("Recursos requeridos unitario($): ", 0.0, 9999999.0, &datos[i][COL_RECURSOS]);
            
            printf("Producto registrado con exito.\n");
            return;
        }
    }
    printf("\nError: Sin espacio disponible.\n");
}

int buscarProducto(char nombres[MAX_PROD][MAX_NOMBRE], float datos[MAX_PROD][COLS_DATOS], const char *nombreBuscado){
    char temp[MAX_NOMBRE];
    strcpy(temp, nombreBuscado);
    estandarizarCadena(temp);
    
    for (int i=0; i<MAX_PROD; i++){
        if (datos[i][COL_DEMANDA] != VACIO && strcmp(nombres[i], temp) == 0){
            return i;
        }
    }
    return -1;
}

void editarProducto(char nombres[MAX_PROD][MAX_NOMBRE], float datos[MAX_PROD][COLS_DATOS]){
    char nombreBusq[MAX_NOMBRE];
    
    leerNombreNumValido("\nIngrese el nombre del producto a editar: ", nombreBusq, MAX_NOMBRE, 1);
    
    int idx = buscarProducto(nombres, datos, nombreBusq);
    
    if (idx != -1){
        printf("Editando: %s. Ingrese nuevos datos.\n", nombres[idx]);
        
        leerNombreNumValido("Nuevo nombre: ", nombreBusq, MAX_NOMBRE, 1);
        estandarizarCadena(nombreBusq);
        strcpy(nombres[idx], nombreBusq);
        
        leerFloatValido("Nueva demanda(unidades): ", 0.0, 9999999.0, &datos[idx][COL_DEMANDA]);
        leerFloatValido("Nuevo tiempo(s): ", 0.0, 9999999.0, &datos[idx][COL_TIEMPO]);
        leerFloatValido("Nuevos recursos($): ", 0.0, 9999999.0, &datos[idx][COL_RECURSOS]);
        
        printf("Producto actualizado con exito.\n");
    } else {
        printf("No se encontro el producto.\n");
    }
}

void eliminarProducto(char nombres[MAX_PROD][MAX_NOMBRE], float datos[MAX_PROD][COLS_DATOS]){
    char nombreBusq[MAX_NOMBRE];
    
    leerNombreNumValido("\nNombre del producto a eliminar: ", nombreBusq, MAX_NOMBRE, 1);
    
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

void calcularTotales(float datos[MAX_PROD][COLS_DATOS], float *tiempoTotal, float *recursosTotales){
    *tiempoTotal = 0; 
    *recursosTotales = 0;
    
    for (int i=0; i<MAX_PROD; i++){
        if (datos[i][COL_DEMANDA] != VACIO){
            *tiempoTotal += (datos[i][COL_DEMANDA] * datos[i][COL_TIEMPO]);
            *recursosTotales += (datos[i][COL_DEMANDA] * datos[i][COL_RECURSOS]);
        }
    }
}

void evaluarViabilidad(float tiempoTotal, float recursosTotales, float limiteTiempo, float limiteRecursos){
    printf("\n--- EVALUACION ---\n");
    printf("Tiempo(s): %8.2f / %8.2f\n", tiempoTotal, limiteTiempo);
    printf("Recursos($): %8.2f / %8.2f\n", recursosTotales, limiteRecursos);
    
    if (tiempoTotal <= limiteTiempo && recursosTotales <= limiteRecursos)
        printf(">> STATUS: VIABLE\n");
    else
        printf(">> STATUS: NO VIABLE\n");
}