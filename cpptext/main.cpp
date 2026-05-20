#include <iostream>
#include <string>
#include <vector>

#include "Player.h"
#include "Warrior.h"
#include "Magician.h"
#include "Thief.h"
#include "Archer.h"
#include "Monster.h"
#include "Battle.h"
#include "Item.h"
#include "AlchemyWorkshop.h"
#include "Inventory.h"
#include "Dungeon.h"

using namespace std;

void setPotion(int count, int* p_HPPotion, int* p_MPPotion) {
    *p_HPPotion = count;
    *p_MPPotion = count;
}


void printStatus(string name, int stat[]) {
    cout << "====================================" << endl;
    cout << "  " << name << " 의 현재 능력치" << endl;
    cout << "====================================" << endl;
    cout << "HP: " << stat[0] << "    MP: " << stat[1] << endl;
    cout << "공격력: " << stat[2] << "    방어력: " << stat[3] << endl;
    cout << "====================================" << endl;
}


int main() {
    const int SIZE = 4;
    int stat[SIZE] = { 0 };
    string name;

    Inventory<Item> inventory(10);
    Dungeon dungeon;
    bool isQuit = false;
    AlchemyWorkshop workshop;

    Player* player = nullptr;

    cout << "===========================================" << endl;
    cout << "   [ 던전 탈출 텍스트 RPG ]" << endl;
    cout << "===========================================" << endl;

    cout << "용사의 이름을 입력해주세요: ";
    cin >> name;

    while (true) {
        cout << "\nHP와 MP를 입력해주세요: ";
        cin >> stat[0] >> stat[1];

        if (stat[0] > 50 && stat[1] > 50) {
            break;
        }

        cout << "HP나 MP의 값이 너무 작습니다. 다시 입력해주세요." << endl;
    }

    while (true) {
        cout << "공격력과 방어력을 입력해주세요: ";
        cin >> stat[2] >> stat[3];

        if (stat[2] > 0 && stat[3] > 0) {
            break;
        }

        cout << "공격력이나 방어력이 너무 작습니다. 다시 입력해주세요." << endl;
    }



    printStatus(name, stat);

    int jobChoice;

    cout << "\n< 전직 시스템 >" << endl;
    cout << name << "님, 직업을 선택해주세요!" << endl;
    cout << "1. 전사   2. 마법사   3. 도적   4. 궁수" << endl;
    cout << "선택: ";
    cin >> jobChoice;

    switch (jobChoice) {
    case 1:
        player = new Warrior(name, stat[0], stat[1], stat[2], stat[3]);
        cout << "* 전사로 전직하였습니다. (HP +30)" << endl;
        break;

    case 2:
        player = new Magician(name, stat[0], stat[1], stat[2], stat[3]);
        cout << "* 마법사로 전직하였습니다. (MP +30)" << endl;
        break;

    case 3:
        player = new Thief(name, stat[0], stat[1], stat[2], stat[3]);
        cout << "* 도적으로 전직하였습니다. (공격력 +30)" << endl;
        break;

    case 4:
        player = new Archer(name, stat[0], stat[1], stat[2], stat[3]);
        cout << "* 궁수로 전직하였습니다. (방어력 +30)" << endl;
        break;

    default:
        cout << "잘못된 입력입니다. 기본 직업 전사로 전직합니다." << endl;
        player = new Warrior(name, stat[0], stat[1], stat[2], stat[3]);
        cout << "* 전사로 전직하였습니다. (HP +30)" << endl;
        break;
    }

    int HPPotion = 0;
    int MPPotion = 0;

    setPotion(5, &HPPotion, &MPPotion);

    cout << "* HP 포션 " << HPPotion << "개, MP 포션 "
        << MPPotion << "개가 기본 지급되었습니다." << endl;

    while (!isQuit) {
        int menuChoice;

        cout << "\n=== 메인 메뉴 ===" << endl;
        cout << "1. 던전 입장" << endl;
        cout << "2. 인벤토리 확인" << endl;
        cout << "3. 포션 제작소" << endl;
        cout << "0. 게임 종료" << endl;
        cout << "\n선택: ";
        cin >> menuChoice;

        switch (menuChoice) {
        case 1: {
            bool gameClear = dungeon.Enter(player, inventory);

            if (gameClear || player->getHP() <= 0) {
                isQuit = true;
            }

            break;
        }

        case 2:
            cout << "\n[ 인벤토리 ("
                << inventory.GetSize() << "/"
                << inventory.GetCapacity() << ") ]" << endl;

            inventory.SortItems();
            inventory.PrintAllItems();
            break;
        
        case 3:
            workshop.OpenMenu(inventory);
            break;

        case 0:
            cout << "게임을 종료합니다." << endl;
            isQuit = true;
            break;

        default:
            cout << "잘못된 입력입니다." << endl;
            break;
        }
    }


    delete player;
    player = nullptr;

    return 0;
}
