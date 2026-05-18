#ifndef PRODUCCION_H
#define PRODUCCION_H

#include "config.h"

void calcularTotales(float datos[MAX_PROD][COLS_DATOS], float *tiempoTotal, float *recursosTotales);
void evaluarViabilidad(float tiempoTotal, float recursosTotales, float limiteTiempo, float limiteRecursos);

#endif