// estructura de libro
typedef struct
{
    char id[13];
    char titulo[100];
    char autor[50];
    int aniopublicacion;
    char estado[20];
} Libro;

// prototipos de funciones
void SaltoLinea(char *cadena, int n);
int Menu();
void RegistrarLibro(Libro *libros,int cantidad);
void MostrarLibros(Libro *libros, int cantidad);
void BuscarLibro(Libro *libros, int cantidad);
void ActualizarEstadoLibro (Libro *libros, int cantidad);
void EliminarLibro (Libro *libros, int *cantidad);
