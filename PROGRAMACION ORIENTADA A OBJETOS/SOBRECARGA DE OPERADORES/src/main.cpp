#include <iostream>
#include "persona.hpp"

using namespace std;

int main(void){
    Persona persona1("Diego Ruelas", 20, "RUBD060315HJCLRN01");
    Persona persona2("Ana Lopez", 22, "LOPA040821MJCLRN02");

    cout << persona1 << endl;
    cout << persona2 << endl;

    return 0;
}
