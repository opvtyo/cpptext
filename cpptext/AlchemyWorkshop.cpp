#include "AlchemyWorkshop.h"

void PotionRecipe::PrintInfo() const {
    cout << potionName << ": "
        << ingredient1 << " x" << count1 << ", "
        << ingredient2 << " x" << count2 << endl;
}

AlchemyWorkshop::AlchemyWorkshop() {
    recipes.push_back({ "HP포션", "허브", 1, "맑은물", 1 });
    recipes.push_back({ "MP포션", "마나꽃", 1, "맑은물", 1 });
    recipes.push_back({ "스태미나포션", "허브", 1, "베리", 1 });

    for (const PotionRecipe& recipe : recipes) {
        potionStock_[recipe.potionName] = 3;
    }
}

void AlchemyWorkshop::ShowAllRecipes() const {
    cout << "\n[ 전체 레시피 ]" << endl;

    for (const PotionRecipe& recipe : recipes) {
        cout << "-> ";
        recipe.PrintInfo();
    }
}

void AlchemyWorkshop::SearchByName(string name) const {
    for (const PotionRecipe& recipe : recipes) {
        if (recipe.potionName == name) {
            cout << "-> ";
            recipe.PrintInfo();
            return;
        }
    }

    cout << "찾을 수 없습니다." << endl;
}

void AlchemyWorkshop::SearchByIngredient(string ingredient) const {
    int foundCount = 0;

    for (const PotionRecipe& recipe : recipes) {
        if (recipe.ingredient1 == ingredient || recipe.ingredient2 == ingredient) {
            cout << "-> " << recipe.potionName << " ("
                << recipe.ingredient1 << " x" << recipe.count1 << ", "
                << recipe.ingredient2 << " x" << recipe.count2 << ")" << endl;

            foundCount++;
        }
    }

    if (foundCount == 0) {
        cout << "찾을 수 없습니다." << endl;
    }
    else {
        cout << "총 " << foundCount << "개의 레시피를 찾았습니다." << endl;
    }
}

void AlchemyWorkshop::OpenMenu(Inventory<Item>& inventory) {
    int choice;
    string keyword;

    while (true) {
        cout << "\n=== 포션 제작소 ===" << endl;
        cout << "1. 전체 레시피 보기" << endl;
        cout << "2. 포션 이름으로 검색" << endl;
        cout << "3. 재료로 검색" << endl;
        cout << "4. HP포션 지급" << endl;
        cout << "5. MP포션 지급" << endl;
        cout << "0. 돌아가기" << endl;
        cout << "\n선택: ";
        cin >> choice;

        switch (choice) {
        case 1:
            ShowAllRecipes();
            break;

        case 2:
            cout << "검색할 포션 이름: ";
            cin >> keyword;
            SearchByName(keyword);
            break;

        case 3:
            cout << "검색할 재료: ";
            cin >> keyword;
            SearchByIngredient(keyword);
            break;

        case 4:
            if (DispensePotion("HP포션")) {
                Item potion;
                potion.name = "HP포션";
                potion.price = 50;

                inventory.AddItem(potion);
            }
            break;

        case 5:
            if (DispensePotion("MP포션")) {
                Item potion;
                potion.name = "MP포션";
                potion.price = 50;

                inventory.AddItem(potion);
            }
            break;


        case 0:
            return;

        default:
            cout << "잘못된 입력입니다." << endl;
            break;
        }
    }
}

bool AlchemyWorkshop::DispensePotion(string name) {
    if (potionStock_[name] <= 0) {
        cout << "-> " << name << " 지급 실패: 재고 없음!" << endl;
        return false;
    }

    potionStock_[name]--;

    cout << "-> " << name << " 지급  (재고: "
        << potionStock_[name] << ")" << endl;

    return true;
}

void AlchemyWorkshop::ReturnPotion(string name) {
    if (potionStock_[name] >= MAX_STOCK) {
        cout << "-> 재고가 이미 가득 찼습니다." << endl;
        return;
    }

    potionStock_[name]++;

    cout << "-> 공병 반환  (재고: "
        << potionStock_[name] << ")" << endl;
}

int AlchemyWorkshop::GetStock(string name) const {
    auto it = potionStock_.find(name);

    if (it == potionStock_.end()) {
        return 0;
    }

    return it->second;
}