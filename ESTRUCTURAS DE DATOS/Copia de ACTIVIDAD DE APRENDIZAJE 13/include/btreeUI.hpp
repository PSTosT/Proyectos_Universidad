#ifndef __BTREEUI_H__
#define __BTREEUI_H__
#include "btree.hpp"
#include <string>
#include <iostream>
#include <chrono>
#include <random>

class BtreeUI{
    private:
        BTree<int>& btreeref;

        void insertRandom(const int&);
        void showResults();
    
    public:
        BtreeUI(BTree<int>& btree);
        void manageBtreeUI();
    


};

#endif // __BTREEUI_H__