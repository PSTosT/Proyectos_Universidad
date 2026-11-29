#ifndef __INGREDIENTUI_H__
#define __INGREDIENTUI_H__

#include "ingredient.h"
#include <vector>
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <algorithm>

class IngredientUI {
    private:
        std::vector<Ingredient>& ingredientListRef;
        void enterToContinue();
        void clearScreen();
        void addIngredient();
        void deleteIngredient();
        void modifyQuantity();
        void deleteAllIngredients();
        void showIngredients();

    public:
        IngredientUI(std::vector<Ingredient>& list);
        void manageIngredient();
};

#endif // __INGREDIENTUI_H__
