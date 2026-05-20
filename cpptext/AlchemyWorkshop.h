#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <map>

#include "Inventory.h"
#include "Item.h"

using namespace std;

struct PotionRecipe {
    string potionName;
    string ingredient1;
    int count1;
    string ingredient2;
    int count2;

    void PrintInfo() const;
};

class AlchemyWorkshop {

private:
    vector<PotionRecipe> recipes;
    map<string, int> potionStock_;

    const int MAX_STOCK = 3;

public:
    AlchemyWorkshop();

    void ShowAllRecipes() const;
    void SearchByName(string name) const;
    void SearchByIngredient(string ingredient) const;

    bool DispensePotion(string name);
    void ReturnPotion(string name);
    int GetStock(string name) const;

    void OpenMenu(Inventory<Item>& inventory);
};