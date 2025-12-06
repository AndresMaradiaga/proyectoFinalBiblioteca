#pragma once
#include <string>
using namespace std;

enum class Rol { Lector, Empleado, Administrador };

struct Usuario {
    int id;
    string nombre;
    string correo;
    string contrasena;
    Rol rol;
};