#include "Thief.h"
#include "Monster.h"

Thief::Thief(string name, int hp, int mp, int power, int defence)
    : Player(name, hp, mp, power, defence) {
    job = "도적";
    this->power += 30;
}

void Thief::attack(Monster* monster) {
    int damage = (power - monster->getDefence()) / 5;

    if (damage <= 0) {
        damage = 1;
    }

    for (int i = 0; i < 5; i++) {
        monster->setHP(monster->getHP() - damage);
    }

    cout << "[도적] 단검을 찌른다! -> "
        << monster->getName() << "에게 "
        << damage << " 데미지! (x5)" << endl;
}