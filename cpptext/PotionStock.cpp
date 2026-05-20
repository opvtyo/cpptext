#include "PotionStock.h"

void PotionStock::AddRecipe(string name) {
    potionStock_[name] = MAX_STOCK;
}

void PotionStock::DispensePotion(string name) {
    if (potionStock_[name] <= 0) {
        cout << "-> " << name << " 지급 실패: 재고 없음!" << endl;
        return;
    }

    potionStock_[name]--;

    cout << "-> " << name << " 지급  (재고: "
        << potionStock_[name] << ")" << endl;
}

void PotionStock::ReturnPotion(string name) {
    if (potionStock_[name] >= MAX_STOCK) {
        cout << "-> 공병 반환 실패: 최대 재고입니다." << endl;
        return;
    }

    potionStock_[name]++;

    cout << "-> 공병 반환    (재고: "
        << potionStock_[name] << ")" << endl;
}

int PotionStock::GetStock(string name) {
    return potionStock_[name];
}