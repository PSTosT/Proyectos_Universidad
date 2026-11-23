#ifndef __CHEF_H__
#define __CHEF_H__

#include <string>
#include <sstream>
#include "persona.h"

// Clase derivada Chef (hereda de Persona)
class Chef : public Persona {
    private:
        std::string especialidad;
        int aniosExperiencia;

    public:
        //Constructores y destructor
        Chef();
        Chef(const Name& n, int e, const std::string& esp, int exp);
        Chef(const Chef& other);
        virtual ~Chef();

        //Getters
        std::string getEspecialidad() const;
        int getAniosExperiencia() const;

        //Setters
        void setEspecialidad(const std::string& esp);
        void setAniosExperiencia(int exp);

        //Metodos sobrescritos (polimorfismo)
        std::string obtenerRol() const override;
        std::string obtenerFicha() const override;

        std::string toString() const;

        //Sobrecarga de operadores
        Chef& operator=(const Chef& other);
        bool operator==(const Chef& other) const;

        //Serializacion
        std::string serialize(const char& delim = '*') const;
        void deserialize(const std::string& str, const char& delim = '*');
};

// Funcion para probar polimorfismo desde la clase base Persona
std::string consultarAutorPolimorfico(const Persona& persona);

#endif // __CHEF_H__
