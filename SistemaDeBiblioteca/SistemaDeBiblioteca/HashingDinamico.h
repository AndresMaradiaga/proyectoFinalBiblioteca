#pragma once
#include "Libro.h"
#include <vector>
#include <string>
#include <iostream>

struct Bucket {
    int profundidadLocal = 0;
    std::vector<Libro> libros;
    Bucket(int p = 0) : profundidadLocal(p) {}
};

class HashingDinamico {
private:
    int profundidadGlobal = 1;
    std::vector<Bucket*> directorio;

    unsigned int hash(const std::string& clave) const {
        unsigned int h = 0;
        for (char c : clave) h = h * 31 + static_cast<unsigned char>(c);
        return h;
    }

public:
    HashingDinamico();
    ~HashingDinamico();
    void insertar(const Libro& libro);
    void buscar(const std::string& autor) const;
    void mostrar() const;
};