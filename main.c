#include <stdio.h>
#include <string.h>
#include "funciones.h"

// antes del main xd
int main(int argc, char *argv[])
{
    int opciones, cantidad = 0,respuesta=1,encontrado=0, respuestaAC=1, respuestaEL=1;
    Libro libro[10];
    while (opciones != 6)
    {
        opciones = Menu();
        switch (opciones)
        {
        case 1:
            if (cantidad < 10) {
                RegistrarLibro(libro, cantidad);
                cantidad++;
            } else {
                printf("Maximo de 10 libros alcanzado!\n\n");
            }
            break;
        case 2:
            MostrarLibros(libro, cantidad);
            break;
        case 3:
            BuscarLibro(libro, cantidad);
            break;
        case 4:
            ActualizarEstadoLibro(libro, cantidad);
            break;
        case 5:
            EliminarLibro(libro, &cantidad);
            break;
        case 6:
            printf("Gracias por elegirnos ;)");
            break;
        default:
            printf ("Opcion invalida");
            break;
        }
    }
}

