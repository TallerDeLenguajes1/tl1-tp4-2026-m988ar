#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 150

typedef struct Tarea
{
    int TareaID;       // Numérico autoincremental comenzando en 1000
    char *Descripcion; //
    int Duracion;      // entre 10 – 100
} Tarea;
typedef struct Nodo
{
    Tarea T;
    struct Nodo *Siguiente;
} Nodo;

Nodo *crearNodo(int i);
void moverNodo(Nodo **realizada, Nodo **pendiente, int id);
void mostrarTareas(Nodo **realizadas, Nodo **pendientes);
void buscarId(Nodo **realizadas, Nodo **pendientes, int id);
void buscarPalabra(Nodo **realizadas, Nodo **pendientes, char *palabra);

int main()
{
    srand(time(NULL));
    int i, j;
    j = 0;
    Nodo *tareasPendientes = NULL;
    Nodo *tareasRealizadas = NULL;

    printf("\nCreando tarea pendiente\n");
    do
    {
        Nodo *nuevo = crearNodo(j);
        nuevo->Siguiente = tareasPendientes;
        tareasPendientes = nuevo;
        j++;
        printf("\nDesea crear otra tarea?\n1)Si\n2)No\n");
        scanf("%d", &i);
        if (i != 1 && i != 2)
        {
            while (i != 1 && i != 2)
            {
                printf("\nSeleccione una opcion valida\n");
                scanf("%d", &i);
            }
        }
        while (getchar() != '\n')
            ;
    } while (i != 2);
    mostrarTareas(&tareasRealizadas,&tareasPendientes);

    printf("\nSeleccione por id que tareas desea marcar como realizadas, cuando haya terminado elija 0\n");
    scanf("%d", &i);
    do
    {
        moverNodo(&tareasRealizadas, &tareasPendientes, i);
        printf("\nSeleccione por id que tareas desea marcar como realizadas, cuando haya terminado elija 0\n");
        scanf("%d", &i);
    } while (i != 0);
    mostrarTareas(&tareasRealizadas,&tareasPendientes);

    return 0;
}

Nodo *crearNodo(int i)
{
    char buff[MAX];
    Nodo *nuevoNodo = (Nodo *)malloc(sizeof(Nodo));
    nuevoNodo->Siguiente = NULL;
    nuevoNodo->T.TareaID = 1000 + i;
    printf("Ingrese una descripcion para su tarea\n");
    fgets(buff, sizeof(buff), stdin);
    nuevoNodo->T.Descripcion = (char *)malloc(strlen(buff) * sizeof(char) + 1);
    strcpy(nuevoNodo->T.Descripcion, buff);
    nuevoNodo->T.Duracion = rand() % (100 - 10 + 1) + 10;
    return nuevoNodo;
}

void moverNodo(Nodo **realizada, Nodo **pendiente, int id)
{
    Nodo *auxActual = *pendiente;
    Nodo *auxAnterior = NULL;

    while (auxActual != NULL)
    {
        if (auxActual->T.TareaID == id)
        {
            if (auxAnterior == NULL)
            {
                *pendiente = auxActual->Siguiente;
            }
            else
            {
                auxAnterior->Siguiente = auxActual->Siguiente;
            }
            auxActual->Siguiente = *realizada;
            *realizada = auxActual;
            printf("\nEl elemento nro %d fue movido\n", id);
            return;
        }
        auxAnterior = auxActual;
        auxActual = auxActual->Siguiente;
    }
    printf("\nNo se encontro una tarea con el nro:%d\n", id);
}

void mostrarTareas(Nodo **realizadas, Nodo **pendientes){
    Nodo *auxRealizadas = *realizadas;
    Nodo *auxPendientes = *pendientes;
    
    printf("\n\n-----TAREAS REALIZADAS-----\n");
    while (auxRealizadas != NULL)
    {
        printf("\nId de la tarea: %d\n", auxRealizadas->T.TareaID);
        printf("\nDuracion de la tarea: %d\n", auxRealizadas->T.Duracion);
        printf("\nDescripcion: %s\n\n", auxRealizadas->T.Descripcion);
        auxRealizadas = auxRealizadas->Siguiente;
    }
    
    printf("\n\n-----TAREAS PENDIENTES-----\n");
    while (auxPendientes != NULL)
    {
        printf("\nId de la tarea: %d\n", auxPendientes->T.TareaID);
        printf("\nDuracion de la tarea: %d\n", auxPendientes->T.Duracion);
        printf("\nDescripcion: %s\n\n", auxPendientes->T.Descripcion);
        auxPendientes = auxPendientes->Siguiente;
    }
    
}

void buscarId(Nodo **realizadas, Nodo **pendientes, int id){
    Nodo *auxRealizadas = *realizadas;
    Nodo *auxPendientes = *pendientes;

    while (auxPendientes != NULL)
    {
        if (auxPendientes->T.TareaID == id)
        {
            printf("La tarea de Id %d esta pendiente", id);
        }
        auxPendientes = auxPendientes->Siguiente;
    }

    while (auxRealizadas != NULL)
    {
        if (auxRealizadas->T.TareaID == id)
        {
            printf("\nLa tarea de Id %d esta realizada\n", id);
        }
        auxRealizadas = auxRealizadas->Siguiente;
    }
    return;
}

void buscarPalabra(Nodo **realizadas, Nodo **pendientes, char *palabra){

}