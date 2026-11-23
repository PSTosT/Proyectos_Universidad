#include "btreeUI.hpp"

using namespace std;

void BtreeUI::insertRandom(const int& size){

    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    default_random_engine generator(seed);
    uniform_int_distribution<int> distribution(0, 100000);
    auto randomIntGenerator = bind(distribution, generator);

    cout << "Generando valores :" << endl;
    for (int i = 0; i < size; i++)
    {   
        int value = randomIntGenerator();
        cout << value << ", ";
        this->btreeref.add(value);
    }
    cout << endl << endl;
}

void BtreeUI::showResults(){
    cout << "Recorrido en PreOrder :" << endl << this->btreeref.toStringParsePreorder() << endl << endl;

    cout << "Recorrido en InOrder :" << endl << this->btreeref.toStringParseInorder() << endl << endl;

    cout << "Recorrido en PostOrder :" << endl << this->btreeref.toStringParsePostorder() << endl << endl;

    cout << "Elemento menor : " << this->btreeref.retrieve(this->btreeref.getLowest()) << endl;

    cout << "Elemento mayor : " << this->btreeref.retrieve(this->btreeref.getHighest()) << endl;

    cout << "Altura subarbol izquierdo : " << this->btreeref.getHeightLeft() << endl;

    cout << "Altura subarbol derecho : " << this->btreeref.getHeightRight() << endl;

}

BtreeUI::BtreeUI(BTree<int>& btree) : btreeref(btree) {   }

void BtreeUI::manageBtreeUI(){
    int size;

    cout << "Bienvenido a tu arbol de busqueda binario" << endl;
    cout << "Ingresa una cantidad de valores a ingresar" << endl;
    cin >> size;
    cin.ignore();

    insertRandom(size);

    showResults();

    return;
}
