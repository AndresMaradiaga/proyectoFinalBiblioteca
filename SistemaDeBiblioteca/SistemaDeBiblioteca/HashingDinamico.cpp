#include "HashingDinamico.h"
#include <iomanip>
using namespace std;

HashingDinamico::HashingDinamico() {
    directorio.resize(2);
    directorio[0] = new Bucket(1);
    directorio[1] = new Bucket(1);
}

HashingDinamico::~HashingDinamico() {
    for (auto b : directorio) delete b;
}

void HashingDinamico::insertar(const Libro& libro) {
    unsigned int h = hash(libro.autor);
    size_t indice = h & ((1 << profundidadGlobal) - 1);
    directorio[indice]->libros.push_back(libro);
}

void HashingDinamico::buscar(const std::string& autor) const {
    unsigned int h = hash(autor);
    size_t indice = h & ((1 << profundidadGlobal) - 1);
    cout << "\nBusqueda por autor: \"" << autor << "\" → Bucket " << indice << "\n";
    cout << std::string(60, '─') << "\n";
    bool encontrado = false;
    for (const auto& l : directorio[indice]->libros) {
        if (l.autor.find(autor) != std::string::npos || autor.find(l.autor) != std::string::npos) {
            cout << "ISBN: " << l.isbn << " | " << l.titulo << " | " << l.estado << "\n";
            encontrado = true;
        }
    }
    if (!encontrado) cout << "No se encontraron libros de este autor.\n";
    cout << "\nPresione una tecla...";
}

void HashingDinamico::mostrar() const {
    cout << "\nHASHING DINAMICO POR AUTOR: " << profundidadGlobal << ")\n";
    cout << std::string(70, '=') << "\n";
    for (size_t i = 0; i < directorio.size(); ++i) {
        cout << "Bucket " << std::setw(2) << i << " → " << directorio[i]->libros.size() << " libro(s)\n";
        for (const auto& l : directorio[i]->libros) {
            cout << "   • " << l.autor << " - " << l.titulo << "\n";
        }
        cout << "\n";
    }
    cout << "Presione una tecla para continuar...";
}