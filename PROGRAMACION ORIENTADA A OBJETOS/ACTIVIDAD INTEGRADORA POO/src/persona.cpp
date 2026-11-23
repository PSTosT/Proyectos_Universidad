#include "persona.h"
using namespace std;

Persona::Persona() : nombre(), edad(18) { }

Persona::Persona(const Name& n, int e) : nombre(n), edad(e) { }

Persona::Persona(const Persona& other) : nombre(other.nombre), edad(other.edad) { }

Persona::~Persona() { }

Name Persona::getNombre() const {
    return this->nombre;
}

int Persona::getEdad() const {
    return this->edad;
}

void Persona::setNombre(const Name& n) {
    this->nombre = n;
}

void Persona::setEdad(int e) {
    this->edad = (e > 0) ? e : 18;
}

std::string Persona::obtenerRol() const {
    return "Persona General";
}

std::string Persona::obtenerFicha() const {
    stringstream ss;
    ss << "[" << obtenerRol() << "] Nombre: " << this->nombre.toString()
       << " | Edad: " << this->edad << " anios";
    return ss.str();
}
