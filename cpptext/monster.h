#pragma once
#include <iostream>
#include <string>
#include "Player.h"
using namespace std;

class Monster {
private:
    string name;
    int hp;
    int power;
    int defence;
    string dropItemName;
    int dropItemPrice;

public:
    Monster(string name, int hp, int power, int defence, string dropItemName, int dropItemPrice);

    string getName();
    int getHP();
    void setHP(int hp);

    int getPower();
    int getDefence();

    string getDropItemName();
    int getDropItemPrice();

    void attack(Player* player);
};