#include "Player.h"

Player::Player(string name, int hp, int mp, int power, int defence) {
    this->name = name;
    this->job = "없음";
    this->level = 1;

    this->hp = hp;
    this->mp = mp;
    this->maxHP = hp;
    this->maxMP = mp;

    this->power = power;
    this->defence = defence;

    this->exp = 0;
    this->maxExp = 100;
}

string Player::getName() {
    return name;
}

string Player::getJob() {
    return job;
}

int Player::getHP() {
    return hp;
}

void Player::setHP(int hp) {
    this->hp = hp;
}

int Player::getMP() {
    return mp;
}

void Player::setMP(int mp) {
    this->mp = mp;
}

int Player::getPower() {
    return power;
}

int Player::getDefence() {
    return defence;
}

void Player::setJob(string job) {
    this->job = job;
}

void Player::printPlayerStatus() {
    cout << "------------------------------------" << endl;
    cout << "닉네임: " << name << " | 직업: " << job << " | Lv." << level << endl;
    cout << "EXP: " << exp << "/" << maxExp << endl;
    cout << "HP: " << hp << "/" << maxHP
        << " | MP: " << mp << "/" << maxMP
        << " | 공격력: " << power
        << " | 방어력: " << defence << endl;
    cout << "------------------------------------" << endl;
}

int Player::getMaxHP() {
    return maxHP;
}

int Player::getMaxMP() {
    return maxMP;
}

void Player::addExp(int amount) {
    exp += amount;

    cout << "  -> 경험치 +" << amount << " 획득! "
        << "(현재 경험치: " << exp << "/" << maxExp << ")" << endl;

    if (exp >= maxExp) {
        levelUp();
    }
}

void Player::levelUp() {
    int beforeLevel = level;

    level++;
    exp = 0;
    maxExp += 50;

    maxHP += 10;
    maxMP += 5;
    hp += 10;
    mp += 5;
    power += 5;

    cout << "  -> 레벨 업! Lv." << beforeLevel << " -> Lv." << level << endl;
    cout << "  -> HP +10, MP +5, 공격력 +5 증가!" << endl;
}