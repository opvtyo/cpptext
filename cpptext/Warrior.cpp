#include "Warrior.h"
#include "Monster.h"

Warrior::Warrior(string name, int hp, int mp, int power, int defence)
    : Player(name, hp, mp, power, defence) {

    job = "전사";

    maxHP += 30;
    hp += 30;
}

void Warrior::attack(Monster* monster) {

    int damage = power - monster->getDefence();

    if (damage <= 0) {
        damage = 1;
    }

    int beforeHP = monster->getHP();
    int afterHP = beforeHP - damage;

    monster->setHP(afterHP);

    cout << "[전사] 장검을 휘두른다! -> "
        << monster->getName()
        << "에게 "
        << damage
        << " 데미지!" << endl;
}