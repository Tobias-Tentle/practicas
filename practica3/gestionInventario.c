#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Paso 2 funcion agregar producto
int agregarProducto();
void mostrarProductos();
double calcularValorTotalInventario();
void liberarInventario();
void llenarInventario();   //a consideracion del alumno

// Punteros dobles globales para el inventario
// Paso 1 declaracion de punteros y variable global
char **nombresProductos = NULL;
int *cantidades = NULL;
double *precios = NULL;
int totalP = 0;

int main() {
    int opcion;

    printf("=== SISTEMA DE INVENTARIO ===\n");

    // Llenar inventario con datos de ejemplo (usar la tabla proporcionada)
    llenarInventario();
    // Menú interactivo
    do {
        printf("\n--- MENU PRINCIPAL ---\n");
        printf("1. Agregar producto\n");
        printf("2. Mostrar inventario\n");
        printf("3. Calcular valor total del inventario\n");
        printf("4. Salir\n");
        printf("Seleccione opcion: ");
        if(scanf("%d",&opcion) != 1){
            printf("opcion invalida por favor ingrese un numero\n");
            while(getchar() != '\n');
            continue;
        }

        switch(opcion) {
            case 1:
            //agregar producto
            agregarProducto();
            break;
            case 2:
            //muestra todo el inventario
            mostrarProductos();
            break;
            case 3:
            //calcula el valor total del inventario
            printf("El valor total del inventario es: $%.2lf\n",calcularValorTotalInventario());
            break;
            case 4:
            printf("Saliendo del sistema...\n");
            break;
            default:
            printf("Opcion invalida.\n");
        }
    } while(opcion != 4);

    // Liberar memoria antes de salir
    liberarInventario();
    return 0;
}
//Paso 2 duncion agregar producto
int agregarProducto() {
    // Pedir los datos del producto
    char *nombre = (char*) malloc(50*sizeof(char));
    if(nombre == NULL){
        printf("No se pudo reservar memoria\n");
        return 1;
    }
    int cantidad;
    double precio;

    printf("Agrega producto\n");
    printf("Nombre:");
    getchar();
    fgets(nombre,50,stdin);
    *(nombre + strcspn(nombre, "\n")) = '\0' ;
    printf("Cantidad:\n");
    scanf("%d",&cantidad);
    printf("Precio:\n");
    scanf("%lf",&precio);

    // Re-Asignar memoria exacta para el nombre y copiarlo
    char **nuevosNom = (char**) realloc(nombresProductos,(totalP + 1)*sizeof(char**));
    if(nuevosNom == NULL){
        printf("No se pudo reasignar memoria\n");
        return 0;
    }
    nombresProductos = nuevosNom;
    int *nuevasCant = (int*) realloc(cantidades,(totalP + 1)*sizeof(int));
    if(nuevasCant == NULL){
        printf("No se pudo reasignar memoria\n");
        return 0;
    }
    cantidades = nuevasCant;

    double *nuevosPre = (double*) realloc(precios,(totalP + 1)*sizeof(double));
    if(nuevosPre == NULL){
        printf("No se pudo reasignar memoria\n");
        return 0;
    }
    precios = nuevosPre;

    *(nombresProductos + totalP) = (char*) malloc((strlen(nombre) + 1)*sizeof(char));
    if(*(nombresProductos + totalP) == NULL){
        printf("No se pudo reservar memoria\n");
        return 0;
    }
    strcpy(*(nombresProductos + totalP), nombre);
	// Re-Asignar cantidad y precio en las matrices correspondientes
    *(cantidades + totalP) = cantidad;
    *(precios + totalP) = precio;
    totalP ++;
    printf("Se agrego correctamente el producto\n");
    return 1;

}

//Paso 3 funcion para mostrar inventario
void mostrarProductos() {
	printf("=== Productos %d ===\n", totalP);
    if(totalP == 0){
        printf("No hay productos en el inventario\n");
        return;
    }
    printf("posicion | Nombre | Cantidad | Precio | Valor total \n");
    printf("----------------------------------------------------\n");
	// Recorrer todos los productos he imprimirlos
    for(int i = 0; i < totalP; i++){
        char *nom = *(nombresProductos + i);
        int cant = *(cantidades +i);
        double prec = *(precios + i);
        double valorTotal = cant * prec;
	// Mostrar: Posición, Nombre, Cantidad, Precio, Valor total        
        printf("Pos %d: %s-cant: %d - Precio: $%.2f - valor: $%.2f\n",i, nom, cant, prec, valorTotal);
    }

}

//Paso 4 funcion para calcular el valor total del inventario
double calcularValorTotalInventario() {
	double total = 0;
	// Recorrer todos los productos de la categoría
    for(int j = 0; j < totalP; j++){
        int cant = *(cantidades + j);
        double prec = *(precios + j);
	// Sumar: cantidad * precio para cada producto        
        total += cant * prec;
    }    
	return total;
}

//Paso 5 funcion para liberar memoria
void liberarInventario() {
	// Liberar memoria en orden inverso
	// Primero liberar cada array interno
    for(int k = 0; k < totalP; k++){
        free(*(nombresProductos + k));
        *(nombresProductos + k) = NULL;
    }
	// Luego liberar los arrays principales
    free(nombresProductos);
    free(cantidades);
    free(precios);

    nombresProductos = NULL;
    cantidades = NULL;
    precios = NULL;
    totalP = 0;

    printf("La memoria se ha liberado correctamente en orden inverso\n");

}

void llenarInventario(){
    char **nombresIniciales = (char**) malloc(9 * sizeof(char*));
    *nombresIniciales = "Laptop HP";
    *(nombresIniciales + 1) = "Mouse Inalambrico";
    *(nombresIniciales + 2) = "Teclado Mecanico";
    *(nombresIniciales + 3) = "Camisa Casual";
    *(nombresIniciales + 4) = "Jeans";
    *(nombresIniciales + 5) = "Zapatos Deportivos";
    *(nombresIniciales + 6) = "Arroz";
    *(nombresIniciales + 7) = "Frijol";
    *(nombresIniciales + 8) = "Aceite";
    
    int *cantidadesIniciales = (int*)malloc(9 * sizeof(int));
    *cantidadesIniciales = 5;
    *(cantidadesIniciales + 1) = 15;
    *(cantidadesIniciales + 2) = 8;
    *(cantidadesIniciales + 3) = 20;
    *(cantidadesIniciales + 4) = 12;
    *(cantidadesIniciales + 5) = 10;
    *(cantidadesIniciales + 6) = 50;
    *(cantidadesIniciales + 7) = 40;
    *(cantidadesIniciales + 8) = 30;
    
    double *preciosIniciales = (double*)malloc(9 * sizeof(double));
    *preciosIniciales = 1200.00;
    *(preciosIniciales + 1) = 25.50;
    *(preciosIniciales + 2) = 75.00;
    *(preciosIniciales + 3) = 35.00;
    *(preciosIniciales + 4) = 45.00;
    *(preciosIniciales + 5) = 60.00;
    *(preciosIniciales + 6) = 2.50;
    *(preciosIniciales + 7) = 3.00;
    *(preciosIniciales + 8) = 4.50;
    
    int numProductosIniciales = 9;
    
    for (int i = 0; i < numProductosIniciales; i++) {
        // Re-Asignar memoria para el nuevo producto usando notación de apuntadores
        char **nuevosNombres = (char **)realloc(nombresProductos, (totalP + 1) * sizeof(char *));
        nombresProductos = nuevosNombres;
        
        int *nuevasCantidades = (int *)realloc(cantidades, (totalP + 1) * sizeof(int));
        cantidades = nuevasCantidades;
        
        double *nuevosPrecios = (double *)realloc(precios, (totalP + 1) * sizeof(double));
        precios = nuevosPrecios;
        
        // Asignar memoria para el nombre usando malloc y notación de apuntadores
        *(nombresProductos + totalP) = (char *)malloc((strlen(*(nombresIniciales + i)) + 1) * sizeof(char));
        strcpy(*(nombresProductos + totalP), *(nombresIniciales + i));
        
        // Asignar los valores de cantidad y precio usando notación de apuntadores
        *(cantidades + totalP) = *(cantidadesIniciales + i);
        *(precios + totalP) = *(preciosIniciales + i);
        
        totalP++;
    }
    
    // Liberar la memoria temporal usada para los arrays iniciales
    free(nombresIniciales);
    free(cantidadesIniciales);
    free(preciosIniciales);
}