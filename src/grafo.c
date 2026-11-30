#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "grafo.h"
#include "validaciones.h"

static bool areaValida(const grafoHospital* g, int id){
    return g!=NULL && id>=0 && id<g->cantidad;
}

int iniciarGrafo(grafoHospital* g){
    if(g==NULL){return GRAFO_AREA_INVALIDA;}
    g->cantidad=0;
    return GRAFO_OK;
}

int agregarArea(grafoHospital* g, const char* nombre, int idEspecialidad, int* idArea){
    if(g==NULL){return GRAFO_AREA_INVALIDA;}
    if(g->cantidad>=MAX_AREAS){return GRAFO_LLENO;}
    if(validaStrings(nombre)!=1||strlen(nombre)>=LONG_NOMBRE_AREA||idEspecialidad<0){
        return GRAFO_AREA_INVALIDA;
    }
    area* a=&g->areas[g->cantidad];
    a->id=g->cantidad;
    strcpy(a->nombre,nombre);
    a->idEspecialidad=idEspecialidad;
    a->adyacentes=NULL;
    if(idArea!=NULL){*idArea=a->id;}
    g->cantidad++;
    return GRAFO_OK;
}

static int agregarArista(area* a, int destino, int peso){
    for(arista* e=a->adyacentes;e!=NULL;e=e->siguiente){
        if(e->destino==destino){return GRAFO_ARISTA_DUPLICADA;}
    }
    arista* nueva=malloc(sizeof(arista));
    if(nueva==NULL){return ERROR_MEMORIA;}
    nueva->destino=destino;
    nueva->peso=peso;
    nueva->siguiente=a->adyacentes;
    a->adyacentes=nueva;
    return GRAFO_OK;
}

int conectarAreas(grafoHospital* g, int a, int b, int peso){
    if(!areaValida(g,a)||!areaValida(g,b)||a==b||peso<=0){return GRAFO_AREA_INVALIDA;}
    int r=agregarArista(&g->areas[a],b,peso);
    if(r!=GRAFO_OK){return r;}
    r=agregarArista(&g->areas[b],a,peso);
    if(r!=GRAFO_OK){ // deshacer la primera mitad
        arista* e=g->areas[a].adyacentes;
        g->areas[a].adyacentes=e->siguiente;
        free(e);
        return r;
    }
    return GRAFO_OK;
}

int recorridoBFS(const grafoHospital* g, int origen, int orden[MAX_AREAS], int* n){
    if(!areaValida(g,origen)){return GRAFO_AREA_INVALIDA;}
    bool visitado[MAX_AREAS]={false};
    int cola[MAX_AREAS], ini=0, fin=0;
    *n=0;
    visitado[origen]=true;
    cola[fin++]=origen;
    while(ini<fin){
        int actual=cola[ini++];
        orden[(*n)++]=actual;
        for(arista* e=g->areas[actual].adyacentes;e!=NULL;e=e->siguiente){
            if(!visitado[e->destino]){
                visitado[e->destino]=true;
                cola[fin++]=e->destino;
            }
        }
    }
    return GRAFO_OK;
}

static void dfsRec(const grafoHospital* g, int v, bool visitado[], int orden[], int* n){
    visitado[v]=true;
    orden[(*n)++]=v;
    for(arista* e=g->areas[v].adyacentes;e!=NULL;e=e->siguiente){
        if(!visitado[e->destino]){dfsRec(g,e->destino,visitado,orden,n);}
    }
}

int recorridoDFS(const grafoHospital* g, int origen, int orden[MAX_AREAS], int* n){
    if(!areaValida(g,origen)){return GRAFO_AREA_INVALIDA;}
    bool visitado[MAX_AREAS]={false};
    *n=0;
    dfsRec(g,origen,visitado,orden,n);
    return GRAFO_OK;
}

int rutaMasCorta(const grafoHospital* g, int origen, int destino, int ruta[MAX_AREAS], int* longitud, int* distancia){
    if(!areaValida(g,origen)||!areaValida(g,destino)){return GRAFO_AREA_INVALIDA;}
    int dist[MAX_AREAS], previo[MAX_AREAS];
    bool listo[MAX_AREAS]={false};
    for(int i=0;i<g->cantidad;i++){dist[i]=INT_MAX;previo[i]=-1;}
    dist[origen]=0;

    for(int k=0;k<g->cantidad;k++){
        int u=-1;
        for(int i=0;i<g->cantidad;i++){
            if(!listo[i]&&dist[i]!=INT_MAX&&(u==-1||dist[i]<dist[u])){u=i;}
        }
        if(u==-1){break;}
        listo[u]=true;
        for(arista* e=g->areas[u].adyacentes;e!=NULL;e=e->siguiente){
            if(dist[u]+e->peso<dist[e->destino]){
                dist[e->destino]=dist[u]+e->peso;
                previo[e->destino]=u;
            }
        }
    }
    if(dist[destino]==INT_MAX){return GRAFO_SIN_RUTA;}

    int tmp[MAX_AREAS], t=0;
    for(int v=destino;v!=-1;v=previo[v]){tmp[t++]=v;}
    *longitud=t;
    for(int i=0;i<t;i++){ruta[i]=tmp[t-1-i];}
    if(distancia!=NULL){*distancia=dist[destino];}
    return GRAFO_OK;
}

int buscarAreaPorEspecialidad(const grafoHospital* g, int idEspecialidad){
    if(g==NULL||idEspecialidad<=0){return -1;}
    for(int i=0;i<g->cantidad;i++){
        if(g->areas[i].idEspecialidad==idEspecialidad){return i;}
    }
    return -1;
}

void liberarGrafo(grafoHospital* g){
    if(g==NULL){return;}
    for(int i=0;i<g->cantidad;i++){
        arista* e=g->areas[i].adyacentes;
        while(e!=NULL){
            arista* sig=e->siguiente;
            free(e);
            e=sig;
        }
        g->areas[i].adyacentes=NULL;
    }
    g->cantidad=0;
}
