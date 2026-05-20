#include "Battle.h"
#include <iostream>
#include <algorithm>

using namespace std;

void battle(Player* player, Monster& monster, Inventory<Item>& inventory) {
    cout << "\n[ 전투 시작! ] "
        << player->getName() << "(" << player->getJob() << ")"
        << " vs " << monster.getName() << endl;

    while (player->getHP() > 0 && monster.getHP() > 0) {
        cout << "\n--- 플레이어 턴 ---" << endl;
        cout << "1. 공격" << endl;
        cout << "2. 아이템 사용" << endl;
        cout << "선택: ";

        int battleChoice;
        cin >> battleChoice;

        if (battleChoice == 1) {
            int beforeHP = monster.getHP();

            player->attack(&monster);

            int afterHP = monster.getHP();

            cout << monster.getName() << " HP: "
                << beforeHP << " -> " << afterHP;

            if (afterHP <= 0) {
                cout << " (사망)";
            }

            cout << endl;
        }
        else if (battleChoice == 2) {
            if (inventory.GetSize() == 0) {
                cout << "인벤토리가 비어 있습니다." << endl;
            }
            else {
                cout << "\n[ 인벤토리 ]" << endl;
                inventory.PrintAllItems();

                int itemChoice;
                cout << "사용할 아이템 번호: ";
                cin >> itemChoice;

                int index = itemChoice - 1;

                if (index < 0 || index >= inventory.GetSize()) {
                    cout << "잘못된 아이템 번호입니다." << endl;
                }
                else {
                    Item item = inventory.GetItem(index);

                    if (item.name == "HP포션") {
                        int beforeHP = player->getHP();
                        int afterHP = min(player->getHP() + 50, player->getMaxHP());

                        player->setHP(afterHP);

                        cout << "* HP 포션 사용! HP 50 회복 ("
                            << beforeHP << " -> " << afterHP << ")" << endl;

                        inventory.RemoveAt(index);
                    }
                    else if (item.name == "MP포션") {
                        int beforeMP = player->getMP();
                        int afterMP = min(player->getMP() + 50, player->getMaxMP());

                        player->setMP(afterMP);

                        cout << "* MP 포션 사용! MP 50 회복 ("
                            << beforeMP << " -> " << afterMP << ")" << endl;

                        inventory.RemoveAt(index);
                    }
                    else {
                        cout << "지금 사용할 수 없는 아이템입니다." << endl;
                    }
                }
            }
        }
        else {
            cout << "잘못된 입력입니다. 턴을 넘깁니다." << endl;
        }

        if (monster.getHP() <= 0) {
            break;
        }

        monster.attack(player);
    }

    if (player->getHP() > 0) {
        cout << "\n★ 전투 승리!" << endl;
        cout << "  -> " << monster.getDropItemName() << " 획득!" << endl;

        Item droppedItem;
        droppedItem.name = monster.getDropItemName();
        droppedItem.price = monster.getDropItemPrice();

        inventory.AddItem(droppedItem);

        cout << "  -> 인벤토리에 저장되었습니다." << endl;

        player->addExp(30);
    }
    else {
        cout << "\n★ 전투 패배..." << endl;
    }
}