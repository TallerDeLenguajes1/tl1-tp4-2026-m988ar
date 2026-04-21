#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 150

typedef struct Tarea{
int TareaID;//Numérico autoincremental comenzando en 1000
char *Descripcion; //
int Duracion; // entre 10 – 100
} Tarea;
typedef struct Nodo{
Tarea T;
Nodo *Siguiente;
} Nodo;


int main(){
    int i, j;
    j = 0;
    Nodo* tareasPendientes = NULL;

    printf("Creando tarea pendiente");
    do
    {
        crearNodo(i);
        printf("\nDesea crear otra tarea?\n1)Si\n2)No\n");
        scanf("%d", &i);
    } while (i != 2);
    
}

void crearNodo(int i){
    srand(time(NULL));
    char buff[MAX];
    Nodo* nuevoNodo = (Nodo *)malloc(sizeof(Nodo));
    nuevoNodo->T.TareaID = 1000 + i;
    printf("Ingrese una descripcion para su tarea");
    gets(buff);
    nuevoNodo->T.Descripcion =(char *)malloc(strlen(buff) * sizeof(char) + 1);
    strcpy(nuevoNodo->T.Descripcion, buff);

}