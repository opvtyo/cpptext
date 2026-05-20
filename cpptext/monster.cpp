#include "Monster.h"

Monster::Monster(string name, int hp, int power, int defence, string dropItemName, int dropItemPrice) {
    this->name = name;
    this->hp = hp;
    this->power = power;
    this->defence = defence;
    this->dropItemName = dropItemName;
    this->dropItemPrice = dropItemPrice;
}

string Monster::getName() {
    return name;
}

int Monster::getHP() {
    return hp;
}

void Monster::setHP(int hp) {
    this->hp = hp;
}

int Monster::getPower() {
    return power;
}

int Monster::getDefence() {
    return defence;
}

string Monster::getDropItemName() {
    return dropItemName;
}

int Monster::getDropItemPrice() {
    return dropItemPrice;
}

void Monster::attack(Player* player) {
    cout << "\n--- 몬스터 턴 ---" << endl;
    cout << name << "이(가) 공격합니다!" << endl;

    int damage = power - player->getDefence();

    if (damage <= 0) {
        damage = 1;
    }

    int beforeHP = player->getHP();
    int afterHP = beforeHP - damage;

    player->setHP(afterHP);

    cout << player->getName() << "에게 " << damage << " 데미지!" << endl;
    cout << player->getName() << " HP: " << beforeHP << " -> " << afterHP;

    if (afterHP <= 0) {
        cout << " (사망)";
    }

    cout << endl;
}