#pragma once
#include <iostream>
#include <string>
#include <map>

using namespace std;

class PotionStock {
private:
    map<string, int> potionStock_;
    const int MAX_STOCK = 3;

public:
    void AddRecipe(string name);
    void DispensePotion(string name);
    void ReturnPotion(string name);
    int GetStock(string name);
};