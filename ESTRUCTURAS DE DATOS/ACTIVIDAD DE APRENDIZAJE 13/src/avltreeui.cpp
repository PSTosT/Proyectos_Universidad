#include "avltreeui.hpp"
using namespace std;

void AVLTreeUI::insertRandom(const int& size){

    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    default_random_engine generator(seed);
    uniform_int_distribution<int> distribution(0, 100000);
    auto randomIntGenerator = bind(distribution, generator);

    cout << "Generando valores :" << endl;
    for (int i = 0; i < size; i++)
    {   
        int value = randomIntGenerator();
        cout << value << ", ";
        this->AVLTreeref.add(value);
    }
    cout << endl << endl;
}

void AVLTreeUI::showResults(){
    cout << "Recorrido en PreOrder :" << endl << this->AVLTreeref.toStringParsePreorder() << endl << endl;

    cout << "Recorrido en InOrder :" << endl << this->AVLTreeref.toStringParseInorder() << endl << endl;

    cout << "Recorrido en PostOrder :" << endl << this->AVLTreeref.toStringParsePostorder() << endl << endl;

    cout << "Elemento menor : " << this->AVLTreeref.retrieve(this->AVLTreeref.getLowest()) << endl;

    cout << "Elemento mayor : " << this->AVLTreeref.retrieve(this->AVLTreeref.getHighest()) << endl;

    cout << "Altura del arbol : " << this->AVLTreeref.getHeight() << endl;

    cout << "Altura subarbol izquierdo : " << this->AVLTreeref.getHeightLeft() << endl;

    cout << "Altura subarbol derecho : " << this->AVLTreeref.getHeightRight() << endl;

}

AVLTreeUI::AVLTreeUI(AVLTree<int>& AVLTree) : AVLTreeref(AVLTree) {   }

void AVLTreeUI::manageAVLTreeUI(){
    int size;

    cout << "Bienvenido a tu arbol de busqueda binario" << endl;
    cout << "Ingresa una cantidad de valores a ingresar" << endl;
    cin >> size;
    cin.ignore();

    insertRandom(size);

    showResults();

    return;
}
