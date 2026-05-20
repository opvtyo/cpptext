#pragma once
#include <iostream>
#include <vector>

#include "Player.h"
#include "Monster.h"
#include "Item.h"
#include "Inventory.h"
#include "Battle.h"

using namespace std;

class Dungeon {
private:
    int currentRoom;

public:
    Dungeon();

    bool Enter(Player* player, Inventory<Item>& inventory);
};