#include "Archer.h"
#include "Monster.h"

Archer::Archer(string name, int hp, int mp, int power, int defence)
    : Player(name, hp, mp, power, defence) {
    job = "궁수";
    this->defence += 30;
}

void Archer::attack(Monster* monster) {
    int damage = (power - monster->getDefence()) / 3;

    if (damage <= 0) {
        damage = 1;
    }

    for (int i = 0; i < 3; i++) {
        monster->setHP(monster->getHP() - damage);
    }

    cout << "[궁수] 화살을 쏜다! -> "
        << monster->getName() << "에게 "
        << damage << " 데미지! (x3)" << endl;
}