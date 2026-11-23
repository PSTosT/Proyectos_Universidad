#ifndef __PERSONA_H__
#define __PERSONA_H__

#include <string>
#include <sstream>
#include "imostrable.h"
#include "name.h"

// Clase base Persona (composicion con Name y realizacion de IMostrable)
class Persona : public IMostrable {
    protected:
        Name nombre;
        int edad;

    public:
        //Constructores y destructor
        Persona();
        Persona(const Name& n, int e);
        Persona(const Persona& other);
        virtual ~Persona();

        //Getters
        Name getNombre() const;
        int getEdad() const;

        //Setters
        void setNombre(const Name& n);
        void setEdad(int e);

        //Metodos virtuales
        virtual std::string obtenerRol() const;
        virtual std::string obtenerFicha() const override;
};

#endif // __PERSONA_H__
