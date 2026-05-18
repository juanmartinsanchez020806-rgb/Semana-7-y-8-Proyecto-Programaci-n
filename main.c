#include <stdio.h>
#include "config.h"
#include "gestion.h"
#include "produccion.h"

int main()
{
    char matrizNombres[MAX_PROD][MAX_NOMBRE];
    float matrizDatos[MAX_PROD][COLS_DATOS];
    float limT,limR;
    int opcion;
    
    inicializarSistema(matrizDatos);
    
    printf("---Configuracion de planta---\n");
    printf("Limite de Tiempo(segundos): ");
    limT=leerFloatPositivo();
    printf("Limite de Recursos($): ");
    limR=leerFloatPositivo();
    
    do {
        printf("\n1.Ingresar datos \n2.Editar productos\n3.Eliminar productos\n4.Listar productos\n5.Evaluar Viabilidad\n6.Salir del programa\n");
        printf ("Opcion: ");
        opcion = leerEntero(1,6);
        switch (opcion){
            case 1: ingresarProducto(matrizNombres,matrizDatos);break;
            case 2: editarProducto(matrizNombres, matrizDatos); break;
            case 3: eliminarProducto(matrizNombres, matrizDatos); break;
            case 4: mostrarInventario(matrizNombres, matrizDatos); break;
            case 5: {
                float tReq,rReq;
                calcularTotales(matrizDatos,&tReq,&rReq);
                evaluarViabilidad(tReq,rReq,limT,limR);
                break;
            }
        }
    } while (opcion !=6);
    
    return 0;
}