#include <iostream>
class Figura {
public:
    //double calcularArea() const { return 0.0; }
    ~Figura() { std::cout << "Figura destruida\n"; }
};
class Circulo : public Figura {
    double radio;
    int* datos = new int[16]{};
public:
    Circulo(double r) : radio(r) {}
    double calcularArea() const {
        return 3.141592653589793 * radio * radio;
    }
    ~Circulo() {
        delete[] datos;
        std::cout << "Circulo destruido\n";
    }
};
class Rectangulo : public Figura {
    double base, altura;
    int* datos = new int[16]{};
public:
    Rectangulo(double b, double a) : base(b), altura(a) {}
    double calcularArea() const {
        return base * altura;
    }
    ~Rectangulo() {
        delete[] datos;
        std::cout << "Rectangulo destruido\n";
    }
};
int main() {
    Figura* ptr;
    ptr = new Circulo(5);
    std::cout << ptr->calcularArea() << "\n";
    delete ptr;
}