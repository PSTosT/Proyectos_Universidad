#ifndef __AVLTree_H__
#define __AVLTree_H__

#include <exception>
#include <string>
#include <functional>
#include <sstream>

template<class T>
class AVLTree {
class Node;


public:
    typedef Node* Position;

    // Clase Excepcion de la AVLTreea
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
        unsigned height = 1; 

    public:
        class Exception : public AVLTree<T>::Exception {
        public:
            using AVLTree<T>::Exception::Exception;
        };

        Node();
        Node(const T&);

        ~Node(); 

        T* getDataPtr();
        T& getData();
        void setDataPtr(T*);
        void setData(const T&);

        AVLTree<T>::Position& getLeft();
        void setLeft(AVLTree<T>::Position&);

        AVLTree<T>::Position& getRight();
        void setRight(AVLTree<T>::Position&);

        unsigned getHeight() const;

        void updateHeight();
    };
    Position root = nullptr;

    void copyAll(const AVLTree<T>::Position&, AVLTree<T>::Position&);

    void delAll(AVLTree<T>::Position&);

    void add(AVLTree<T>::Position&, const T&);

    void del(AVLTree<T>::Position&, const T&);

    AVLTree<T>::Position& find(AVLTree<T>::Position&, const T&);

    AVLTree<T>::Position& getLowest(AVLTree<T>::Position&);

    AVLTree<T>::Position& getHighest(AVLTree<T>::Position&);

    unsigned getHeight(const AVLTree<T>::Position&) const;

    std::string toStringParsePreorder(const AVLTree<T>::Position&);
    std::string toStringParseInorder(const AVLTree<T>::Position&);
    std::string toStringParsePostorder(const AVLTree<T>::Position&);

     //AVL

    int getBalanceFactor(const Position&) const;

    void leftRot(Position&);

    void rightRot(Position&);

    void doBalancing(Position&);

public:
    AVLTree();

    AVLTree(const AVLTree&);

    ~AVLTree();

    bool isEmpty() const;

    void add(const T&);

    void del(const T&);

    void delAll();

    bool isLeaf(const AVLTree<T>::Position&) const;

    AVLTree<T>::Position& getLowest();

    AVLTree<T>::Position& getHighest();

    unsigned getHeight() const;

    AVLTree<T>& operator = (const AVLTree<T>&);

    AVLTree<T>::Position& find(const T&);

    T& retrieve(const AVLTree<T>::Position&);

    std::string toStringParsePreorder();
    std::string toStringParseInorder();
    std::string toStringParsePostorder();

    unsigned getHeightLeft();
    unsigned getHeightRight();


};

template<class T>
AVLTree<T>::Node::Node() { } 
template<class T>
AVLTree<T>::Node::Node(const T& e) : dataPtr(new(std::nothrow) T(e)) { 
    if(this->dataPtr == nullptr){
        throw Exception("Memoria no disponible, Node");
    }
}

template<class T>
AVLTree<T>::Node::~Node() {
    delete this->dataPtr;
}

template<class T>
T* AVLTree<T>::Node::getDataPtr() {
    return this->dataPtr;
}

template<class T>
T& AVLTree<T>::Node::getData() {
    if(this->dataPtr == nullptr) {
        throw Exception("Dato inexistente");
    }
    return *this->dataPtr;
}

template<class T>
void AVLTree<T>::Node::setDataPtr(T* p) { 
    this->dataPtr = p;
}

template<class T>
void AVLTree<T>::Node::setData(const T& e) {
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
typename AVLTree<T>::Position& AVLTree<T>::Node::getLeft() {
    return this->left;
}

template<class T>
void AVLTree<T>::Node::setLeft(AVLTree<T>::Position& p) {
    this->left = p;
}

template<class T>
typename AVLTree<T>::Position& AVLTree<T>::Node::getRight() {
    return this->right;
}

template<class T>
void AVLTree<T>::Node::setRight(AVLTree<T>::Position& p) {
    this->right = p;
}
template<class T>
unsigned AVLTree<T>::Node::getHeight() const{
    return this->height;
}

template<class T>
void AVLTree<T>::Node::updateHeight(){
    unsigned leftHeight(this->left == nullptr ? 0 : this->left->height);
    unsigned rightHeight(this->right == nullptr ? 0 : this->right->height);

    this->height = (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

//Implementacion del arbol binario

template<class T>
void AVLTree<T>::copyAll(const AVLTree<T>::Position& rA, AVLTree<T>::Position& rB){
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
        rB->updateHeight();
}

template<class T>
AVLTree<T>::AVLTree(){ }


template<class T>
void AVLTree<T>::add(AVLTree<T>::Position& r, const T& e){
    if(r == nullptr){
        try{
            r = new Node(e);
        } catch (const std::bad_alloc& ex) {
            throw Exception("Memoria no disponible, add");
        }

        return;
    }

    this->add(e < r->getData() ? r->getLeft() : r->getRight(), e);

    r->updateHeight();

    this->doBalancing(r);
    //Aqui regresa de la recursividad
}

template<class T>
void AVLTree<T>::del(AVLTree<T>::Position& r, const T& e){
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
            r->updateHeight();
            this->doBalancing(r);

            return;
        }

    Position aux(r);

    r = r->getLeft() == nullptr ? r->getRight() : r->getLeft();

    delete aux;
    return;

    }

    this->del(e < r->getData() ? r->getLeft() : r->getRight(), e);

    
    //Sale de la recursividad

    r->updateHeight();
    this->doBalancing(r);
    
}

template<class T>
typename AVLTree<T>::Position& AVLTree<T>::getLowest(Position& r){
    return (r == nullptr or r->getLeft() == nullptr) ? r : this->getLowest(r->getLeft());

}

template<class T>
typename AVLTree<T>::Position& AVLTree<T>::getHighest(Position& r){
    return (r == nullptr or r->getRight() == nullptr) ? r : this->getHighest(r->getRight());

}

template<class T>
unsigned AVLTree<T>::getHeight(const Position& r) const{
    if(r == nullptr){
        return 0;
    }

   return r->getHeight();
}

template<class T>
typename AVLTree<T>::Position& AVLTree<T>::find(AVLTree<T>::Position& r, const T& e){
    if(r == nullptr or r->getData() == e){
        return r;
    }

    return this->find(e < r->getData() ? r->getLeft() : r->getRight(), e);

}

template<class T>
void AVLTree<T>::delAll(Position& r){
    if (r == nullptr) {
        return;
    }
   
    this->delAll(r->getLeft());
    this->delAll(r->getRight());

    delete r;
    
    r = nullptr;
}
template<class T>
std::string AVLTree<T>::toStringParsePreorder(){
    return this->toStringParsePreorder(this->root);
}

template<class T>
std::string AVLTree<T>::toStringParsePreorder(const AVLTree<T>::Position& r){
    if(r == nullptr){
        return "";
    }

    std::string result = std::to_string(r->getData()) + ", "; 
    
    result += this->toStringParsePreorder(r->getLeft());
    result += this->toStringParsePreorder(r->getRight());
    
    return result;
}

template<class T>
std::string AVLTree<T>::toStringParseInorder(){
    return this->toStringParseInorder(this->root);
}

template<class T>
std::string AVLTree<T>::toStringParseInorder(const AVLTree<T>::Position& r){
    if(r == nullptr){
        return "";
    }
    
    std::string result = this->toStringParseInorder(r->getLeft());
    
    result += std::to_string(r->getData()) + ", ";
    result += this->toStringParseInorder(r->getRight());
    
    return result;
}

template<class T>
std::string AVLTree<T>::toStringParsePostorder(){
    return this->toStringParsePostorder(this->root);
}

template<class T>
std::string AVLTree<T>::toStringParsePostorder(const AVLTree<T>::Position& r){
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
AVLTree<T>::AVLTree(const AVLTree& other){
    this->copyAll(other.root, this->root);
}

template<class T>
AVLTree<T>::~AVLTree(){
    this->delAll();
}

template<class T>
bool AVLTree<T>::isEmpty() const{
    return this->root == nullptr;
}

template<class T>
void AVLTree<T>::add(const T& e){
    this->add(this->root, e);
}

template<class T>
void AVLTree<T>::del(const T& e){
    this->del(this->root, e);
}

template<class T>
void AVLTree<T>::delAll(){
    this->delAll(this->root);
}

template<class T>
bool AVLTree<T>::isLeaf(const AVLTree<T>::Position& r) const{
    return r->getLeft() == r->getRight();
}

template<class T>
typename AVLTree<T>::Position& AVLTree<T>::getLowest(){
    return this->getLowest(this->root);
}

template<class T>
typename AVLTree<T>::Position& AVLTree<T>::getHighest(){
    return this->getHighest(this->root);
}

template<class T>
unsigned AVLTree<T>::getHeight() const{
    return this->getHeight(this->root);
}

template<class T>
AVLTree<T>& AVLTree<T>::operator = (const AVLTree<T>& other){
    this->delAll();

    this->copyAll(other.root, this->root);

    return *this;
}

template<class T>
typename AVLTree<T>::Position& AVLTree<T>::find(const T& e){
    return this->find(this->root, e);
}

template<class T>
T& AVLTree<T>::retrieve(const AVLTree<T>::Position& r){
    if (r == nullptr) {
        throw Exception("Posicion invalida, retrieve");
    }
    return r->getData();
}

template<class T>
unsigned AVLTree<T>::getHeightLeft(){
    return this->root == nullptr ? 0 : this->getHeight(this->root->getLeft());
}

template<class T>
unsigned AVLTree<T>::getHeightRight(){
    return this->root == nullptr ? 0 : this->getHeight(this->root->getRight());
}

template<class T>
int AVLTree<T>::getBalanceFactor(const Position& r) const{
    return this->getHeight(r->getRight()) - this->getHeight(r->getLeft());
    }   

template<class T>
void AVLTree<T>::leftRot(Position& r){
    Position aux(r->getRight());

    r->setRight(aux->getLeft());
    aux->setLeft(r);
    r = aux;

    r->getLeft()->updateHeight();
    r->updateHeight();
}

template<class T>
void AVLTree<T>::rightRot(Position& r){
    Position aux(r->getLeft());

    r->setLeft(aux->getRight());
    aux->setRight(r);
    r = aux;

    r->getRight()->updateHeight();
    r->updateHeight();
}

template<class T>
void AVLTree<T>::doBalancing(Position& r){
    switch (this->getBalanceFactor(r))
    {
    case 2: //Se encuentra a la derecha rotar a la izquierda
        if(this->getBalanceFactor(r->getRight()) == -1)  {
            this->rightRot(r->getRight());
        } 
            this->leftRot(r);
        break;
    
    case -2://Se encuentra a la izquierda rotar a la derecha
        if(this->getBalanceFactor(r->getLeft()) == 1)  {
            this->leftRot(r->getLeft());
        } 
            this->rightRot(r);
    break;
    }
}
#endif // __AVLTree_H__