#ifndef __BTREE_H__
#define __BTREE_H__

#include <exception>
#include <string>
#include <functional>
#include <sstream>

template<class T>
class BTree {
class Node;


public:
    typedef Node* Position;

    // Clase Excepcion de la BTreea
    class Exception : public std::exception {
    private:
        std::string msg;
    public:
        Exception() noexcept : msg("Error indefinido") { }
        Exception(const Exception& ex) noexcept : msg(ex.msg) { }
        Exception(const std::string& m) : msg(m) { }
        Exception& operator=(const Exception& ex) noexcept {
            msg = ex.msg;
            return *this;
        }
        virtual ~Exception() { }
        virtual const char* what() const noexcept {
            return msg.c_str();
        }
    };

private:
    // Clase NODO
    class Node {
    private:
        T* dataPtr = nullptr;
        Position left = nullptr;
        Position right = nullptr;

    public:
        class Exception : public BTree<T>::Exception {
        public:
            using BTree<T>::Exception::Exception;
        };

        Node();
        Node(const T&);

        ~Node(); 

        T* getDataPtr();
        T& getData();
        void setDataPtr(T*);
        void setData(const T&);

        BTree<T>::Position& getLeft();
        void setLeft(BTree<T>::Position&);

        BTree<T>::Position& getRight();
        void setRight(BTree<T>::Position&);
    };
    Position root = nullptr;

    void copyAll(const BTree<T>::Position&, BTree<T>::Position&);

    void delAll(BTree<T>::Position&);

    void add(BTree<T>::Position&, const T&);

    void del(BTree<T>::Position&, const T&);

    BTree<T>::Position& find(const BTree<T>::Position&, const T&);

    BTree<T>::Position& getLowest(BTree<T>::Position&);

    BTree<T>::Position& getHighest(BTree<T>::Position&);

    unsigned getHeight(const BTree<T>::Position&);

    std::string toStringParsePreorder(const BTree<T>::Position&);
    std::string toStringParseInorder(const BTree<T>::Position&);
    std::string toStringParsePostorder(const BTree<T>::Position&);

public:
    BTree();

    BTree(const BTree&);

    ~BTree();

    bool isEmpty() const;

    void add(const T&);

    void del(const T&);

    void delAll();

    bool isLeaf(const BTree<T>::Position&) const;

    BTree<T>::Position& getLowest();

    BTree<T>::Position& getHighest();

    unsigned getHeight();

    BTree<T>& operator = (const BTree<T>&);

    BTree<T>::Position& find(const T&);

    T& retrieve(const BTree<T>::Position&);

    std::string toStringParsePreorder();
    std::string toStringParseInorder();
    std::string toStringParsePostorder();

    unsigned getHeightLeft();
    unsigned getHeightRight();
};

template<class T>
BTree<T>::Node::Node() { } 
template<class T>
BTree<T>::Node::Node(const T& e) : dataPtr(new(std::nothrow) T(e)) { 
    if(this->dataPtr == nullptr){
        throw Exception("Memoria no disponible, Node");
    }
}

template<class T>
BTree<T>::Node::~Node() {
    delete this->dataPtr;
}

template<class T>
T* BTree<T>::Node::getDataPtr() {
    return this->dataPtr;
}

template<class T>
T& BTree<T>::Node::getData() {
    if(this->dataPtr == nullptr) {
        throw Exception("Dato inexistente");
    }
    return *this->dataPtr;
}

template<class T>
void BTree<T>::Node::setDataPtr(T* p) { 
    this->dataPtr = p;
}

template<class T>
void BTree<T>::Node::setData(const T& e) {
    if(this->dataPtr == nullptr) {
        try {
            this->dataPtr = new T(e);
        } catch (const std::bad_alloc& ex) {
            throw Exception("Memoria insuficiente");
        }
        return;
    }
    *this->dataPtr = e;
}

template<class T>
typename BTree<T>::Position& BTree<T>::Node::getLeft() {
    return this->left;
}

template<class T>
void BTree<T>::Node::setLeft(BTree<T>::Position& p) {
    this->left = p;
}

template<class T>
typename BTree<T>::Position& BTree<T>::Node::getRight() {
    return this->right;
}

template<class T>
void BTree<T>::Node::setRight(BTree<T>::Position& p) {
    this->right = p;
}

//Implementacion del arbol binario

template<class T>
void BTree<T>::copyAll(const BTree<T>::Position& rA, BTree<T>::Position& rB){
    if (rA == nullptr) {
            return;
        }
        
        try {
            rB = new Node(rA->getData());
        } catch (const std::bad_alloc& ex) {
            throw Exception("Memoria no disponible, copyAll");
        }

        this->copyAll(rA->getLeft(), rB->getLeft());
        this->copyAll(rA->getRight(), rB->getRight());
}

template<class T>
BTree<T>::BTree(){

}


template<class T>
void BTree<T>::add(BTree<T>::Position& r, const T& e){
    if(r == nullptr){
        try{
            r = new Node(e);
        } catch (const std::bad_alloc& ex) {
            throw Exception("Memoria no disponible, add");
        }

        return;
    }

    this->add(e < r->getData() ? r->getLeft() : r->getRight(), e);

    //Aqui regresa de la recursividad
}

template<class T>
void BTree<T>::del(BTree<T>::Position& r, const T& e){
    if(r == nullptr){
        return;
    }
    if(e == r->getData()){
        if(this->isLeaf(r)){ //Hoja
            delete r;

            r = nullptr;

            return;
        }

        if(r->getLeft() != nullptr and r->getRight() != nullptr ){ //Cuando tiene dos hijos
            r->setData(this->getHighest(r->getLeft())->getData());

            this->del(r->getLeft(), r->getData());

            //Sale del ultimo llamado

            return;
        }

    Position aux(r);

    r = r->getLeft() == nullptr ? r->getRight() : r->getLeft();

    delete aux;
    return;

    }

    this->del(e < r->getData() ? r->getLeft() : r->getRight(), e);

    
    //Sale de la recursividad
    
}

template<class T>
typename BTree<T>::Position& BTree<T>::getLowest(Position& r){
    return (r == nullptr or r->getLeft() == nullptr) ? r : this->getLowest(r->getLeft());

}

template<class T>
typename BTree<T>::Position& BTree<T>::getHighest(Position& r){
    return (r == nullptr or r->getRight() == nullptr) ? r : this->getHighest(r->getRight());

}

template<class T>
unsigned BTree<T>::getHeight(const Position& r){
    if(r == nullptr){
        return 0;
    }

    unsigned leftHeight(this->getHeight(r->getLeft()));
    unsigned rightHeight(this->getHeight(r->getRight()));

    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

template<class T>
typename BTree<T>::Position& BTree<T>::find(const BTree<T>::Position& r, const T& e){
    if(r == nullptr or r->getData() == e){
        return r;
    }

    return this->find(e < r->getData() ? r->getLeft() : r->getRight(), e);

}

template<class T>
void BTree<T>::delAll(Position& r){
    if (r == nullptr) {
        return;
    }
   
    this->delAll(r->getLeft());
    this->delAll(r->getRight());

    delete r;
    
    r = nullptr;
}
template<class T>
std::string BTree<T>::toStringParsePreorder(){
    return this->toStringParsePreorder(this->root);
}

template<class T>
std::string BTree<T>::toStringParsePreorder(const BTree<T>::Position& r){
    if(r == nullptr){
        return "";
    }

    std::string result = std::to_string(r->getData()) + ", "; 
    
    result += this->toStringParsePreorder(r->getLeft());
    result += this->toStringParsePreorder(r->getRight());
    
    return result;
}

template<class T>
std::string BTree<T>::toStringParseInorder(){
    return this->toStringParseInorder(this->root);
}

template<class T>
std::string BTree<T>::toStringParseInorder(const BTree<T>::Position& r){
    if(r == nullptr){
        return "";
    }
    
    std::string result = this->toStringParseInorder(r->getLeft());
    
    result += std::to_string(r->getData()) + ", ";
    result += this->toStringParseInorder(r->getRight());
    
    return result;
}

template<class T>
std::string BTree<T>::toStringParsePostorder(){
    return this->toStringParsePostorder(this->root);
}

template<class T>
std::string BTree<T>::toStringParsePostorder(const BTree<T>::Position& r){
    if(r == nullptr){
        return "";
    }
    
    std::string result = this->toStringParsePostorder(r->getLeft());
    
    result += this->toStringParsePostorder(r->getRight());
    result += std::to_string(r->getData()) + ", ";
    
    return result;
}

//parte publica

template<class T>
BTree<T>::BTree(const BTree& other){
    this->copyAll(other.root, this->root);
}

template<class T>
BTree<T>::~BTree(){
    this->delAll();
}

template<class T>
bool BTree<T>::isEmpty() const{
    return this->root == nullptr;
}

template<class T>
void BTree<T>::add(const T& e){
    this->add(this->root, e);
}

template<class T>
void BTree<T>::del(const T& e){
    this->del(this->root, e);
}

template<class T>
void BTree<T>::delAll(){
    this->delAll(this->root);
}

template<class T>
bool BTree<T>::isLeaf(const BTree<T>::Position& r) const{
    return r->getLeft() == r->getRight();
}

template<class T>
typename BTree<T>::Position& BTree<T>::getLowest(){
    return this->getLowest(this->root);
}

template<class T>
typename BTree<T>::Position& BTree<T>::getHighest(){
    return this->getHighest(this->root);
}

template<class T>
unsigned BTree<T>::getHeight(){
    return this->getHeight(this->root);
}

template<class T>
BTree<T>& BTree<T>::operator = (const BTree<T>& other){
    this->delAll();

    this->copyAll(other.root, this->root);

    return *this;
}

template<class T>
typename BTree<T>::Position& BTree<T>::find(const T& e){
    return this->find(this->root, e);
}

template<class T>
T& BTree<T>::retrieve(const BTree<T>::Position& r){
    if (r == nullptr) {
        throw Exception("Posicion invalida, retrieve");
    }
    return r->getData();
}

template<class T>
unsigned BTree<T>::getHeightLeft(){
    return this->root == nullptr ? 0 : this->getHeight(this->root->getLeft());
}

template<class T>
unsigned BTree<T>::getHeightRight(){
    return this->root == nullptr ? 0 : this->getHeight(this->root->getRight());
}
#endif // __BTREE_H__