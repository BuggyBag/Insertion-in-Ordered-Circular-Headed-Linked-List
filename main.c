#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 1   
// la funcion main termina con éxito

typedef struct node {
    int info;
    struct node * link;
} NODE;

// Crear un nuevo nodo
NODE * new(int v) {

    NODE * node = (NODE *) malloc(sizeof(NODE));        // obtiene el siguiente nodo en el HEAP

    if(node == NULL) {
        printf("ERROR: No hay memoria disponible\n");
        exit(1);                                        // abandonamos el programa!

    } else {
        node  ->  info = v;                             // inicializa y liga el nuevo nodo
        return node;
    }
}

NODE * create_list() {

    NODE * node = new(0);                            // elemento HEAD
    node  ->  link = node;                           // la cabeza se apunta a si misma

    return node;
}

// Inserta un nodo de manera ordenada en una lista circular
void insertOrdered(NODE * l, int v) {
    NODE * node = new(v);
    NODE * temp = l->link;
    NODE * prev = l;

    // buscar el lugar correcto del nodo
    while (temp != l && v > temp->info) {
        prev = temp;
        temp = temp->link;
    }

    // insertar el nodo en la posición correcta
    node->link = temp;
    prev->link = node;
}

NODE * find(NODE * l, int v) {

    // inicializa la búsqueda del nodo con el valor v
    NODE * node = l -> link;                              // saltar el nodo cabeza

    while(node != l) {
        // verificar si es el nodo
        if(node -> info == v) {
            return node;
        }
        // pasar al siguiente nodo
        node = node -> link;
    }

    // el nodo con valor v no está¡ en la list2a
    return NULL;
}

void delete(NODE * l, NODE * e) {

    // ¿Lista vacía?
    if(l == l -> link) {
        printf("Lista vacía\n");
        return;
    }

    // Inicializa la búsqueda del nodo X
    NODE * node = l -> link, * pred = l;

    // Mientras no sea el nodo buscado
    while(node != l && node != e) {
        // Pasa al siguiente nodo
        pred = node;
        node = node -> link;
    }

    // Verifica si el elemento fue encontrado
    if(node == l) {
        printf("Nodo no encontrado\n");

    } else {

        // Elimina el nodo X
        pred -> link = e -> link;             // equivalente a poner node -> link

        // Regresa el nodo a memoria libre del SO
        free(e);                              // tambiÃ©n podemos pasar la variable node!
    }
}

void display(NODE * l) {
    NODE * node = l -> link;                                 // saltar el nodo cabeza

    while(node != l) {
      printf(" %i ", node -> info);
      node = node -> link;
    }
  
    printf("\n\n");
}

int main() {
    NODE * list = create_list();

    insertOrdered(list, 1);
    
    printf("Lista con 1 elemento\n");
    display(list);

    insertOrdered(list, 13);

    printf("Lista con 2 elementos\n");
    display(list);

    insertOrdered(list, 14);
  
    printf("Lista con 3 elementos\n");
    display(list);

    insertOrdered(list, 1);
  
    printf("Lista con 4 elementos\n");
    display(list);

    insertOrdered(list, 100);

    printf("Lista con 5 elementos\n");
    display(list);

    insertOrdered(list, 120);
  
    printf("Lista con 6 elementos\n");
    display(list);

    insertOrdered(list, 53);

    printf("Lista con 7 elementos\n");
    display(list);
  
    return 0;
}