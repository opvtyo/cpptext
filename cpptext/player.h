#pragma once
#include <iostream>
#include <string>
using namespace std;

class Monster;

// Player 추상 클래스
class Player {
protected:
    string name;
    string job;
    int level;
    int hp;
    int mp;
    int power;
    int defence;
    int exp;
    int maxExp;



public:
    Player(string name, int hp, int mp, int power, int defence);

    string getName();
    string getJob();

    int getHP();
    void setHP(int hp);

    int getMP();
    void setMP(int mp);

    int getPower();
    int getDefence();

    void setJob(string job);

    void printPlayerStatus();

    virtual void attack(Monster* monster) = 0;
    virtual ~Player() {}

    int getMaxHP();
    int getMaxMP();

    void addExp(int amount);
    void levelUp();

    int maxHP;
    int maxMP;

};