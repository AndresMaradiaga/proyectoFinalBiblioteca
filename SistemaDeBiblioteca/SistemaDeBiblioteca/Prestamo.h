#pragma once
#include <string>
using namespace std;

struct Prestamo {
    int id;
    string isbnLibro;
    int idUsuario;
    string fechaPrestamo;
    string fechaDevolucion;
    string estado = "activo";
};