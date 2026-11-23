#ifndef __IMOSTRABLE_H__
#define __IMOSTRABLE_H__

#include <string>

// Interfaz para demostrar abstraccion y realizacion
class IMostrable {
    public:
        virtual std::string obtenerFicha() const = 0;
        virtual ~IMostrable() = default;
};

#endif // __IMOSTRABLE_H__
