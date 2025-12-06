#pragma once
#include <string>
using namespace std;

struct Libro {
    string isbn;
    string titulo;
    string autor;
    string categoria;
    string estado = "disponible";
};