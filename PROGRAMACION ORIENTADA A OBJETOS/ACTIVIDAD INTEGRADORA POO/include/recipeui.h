#ifndef __RECIPEUI_H__
#define __RECIPEUI_H__

#include "recipe.h"
#include "ingredient.h"
#include "ingredientui.h"
#include "name.h"
#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <algorithm>

class RecipeUI {
    private:
        std::vector<Recipe>& recipeListRef;

        void enterToContinue();
        void clearScreen();

        void addRecipe();
        void showRecipe();
        void findRecipe();
        void deleteRecipe();
        void deleteAllRecipes();
        void modifyRecipe();
        void sortRecipe();
        void writeToDisk();
        void readFromDisk();

    public:
        RecipeUI(std::vector<Recipe>& list);
        void manageRecipes();
};

#endif // __RECIPEUI_H__
