#ifndef __PERSONA_H__
#define __PERSONA_H__

#include <string>
#include <iostream>

class Persona{
private:
    std::string nombre;
    int edad;
    std::string curp;

public:
    Persona();
    Persona(const Persona&);
    Persona(const std::string&, const int&, const std::string&);

    std::string getNombre() const;
    int getEdad() const;
    std::string getCurp() const;

    void setNombre(const std::string&);
    void setEdad(const int&);
    void setCurp(const std::string&);

    friend std::ostream& operator << (std::ostream&, const Persona&);
};

#endif
