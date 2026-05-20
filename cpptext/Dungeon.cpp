#include "Dungeon.h"

Dungeon::Dungeon() {
    currentRoom = 0;
}

bool Dungeon::Enter(Player* player, Inventory<Item>& inventory) {
    vector<Monster> rooms;

    rooms.push_back(Monster("슬라임", 30, 15, 5, "슬라임의 끈적한 젤리", 30));
    rooms.push_back(Monster("고블린", 50, 25, 10, "고블린의 낡은 단검", 80));
    rooms.push_back(Monster("오크", 80, 35, 15, "오크의 가죽 허리띠", 120));

    cout << "\n[ 던전 1층 ]" << endl;

    while (currentRoom < rooms.size()) {
        cout << currentRoom + 1 << "번 방: "
            << rooms[currentRoom].getName()
            << " 등장!" << endl;

        battle(player, rooms[currentRoom], inventory);

        if (player->getHP() <= 0) {
            cout << "\n=== 게임 오버! ===" << endl;
            return false;
        }

        cout << "-> 클리어!" << endl;
        currentRoom++;
    }

    cout << "\n★ 보스방 개방!" << endl;

    Monster dragon("드래곤", 200, 60, 20, "드래곤의 심장", 1000);

    cout << "보스 드래곤 등장! "
        << "(HP 200, 공격력 60, 방어력 20)" << endl;

    battle(player, dragon, inventory);

    if (player->getHP() <= 0) {
        cout << "\n=== 게임 오버! ===" << endl;
        return false;
    }

    cout << "\n드래곤을 처치했습니다!" << endl;
    cout << "=== 게임 클리어! ===" << endl;

    return true;
}