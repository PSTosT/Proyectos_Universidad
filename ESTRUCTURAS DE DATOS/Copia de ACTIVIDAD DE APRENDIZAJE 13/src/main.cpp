#include <iostream>
#include "btreeUI.hpp"
int main()
{
    BTree<int> myBtree;

    BtreeUI myBtreeUI(myBtree);
    myBtreeUI.manageBtreeUI();

    return 0;
}
