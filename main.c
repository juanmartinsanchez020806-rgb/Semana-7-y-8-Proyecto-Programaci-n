#include <stdio.h>
#include "funciones.h"
#include "validaciones.h" 

int main()
{
    char matrizNombres[MAX_PROD][MAX_NOMBRE];
    float matrizDatos[MAX_PROD][COLS_DATOS];
    float limT, limR;
    int opcion;
    
    inicializarSistema(matrizDatos);
    
    printf("--- Configuracion de planta ---\n");
    leerFloatValido("Limite de Tiempo(segundos): ", 0.0, 9999999.0, &limT);
    leerFloatValido("Limite de Recursos($): ", 0.0, 9999999.0, &limR);
    
    do {
        printf("\n--- MENU PRINCIPAL ---\n");
        printf("1. Ingresar datos\n");
        printf("2. Editar productos\n");
        printf("3. Eliminar productos\n");
        printf("4. Listar productos\n");
        printf("5. Evaluar Viabilidad\n");
        printf("6. Salir del programa\n");
        leerEnteroValido("Opcion: ", 1, 6, &opcion);
        
        switch (opcion){
            case 1: 
                ingresarProducto(matrizNombres, matrizDatos); 
                break;
            case 2: 
                editarProducto(matrizNombres, matrizDatos); 
                break;
            case 3: 
                eliminarProducto(matrizNombres, matrizDatos); 
                break;
            case 4: 
                mostrarInventario(matrizNombres, matrizDatos); 
                break;
            case 5: {
                float tReq, rReq;
                calcularTotales(matrizDatos, &tReq, &rReq);
                evaluarViabilidad(tReq, rReq, limT, limR);
                break;
            }
            case 6:
                printf("Saliendo del sistema...\n");
                break;
        }
    } while (opcion != 6);
    
    return 0;
}