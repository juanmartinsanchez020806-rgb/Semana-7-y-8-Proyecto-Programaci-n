#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <string.h>
#include <ctype.h>

#define MAX_PROD 5 //num de productos
#define MAX_NOMBRE 50 //max largo del nombre
#define COLS_DATOS 3 //columnas de datos
//que columna es asignada a cada dato
#define COL_DEMANDA 0
#define COL_TIEMPO 1 
#define COL_RECURSOS 2 
//mostrar que un espacio esta vacio
#define VACIO -1.0 

//PRODUCCION

void calcularTotales(float datos[MAX_PROD][COLS_DATOS], float *tiempoTotal, float *recursosTotales);
void evaluarViabilidad(float tiempoTotal, float recursosTotales, float limiteTiempo, float limiteRecursos);

//GESTION
void inicializarSistema(float datos[MAX_PROD][COLS_DATOS]);
void ingresarProducto(char nombres[MAX_PROD][MAX_NOMBRE], float datos[MAX_PROD][COLS_DATOS]);
int buscarProducto(char nombres[MAX_PROD][MAX_NOMBRE], float datos[MAX_PROD][COLS_DATOS], const char *nombreBuscado);
void editarProducto(char nombres[MAX_PROD][MAX_NOMBRE], float datos[MAX_PROD][COLS_DATOS]);
void eliminarProducto(char nombres[MAX_PROD][MAX_NOMBRE], float datos[MAX_PROD][COLS_DATOS]);
void mostrarInventario(char nombres[MAX_PROD][MAX_NOMBRE], float datos[MAX_PROD][COLS_DATOS]);

#endif