#include <stdio.h>
#include <string.h>
#include "funciones.h"

// funcion salto de linea
void SaltoLinea(char *cadena, int n)
{
    fgets(cadena, n, stdin);
    int len = strlen(cadena) - 1;
    cadena[len] = '\0';
    
}

// menu de opciones
int Menu()
{
    int opciones;
    printf("\n===== SISTEMA DE GESTION DE BIBLIOTECA =====\n");
    printf("1. Registrar nuevo libro\n");
    printf("2. Mostrar todos los libros\n");
    printf("3. Buscar libro\n");
    printf("4. Actualizar estado de libro\n");
    printf("5. Eliminar libro\n");
    printf("6. Salir\n");
    printf("=============================================\n");
    printf("Seleccione una opcion: ");
    scanf("%d", &opciones);
    fflush(stdin);
    return opciones;
}

// funcion registrar libro
void RegistrarLibro(Libro *libros, int cantidad)
{
    printf("\n--- Registrar Nuevo Libro ---\n");
    
    // Validar ID - Solo numeros
    int idValido = 0;
    while (idValido == 0) {
        printf("Ingrese ID del libro (solo numeros): ");
        SaltoLinea(libros[cantidad].id, 13);
        
        if (strlen(libros[cantidad].id) == 0) {
            printf("El ID no puede estar vacio!\n");
            continue;
        }
        
        // Verificar que sea solo numeros
        int soloNumeros = 1;
        for (int i = 0; i < strlen(libros[cantidad].id); i++) {
            if (libros[cantidad].id[i] < '0' || libros[cantidad].id[i] > '9') {
                soloNumeros = 0;
                break;
            }
        }
        
        if (soloNumeros == 0) {
            printf("El ID debe contener solo numeros!\n");
            continue;
        }
        
        // Verificar que no exista el ID
        int idExiste = 0;
        for (int i = 0; i < cantidad; i++) {
            if (strcmp(libros[i].id, libros[cantidad].id) == 0) {
                idExiste = 1;
                break;
            }
        }
        
        if (idExiste == 1) {
            printf("Este ID ya existe!\n");
            continue;
        }
        
        idValido = 1;
    }
    
    // Validar Titulo - Solo letras y espacios
    int tituloValido = 0;
    while (tituloValido == 0) {
        printf("Ingrese titulo del libro: ");
        SaltoLinea(libros[cantidad].titulo, 100);
        
        if (strlen(libros[cantidad].titulo) == 0) {
            printf("El titulo no puede estar vacio!\n");
            continue;
        }
        
        // Verificar que sea solo letras y espacios
        int soloLetras = 1;
        for (int i = 0; i < strlen(libros[cantidad].titulo); i++) {
            char c = libros[cantidad].titulo[i];
            if ((c < 'a' || c > 'z') && (c < 'A' || c > 'Z') && c != ' ') {
                soloLetras = 0;
                break;
            }
        }
        
        if (soloLetras == 0) {
            printf("El titulo debe contener solo letras y espacios!\n");
            continue;
        }
        
        tituloValido = 1;
    }
    
    // Validar Autor - Solo letras y espacios
    int autorValido = 0;
    while (autorValido == 0) {
        printf("Ingrese autor del libro: ");
        SaltoLinea(libros[cantidad].autor, 50);
        
        if (strlen(libros[cantidad].autor) == 0) {
            printf("El autor no puede estar vacio!\n");
            continue;
        }
        
        // Verificar que sea solo letras y espacios
        int soloLetras = 1;
        for (int i = 0; i < strlen(libros[cantidad].autor); i++) {
            char c = libros[cantidad].autor[i];
            if ((c < 'a' || c > 'z') && (c < 'A' || c > 'Z') && c != ' ') {
                soloLetras = 0;
                break;
            }
        }
        
        if (soloLetras == 0) {
            printf("El autor debe contener solo letras y espacios!\n");
            continue;
        }
        
        autorValido = 1;
    }
    
    // Validar Anio - Solo numeros entre 1000 y 2025
    int anioValido = 0;
    while (anioValido == 0) {
        printf("Ingrese anio de publicacion: ");
        scanf("%d", &libros[cantidad].aniopublicacion);
        fflush(stdin);
        
        if (libros[cantidad].aniopublicacion < 1000 || libros[cantidad].aniopublicacion > 2025) {
            printf("El anio debe estar entre 1000 y 2025!\n");
            continue;
        }
        
        anioValido = 1;
    }
    
    // Validar Estado - Solo "Disponible" o "Prestado"
    int estadoValido = 0;
    while (estadoValido == 0) {
        printf("Ingrese estado (Disponible/Prestado): ");
        SaltoLinea(libros[cantidad].estado, 20);
        
        if (strcmp(libros[cantidad].estado, "Disponible") == 0 || strcmp(libros[cantidad].estado, "Prestado") == 0) {
            estadoValido = 1;
        } else {
            printf("El estado debe ser Disponible o Prestado!\n");
        }
    }
    
    printf("Libro registrado exitosamente!\n\n");
}

// Mostrar lista de libro
void MostrarLibros(Libro *libros, int cantidad)
{
    if (cantidad == 0)
    {
        printf("No hay libros registrados\n");
        return;
    }
    printf("\n===== LISTA DE LIBROS =====\n");
    printf("#\tID\t\tTitulo\t\tAutor\t\tAnio\tEstado\n");

    for (int i = 0; i < cantidad; i++)
    {
        printf("%d\t%s\t%s\t%s\t%d\t%s\n", i + 1, libros[i].id, libros[i].titulo, libros[i].autor, libros[i].aniopublicacion, libros[i].estado);
    }
}

// Buscar libro por ID o titulo
void BuscarLibro(Libro *libros, int cantidad)
{
    if (cantidad == 0)
    {
        printf("\nNo hay libros registrados\n\n");
        return;
    }

    int respuesta = 1;
    while (respuesta == 1)
    {

        int opcion;
        printf("\n--- Buscar Libro ---\n");
        printf("1. Buscar por ID\n");
        printf("2. Buscar por Titulo\n");
        printf("Seleccione: ");
        scanf("%d", &opcion);
        fflush(stdin);

        if (opcion == 1)
        {
            // Mostrar IDs registrados para ayudar al usuario
            printf("\nIDs registrados:\n");
            for (int i = 0; i < cantidad; i++)
            {
                printf("%d) %s\t(Titulo: %s)\n", i + 1, libros[i].id, libros[i].titulo);
            }

            char id[13];
            printf("Ingrese ID a buscar: ");
            SaltoLinea(id, 13);

            // Validar que sea solo numeros
            int soloNumeros = 1;
            for (int i = 0; i < strlen(id); i++) {
                if (id[i] < '0' || id[i] > '9') {
                    soloNumeros = 0;
                    break;
                }
            }
            
            if (soloNumeros == 0) {
                printf("El ID debe contener solo numeros!\n");
            } else {
                int encontrado = 0;
                for (int i = 0; i < cantidad; i++)
                {
                    if (strcmp(libros[i].id, id) == 0)
                    {
                        printf("\n===== LIBRO ENCONTRADO =====\n");
                        printf("ID: %s\nTitulo: %s\nAutor: %s\nAnio: %d\nEstado: %s\n\n",
                               libros[i].id, libros[i].titulo, libros[i].autor, libros[i].aniopublicacion, libros[i].estado);
                        encontrado = 1;
                        break;
                    }
                }

                if (!encontrado)
                {
                    printf("Libro no encontrado\n");
                }
            }

        }
        else if (opcion == 2)
        {
            // Mostrar titulos registrados para ayudar al usuario
            printf("\nTitulos registrados:\n");
            for (int i = 0; i < cantidad; i++)
            {
                printf("%d)\t%s\n", i + 1, libros[i].titulo);
            }

            char titulo[100];
            printf("Ingrese titulo a buscar: ");
            SaltoLinea(titulo, 100);
            

            // Validar que sea solo letras y espacios
            int soloLetras = 1;
            for (int i = 0; i < strlen(titulo); i++) {
                char c = titulo[i];
                if ((c < 'a' || c > 'z') && (c < 'A' || c > 'Z') && c != ' ') {
                    soloLetras = 0;
                    break;
                }
            }
            
            if (soloLetras == 0) {
                printf("El titulo debe contener solo letras y espacios!\n");
            } else {
                int encontrado = 0;
                for (int i = 0; i < cantidad; i++)
                {
                    if (strcmp(libros[i].titulo, titulo) == 0)
                    {
                        printf("\n===== LIBRO ENCONTRADO =====\n");
                        printf("Titulo: %s\nAutor: %s\nAnio: %d\nEstado: %s\n\n",
                               libros[i].titulo, libros[i].autor, libros[i].aniopublicacion, libros[i].estado);
                        encontrado = 1;
                        break;
                    }
                }

                if (!encontrado)
                {
                    printf("Libro no encontrado\n");
                }
            }
        }
        else
        {
            printf("Opcion invalida\n");
        }
        printf("Desea buscar otro libro? (1.Si/2.No): ");
        scanf("%d", &respuesta);
        fflush(stdin);
    }
}

//Actualizar libro
void ActualizarEstadoLibro (Libro *libros, int cantidad) {
    if (cantidad == 0) {
        printf("No hay libros registrados.\n\n");
        return;
    }
    char id[13];
    int respuestaAC = 1;
    
    while (respuestaAC == 1) {
        printf("\n--- Actualizar Estado ---\n");
        printf("IDs registrados:\n");
        for (int i = 0; i < cantidad; i++)
        {
            printf("%d) %s\t(Titulo: %s)\n", i + 1, libros[i].id, libros[i].titulo);
        }
        printf("Ingrese ID del libro: ");
        SaltoLinea(id, 13);
        
        // Validar que sea solo numeros
        int soloNumeros = 1;
        for (int i = 0; i < strlen(id); i++) {
            if (id[i] < '0' || id[i] > '9') {
                soloNumeros = 0;
                break;
            }
        }
        
        if (soloNumeros == 0) {
            printf("El ID debe contener solo numeros!\n");
        } else {
            int encontrado = 0;
            for (int i = 0; i < cantidad; i++) {
                if (strcmp(libros[i].id, id) == 0) {
                    printf("Estado actual: %s\n", libros[i].estado);
                    
                    int estadoValido = 0;
                    while (estadoValido == 0) {
                        printf("Ingrese nuevo estado (Disponible/Prestado): ");
                        SaltoLinea(libros[i].estado, 20);
                        
                        if (strcmp(libros[i].estado, "Disponible") == 0 || strcmp(libros[i].estado, "Prestado") == 0) {
                            estadoValido = 1;
                        } else {
                            printf("El estado debe ser Disponible o Prestado!\n");
                        }
                    }
                    
                    printf("Estado actualizado exitosamente!\n");
                    encontrado = 1;
                    break;
                }
            }
            
            if (encontrado == 0) {
                printf("Libro no encontrado\n");
            }
        }
        
        printf("Desea actualizar el estado de otro libro? 1.(Si)/2.(No): ");
        scanf("%d", &respuestaAC);
        fflush(stdin);
    }
}

//Eliminar Libro xD
void EliminarLibro (Libro *libros, int *cantidad) {
    if (*cantidad == 0) {
        printf("\nNo hay libros registrados\n\n");
        return;
    }
    char id[13];
    int respuestaEL = 1;
    
    while (respuestaEL == 1) {
        if (*cantidad == 0) {
            printf("\nYa elimino todos los libros registrados\n");
            break;
        }
        printf("\n--- Eliminar Libro ---\n");
        printf("IDs registrados:\n");
        for (int i = 0; i < *cantidad; i++)
        {
            printf("%d) %s\t(Titulo: %s)\n", i + 1, libros[i].id, libros[i].titulo);
        }
        printf("Ingrese ID del libro a eliminar: ");
        SaltoLinea(id, 13);
        
        // Validar que sea solo numeros
        int soloNumeros = 1;
        for (int i = 0; i < strlen(id); i++) {
            if (id[i] < '0' || id[i] > '9') {
                soloNumeros = 0;
                break;
            }
        }
        
        if (soloNumeros == 0) {
            printf("El ID debe contener solo numeros!\n");
        } else {
            int encontrado = 0;
            for (int i = 0; i < *cantidad; i++) {
                if (strcmp(libros[i].id, id) == 0) {
                    for (int j = i; j < *cantidad - 1; j++) {
                        libros[j] = libros[j + 1];
                    }
                    (*cantidad)--;
                    printf("Libro eliminado exitosamente!\n");
                    encontrado = 1;
                    break;
                }
            }
            
            if (encontrado == 0) {
                printf("Libro no encontrado\n");
            }
        }
        
        printf("Desea eliminar otro libro? 1.(Si)/2.(No): ");
        scanf("%d", &respuestaEL);
        fflush(stdin);
    }
}