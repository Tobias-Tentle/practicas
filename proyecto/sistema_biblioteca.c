#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    int id;
    char titulo[100];
    char autor[50];
    char isbn[20];
    int anio;
    char categoria[30];
    int disponible;
}Libro;


typedef struct{
    int id;
    char nombre[50];
    char carrera[50];
    int matricula;
    int activo;
}Usuario;

typedef struct{
    int id;
    int id_libro;
    int id_usuario;
    char fecha_pretamo[20];
    char fecha_devolucion[20];
    int devuelto;
}Prestamo;


int main(){
    
}
