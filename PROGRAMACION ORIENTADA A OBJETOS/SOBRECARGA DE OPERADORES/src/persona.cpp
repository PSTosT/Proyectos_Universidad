#include "persona.hpp"

using namespace std;

Persona::Persona(){ }

Persona::Persona(const Persona& p) : nombre(p.nombre), edad(p.edad), curp(p.curp){ }

Persona::Persona(const std::string& n, const int& e, const std::string& c) : nombre(n), edad(e), curp(c){ }

std::string Persona::getNombre() const{
    return this->nombre;
}

int Persona::getEdad() const{
    return this->edad;
}

std::string Persona::getCurp() const{
    return this->curp;
}

void Persona::setNombre(const std::string& n){
    this->nombre = n;
}

void Persona::setEdad(const int& e){
    this->edad = e;
}

void Persona::setCurp(const std::string& c){
    this->curp = c;
}

std::ostream& operator << (std::ostream& os, const Persona& p){
    os << "Nombre: " << p.nombre << " | Edad: " << p.edad << " | CURP: " << p.curp;

    return os;
}
