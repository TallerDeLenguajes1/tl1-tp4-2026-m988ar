#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 150

typedef struct Tarea{
int TareaID;//Numérico autoincremental comenzando en 1000
char *Descripcion; //
int Duracion; // entre 10 – 100
} Tarea;
typedef struct Nodo{
Tarea T;
struct Nodo *Siguiente;
} Nodo;

Nodo * crearNodo(int i);
int main(){
    srand(time(NULL));
    int i, j;
    j = 0;
    Nodo* tareasPendientes = NULL;

    printf("\nCreando tarea pendiente\n");
    do
    {
        Nodo * nuevo = crearNodo(j);
        nuevo->Siguiente = tareasPendientes;
        tareasPendientes = nuevo;
        j++;
        printf("\nDesea crear otra tarea?\n1)Si\n2)No\n");
        scanf("%d", &i);
        while(getchar() != '\n');
    } while (i != 2);
    return 0;
}

Nodo * crearNodo(int i){
    char buff[MAX];
    Nodo* nuevoNodo = (Nodo *)malloc(sizeof(Nodo));
    nuevoNodo->Siguiente = NULL;
    nuevoNodo->T.TareaID = 1000 + i;
    printf("Ingrese una descripcion para su tarea\n");
    fgets(buff, sizeof(buff),stdin);
    nuevoNodo->T.Descripcion =(char *)malloc(strlen(buff) * sizeof(char) + 1);
    strcpy(nuevoNodo->T.Descripcion, buff);
    nuevoNodo->T.Duracion =  rand()% (100 - 10 + 1) + 10;
    return nuevoNodo;
}