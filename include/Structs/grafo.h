#ifndef GRAFO_H
#define GRAFO_H
#include <stdbool.h>
#include "erroresGrales.h"


#define MAX_AREAS 20
#define LONG_NOMBRE_AREA 30

typedef enum{
    GRAFO_OK=1,
    GRAFO_LLENO=400,
    GRAFO_AREA_INVALIDA,
    GRAFO_ARISTA_DUPLICADA,
    GRAFO_SIN_RUTA
}errorGrafo;

typedef struct arista{
    int destino;
    int peso;
    struct arista* siguiente;
}arista;

typedef struct{
    int id;                       // = posición en el arreglo
    char nombre[LONG_NOMBRE_AREA];
    int idEspecialidad;           // 0 si no es consultorio de una especialidad
    arista* adyacentes;
}area;

typedef struct{
    area areas[MAX_AREAS];
    int cantidad;
}grafoHospital;

int iniciarGrafo(grafoHospital* g);
int agregarArea(grafoHospital* g, const char* nombre, int idEspecialidad, int* idArea);
int conectarAreas(grafoHospital* g, int a, int b, int peso);
int recorridoBFS(const grafoHospital* g, int origen, int orden[MAX_AREAS], int* n);
int recorridoDFS(const grafoHospital* g, int origen, int orden[MAX_AREAS], int* n);
/* Dijkstra: ruta[] con capacidad MAX_AREAS, incluye origen y destino */
int rutaMasCorta(const grafoHospital* g, int origen, int destino, int ruta[MAX_AREAS], int* longitud, int* distancia);
int buscarAreaPorEspecialidad(const grafoHospital* g, int idEspecialidad); // id del área o -1
void liberarGrafo(grafoHospital* g);

#endif
