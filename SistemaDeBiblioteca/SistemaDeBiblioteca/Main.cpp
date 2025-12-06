#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <conio.h>
#include <map>    
#include <string>   
#include <windows.h>
#include "Libro.h"
#include "Usuario.h"
#include "Prestamo.h"
#include "HashingDinamico.h"
#include <direct.h>

using namespace std;

// VARIABLES
HashingDinamico hashAutores;
vector<Libro> libros;
vector<Prestamo> prestamos;
Usuario* usuarioActual = nullptr;

//Para el Abrol rojo-Negro
map<string, Libro*> indiceISBN;  

// CARGAR LIBROS 
void cargarLibros() {
    ifstream f("Datos/libros.txt");
    if (!f.is_open()) {
        ofstream crear("Datos/libros.txt");
        crear << "978-0307474728|Cien años de soledad|Gabriel García Márquez|Realismo mágico|disponible\n";
        crear.close();
        f.open("Datos/libros.txt");
    }
    string linea;
    while (getline(f, linea)) {
        stringstream ss(linea);
        Libro l;
        getline(ss, l.isbn, '|');
        getline(ss, l.titulo, '|');
        getline(ss, l.autor, '|');
        getline(ss, l.categoria, '|');
        getline(ss, l.estado, '|');
        libros.push_back(l);
        hashAutores.insertar(l);
    }

    // Construir índice  por ISBN con Árbol Rojo-Negro
    for (auto& libro : libros) {
        indiceISBN[libro.isbn] = &libro;
    }
}

// CARGAR PRÉSTAMOS
void cargarPrestamos() {
    prestamos.clear();
    ifstream f("Datos/prestamos.txt");
    if (!f.is_open()) return;
    string linea;
    while (getline(f, linea)) {
        if (linea.empty()) continue;
        stringstream ss(linea);
        Prestamo p;
        string temp;
        getline(ss, temp, '|'); p.id = stoi(temp);
        getline(ss, p.isbnLibro, '|');
        getline(ss, temp, '|'); p.idUsuario = stoi(temp);
        getline(ss, p.fechaPrestamo, '|');
        getline(ss, p.fechaDevolucion, '|');
        getline(ss, p.estado);
        prestamos.push_back(p);
    }
}

// GUARDAR LIBROS Y PRÉSTAMOS
void guardarLibros() {
    ofstream f("Datos/libros.txt");
    for (const auto& l : libros)
        f << l.isbn << "|" << l.titulo << "|" << l.autor << "|" << l.categoria << "|" << l.estado << "\n";
}

void guardarPrestamos() {
    ofstream f("Datos/prestamos.txt");
    for (const auto& p : prestamos)
        f << p.id << "|" << p.isbnLibro << "|" << p.idUsuario << "|" << p.fechaPrestamo << "|" << p.fechaDevolucion << "|" << p.estado << "\n";
}

//LOGIN
Usuario* login() {
    system("cls");
    cout << "SISTEMA DE BIBLIOTECA\n";
    cout << "_______________________________\n";
    cout << "Bienvenido al sistema de la biblioteca\n";
    cout << "Por favor ingrese sus datos para iniciar sesion:\n";



    string correo, pass;
    cout << "Correo: "; cin >> correo;
    cout << "Contrasena: "; pass = "";
    char c;
    while ((c = _getch()) != 13) {
        if (c == 8 && !pass.empty()) { pass.pop_back(); cout << "\b \b"; }
        else if (c >= 32) { pass += c; cout << "*"; }
    }
    cout << "\n\n";

    ifstream file("Datos/usuarios.txt");
    if (!file.is_open()) {
        cout << "ERROR: NO SE ENCUENTRAN SUS Datos/usuarios.txt\n";
        cout << "Ruta actual del programa: " << _getcwd(NULL, 0) << "\n";
        system("pause");
        return nullptr;
    }

    string linea;
    while (getline(file, linea)) {
        stringstream ss(linea);
        string id, nombre, c, p, r;
        getline(ss, id, '|');
        getline(ss, nombre, '|');
        getline(ss, c, '|');
        getline(ss, p, '|');
        getline(ss, r, '|');

        if (c == correo && p == pass) {
            cout << "¡Bienvenido, " << nombre << "!\n";
            Sleep(1000);
            static Usuario u;
            u.id = stoi(id);
            u.nombre = nombre;
            u.correo = c;
            u.rol = (r == "Administrador") ? Rol::Administrador :
                (r == "Empleado") ? Rol::Empleado : Rol::Lector;
            return &u;
        }
    }

    cout << "Credenciales incorrectas.\n";
    system("pause");
    return nullptr;
}

// BÚSQUEDA AVANZADA
void buscarLibro() {
    system("cls");
    cout << "BUSCAR LIBRO\n\n";
    cout << "1. Por ISBN\n2. Por Autor\n3. Por Categoria\n4. Por Titulo\nOpcion: ";
    int op; cin >> op; cin.ignore();
    string termino;
    cout << "Ingrese termino: "; getline(cin, termino);

    cout << "\n" << string(80, '-') << "\n";
    bool encontrado = false;
    for (const auto& l : libros) {
        bool match = false;
        if (op == 1 && l.isbn.find(termino) != string::npos) match = true;
        if (op == 2 && l.autor.find(termino) != string::npos) match = true;
        if (op == 3 && l.categoria.find(termino) != string::npos) match = true;
        if (op == 4 && l.titulo.find(termino) != string::npos) match = true;
        if (match) {
            cout << l.isbn << " | " << l.titulo << " | " << l.autor << " | " << l.estado << "\n";
            encontrado = true;
        }
    }
    if (!encontrado) cout << "No se encontraron resultados.\n";
    cout << "\nPresione una tecla..."; _getch();
}

// PRÉSTAMOS
void solicitarPrestamo() {
    system("cls");
    cout << "SOLICITAR PRESTAMO\n\nISBN: ";
    string isbn; cin >> isbn;
    bool encontrado = false;
    for (auto& l : libros) {
        if (l.isbn == isbn) {
            if (l.estado == "disponible") {
                Prestamo p;
                p.id = prestamos.empty() ? 1 : prestamos.back().id + 1;
                p.isbnLibro = isbn;
                p.idUsuario = usuarioActual->id;
                p.fechaPrestamo = "2025-11-17";
                p.estado = "activo";
                prestamos.push_back(p);
                l.estado = "prestado";
                guardarLibros();
                guardarPrestamos();
                cout << "Prestamo realizado!\n";
            }
            else cout << "Libro no disponible.\n";
            encontrado = true;
            break;
        }
    }
    if (!encontrado) cout << "Libro no encontrado.\n";
    _getch();
}

void devolverLibro() {
    system("cls");
    cout << "DEVOLVER LIBRO\n\nISBN: ";
    string isbn; cin >> isbn;
    bool encontrado = false;
    for (auto& l : libros) {
        if (l.isbn == isbn && l.estado == "prestado") {
            for (auto& p : prestamos) {
                if (p.isbnLibro == isbn && p.estado == "activo") {
                    p.estado = "devuelto";
                    p.fechaDevolucion = "2025-11-17";
                    l.estado = "disponible";
                    guardarLibros();
                    guardarPrestamos();
                    cout << "Libro devuelto!\n";
                    encontrado = true;
                    break;
                }
            }
            break;
        }
    }
    if (!encontrado) cout << "No hay prestamo activo.\n";
    _getch();
}

// MAIN + MENÚS
int main() {
    SetConsoleOutputCP(CP_UTF8);
    cargarLibros();
    cargarPrestamos();
    while (!usuarioActual) usuarioActual = login();

    while (true) {
        if (usuarioActual->rol == Rol::Administrador) {
            system("cls");
            cout << " ADMINISTRADOR: " << usuarioActual->nombre << "\n\n";
            cout << "1. Insertar libro\n2. Modificar libro\n3. Eliminar libro\n4. Gestionar usuarios\n5. Visualizar Libro\n0. Cerrar sesión\nOpcion: ";
            int op; cin >> op;

            if (op == 1) {
                Libro l;
                cout << "\nISBN: "; cin >> l.isbn; cin.ignore();
                cout << "Titulo: "; getline(cin, l.titulo);
                cout << "Autor: "; getline(cin, l.autor);
                cout << "Categoria: "; getline(cin, l.categoria);
                l.estado = "disponible";
                libros.push_back(l);
                hashAutores.insertar(l);
                ofstream f("Datos/libros.txt", ios::app);
                f << l.isbn << "|" << l.titulo << "|" << l.autor << "|" << l.categoria << "|disponible\n";
                cout << "Libro agregado!\n"; _getch();
            }
            else if (op == 2) {
                string isbn;
                cout << "ISBN a modificar: ";
                cin >> isbn;
                cin.ignore();

                bool encontrado = false;
                for (auto& l : libros) {
                    if (l.isbn == isbn) {
                        encontrado = true;
                        cout << "Nuevo titulo: ";
                        getline(cin, l.titulo);
                        cout << "Nuevo autor: ";
                        getline(cin, l.autor);
                        cout << "Nueva categoria: ";
                        getline(cin, l.categoria);

                        hashAutores.~HashingDinamico();                   
                        new (&hashAutores) HashingDinamico();             
                        for (const auto& libro : libros) {
                            hashAutores.insertar(libro);
                        }

                        guardarLibros();
                        cout << "Modificado correctamente!\n";
                        _getch();
                        break;
                    }
                }
                if (!encontrado) {
                    cout << "Libro no encontrado.\n";
                    _getch();
                }
            }
            else if (op == 3) {
                string isbn;
                cout << "ISBN a eliminar: ";
                cin >> isbn;

                bool encontrado = false;
                for (size_t i = 0; i < libros.size(); ++i) {
                    if (libros[i].isbn == isbn) {
                        libros.erase(libros.begin() + i);
                        encontrado = true;

                        hashAutores.~HashingDinamico();
                        new (&hashAutores) HashingDinamico();
                        for (const auto& l : libros) {
                            hashAutores.insertar(l);
                        }

                        guardarLibros();
                        cout << "Libro eliminado correctamente!\n";
                        _getch();
                        break;
                    }
                }
                if (!encontrado) {
                    cout << "Libro no encontrado.\n";
                    _getch();
                }
            }
            else if (op == 4) {
                while (true) {
                    system("cls");
                    cout << "=== GESTIONAR USUARIOS ===\n\n";
                    ifstream ver("Datos/usuarios.txt");
                    string linea; int n = 1;
                    while (getline(ver, linea)) cout << n++ << ". " << linea << "\n";
                    ver.close();
                    cout << "\n1. Agregar usuario\n2. Editar usuario\n3. Eliminar usuario\n0. Volver\nOpcion: ";
                    int g; cin >> g; cin.ignore();
                    if (g == 0) break;

                    if (g == 1) {
                        ofstream f("Datos/usuarios.txt", ios::app);
                        int nuevoId = 1;
                        ifstream temp("Datos/usuarios.txt");
                        string ultima;
                        while (getline(temp, ultima)) nuevoId++;
                        temp.close();

                        string nombre, correo, pass, rolStr;
                        cout << "Nombre completo: "; getline(cin, nombre);
                        cout << "Correo: "; getline(cin, correo);
                        cout << "Contrasena: "; getline(cin, pass);
                        cout << "Rol (Lector/Empleado/Administrador): "; getline(cin, rolStr);

                        f << nuevoId << "|" << nombre << "|" << correo << "|" << pass << "|" << rolStr << "\n";
                        f.close();
                        cout << "Usuario agregado con exito!\n"; _getch();
                    }
                    else if (g == 2) { 
                        cout << "ID del usuario a editar: "; int idEditar; cin >> idEditar; cin.ignore();
                        vector<string> lineas;
                        ifstream leer("Datos/usuarios.txt");
                        string linea;
                        while (getline(leer, linea)) lineas.push_back(linea);
                        leer.close();

                        if (idEditar >= 1 && idEditar <= lineas.size()) {
                            stringstream ss(lineas[idEditar - 1]);
                            string oldId, nombre, correo, pass, rol;
                            getline(ss, oldId, '|');
                            getline(ss, nombre, '|');
                            getline(ss, correo, '|');
                            getline(ss, pass, '|');
                            getline(ss, rol);

                            cout << "Nuevo nombre [" << nombre << "]: "; string nuevo; getline(cin, nuevo);
                            if (!nuevo.empty()) nombre = nuevo;
                            cout << "Nuevo correo [" << correo << "]: "; getline(cin, nuevo);
                            if (!nuevo.empty()) correo = nuevo;
                            cout << "Nueva contraseña (Si no la desea cambiar dejarlo vacio): "; getline(cin, nuevo);
                            if (!nuevo.empty()) pass = nuevo;
                            cout << "Nuevo rol [" << rol << "]:  (Si no la desea cambiar dejarlo vacio): "; getline(cin, nuevo);
                            if (!nuevo.empty()) rol = nuevo;

                            ofstream reescribir("Datos/usuarios.txt");
                            for (size_t i = 0; i < lineas.size(); ++i) {
                                if (i == idEditar - 1)
                                    reescribir << (i + 1) << "|" << nombre << "|" << correo << "|" << pass << "|" << rol << "\n";
                                else
                                    reescribir << (i + 1) << lineas[i].substr(lineas[i].find('|')) << "\n";
                            }
                            reescribir.close();
                            cout << "Usuario editado con exito!\n";
                        }
                        else {
                            cout << "ID invalido.\n";
                        }
                        _getch();
                    }
                    else if (g == 3) {
                        int idEliminar; cout << "ID del usuario a eliminar: "; cin >> idEliminar; cin.ignore();
                        vector<string> lineas;
                        ifstream leer("Datos/usuarios.txt");
                        string linea;
                        while (getline(leer, linea)) lineas.push_back(linea);
                        leer.close();

                        if (idEliminar >= 1 && idEliminar <= lineas.size()) {
                            lineas.erase(lineas.begin() + idEliminar - 1);
                            ofstream reescribir("Datos/usuarios.txt");
                            for (size_t i = 0; i < lineas.size(); ++i) {
                                stringstream ss(lineas[i]);
                                string oldId; getline(ss, oldId, '|');
                                reescribir << (i + 1) << lineas[i].substr(lineas[i].find('|')) << "\n";
                            }
                            cout << "Usuario eliminado y IDs reenumerados!\n";
                        }
                        else {
                            cout << "ID invalido.\n";
                        }
                        _getch();
                    }
                }
            }
            else if (op == 5) { hashAutores.mostrar(); _getch(); }
            else if (op == 0) { usuarioActual = nullptr; main(); }
        }
        else if (usuarioActual->rol == Rol::Empleado) {
            system("cls");
            cout << " EMPLEADO: " << usuarioActual->nombre << "\n\n";
            cout << "1. Registrar prestamo\n2. Actualizar Devolucion\n3. Consultar libros\n4. Consultar usuarios\n0. Cerrar sesion\nOpcion: ";
            int op; cin >> op;
            if (op == 1) solicitarPrestamo();
            else if (op == 2) devolverLibro();
            else if (op == 3) buscarLibro();
            else if (op == 4) {
                system("cls");
                ifstream f("Datos/usuarios.txt");
                string linea; cout << "USUARIOS:\n";
                while (getline(f, linea)) cout << linea << "\n";
                _getch();
            }
            else if (op == 0) { usuarioActual = nullptr; main(); }
        }
        else {
            system("cls");
            cout << " LECTOR: " << usuarioActual->nombre << "\n\n";
            cout << "1. Buscar libro por ISBN, autor o categoria\n2. Registrar o solicitar prestamo\n0. Cerrar sesion\nOpcion: ";
            int op; cin >> op;
            if (op == 1) buscarLibro();
            else if (op == 2) solicitarPrestamo();
            else if (op == 0) { usuarioActual = nullptr; main(); }
        }
    }
    return 0;
}