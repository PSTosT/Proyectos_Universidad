#include <vector>
#include "recipe.h"
#include "recipeui.h"

using namespace std;

int main(void) {
    vector<Recipe> miListaDeRecetas;

    RecipeUI ui(miListaDeRecetas);
    ui.manageRecipes();

    return 0;
}
