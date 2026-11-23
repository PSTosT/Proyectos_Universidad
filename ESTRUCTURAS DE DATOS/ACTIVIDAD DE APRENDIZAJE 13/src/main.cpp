#include <iostream>
#include "avltreeui.hpp"
int main()
{
    AVLTree<int> myAVLTree;

    AVLTreeUI myAVLTreeUI(myAVLTree);
    myAVLTreeUI.manageAVLTreeUI();

    return 0;
}
