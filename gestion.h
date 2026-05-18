#ifndef GESTION_H
#define GESTION_H

#include "config.h"
#include <string.h>
#include <ctype.h>

// validaciones
void limpiarBuffer();
int leerEntero(int min, int max);
float leerFloatPositivo();
void estandarizarCadenas(char *cadena);
int validarNombre(const char *cadena);

//GESTION
void inicializarSistema(float datos[MAX_PROD][COLS_DATOS]);
void ingresarProducto(char nombres[MAX_PROD][MAX_NOMBRE], float datos[MAX_PROD][COLS_DATOS]);
int buscarProducto(char nombres[MAX_PROD][MAX_NOMBRE], float datos[MAX_PROD][COLS_DATOS], const char *nombreBuscado);
void editarProducto(char nombres[MAX_PROD][MAX_NOMBRE], float datos[MAX_PROD][COLS_DATOS]);
void eliminarProducto(char nombres[MAX_PROD][MAX_NOMBRE], float datos[MAX_PROD][COLS_DATOS]);
void mostrarInventario(char nombres[MAX_PROD][MAX_NOMBRE], float datos[MAX_PROD][COLS_DATOS]);

#endif