#include "Magician.h"
#include "Monster.h"

Magician::Magician(string name, int hp, int mp, int power, int defence)
    : Player(name, hp, mp, power, defence) {

    job = "마법사";

    maxMP += 30;
    mp += 30;
}

void Magician::attack(Monster* monster) {

    int damage = power - monster->getDefence();

    if (damage <= 0) {
        damage = 1;
    }

    int beforeHP = monster->getHP();
    int afterHP = beforeHP - damage;

    monster->setHP(afterHP);

    cout << "[마법사] 파이어볼 발사! -> "
        << monster->getName()
        << "에게 "
        << damage
        << " 데미지!" << endl;
}