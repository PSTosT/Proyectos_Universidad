#ifndef __AVLTreeUI_H__
#define __AVLTreeUI_H__
#include "avltree.hpp"
#include <string>
#include <iostream>
#include <chrono>
#include <random>

class AVLTreeUI{
    private:
        AVLTree<int>& AVLTreeref;

        void insertRandom(const int&);
        void showResults();
    
    public:
        AVLTreeUI(AVLTree<int>& AVLTree);
        void manageAVLTreeUI();
    


};

#endif // __AVLTreeUI_H__