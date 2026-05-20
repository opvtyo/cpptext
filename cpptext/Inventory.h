#pragma once
#include <iostream>
#include <algorithm>
using namespace std;

template<typename T>
class Inventory {
private:
    T* pItems_;
    int capacity_;
    int size_;

public:
    Inventory(int capacity = 10) {
        capacity_ = capacity;
        size_ = 0;
        pItems_ = new T[capacity_];
    }

    Inventory(const Inventory& other) {
        capacity_ = other.capacity_;
        size_ = other.size_;
        pItems_ = new T[capacity_];

        for (int i = 0; i < size_; i++) {
            pItems_[i] = other.pItems_[i];
        }
    }

    Inventory& operator=(const Inventory& other) {
        if (this == &other) {
            return *this;
        }

        delete[] pItems_;

        capacity_ = other.capacity_;
        size_ = other.size_;

        pItems_ = new T[capacity_];

        for (int i = 0; i < size_; i++) {
            pItems_[i] = other.pItems_[i];
        }

        return *this;
    }


    ~Inventory() {
        delete[] pItems_;
    }

    void Resize(int newCapacity) {
        T* newItems = new T[newCapacity];

        for (int i = 0; i < size_; i++) {
            newItems[i] = pItems_[i];
        }

        delete[] pItems_;

        pItems_ = newItems;
        capacity_ = newCapacity;
    }

    void AddItem(const T& item) {
        if (size_ >= capacity_) {
            cout << "아이템 추가 시도... (현재 "
                << size_ << "/" << capacity_ << ")" << endl;

            int oldCapacity = capacity_;
            Resize(capacity_ * 2);

            cout << "-> 인벤토리 자동 확장! ("
                << oldCapacity << " -> " << capacity_ << ")" << endl;
        }

        pItems_[size_] = item;
        size_++;

        cout << "-> 아이템 추가 완료" << endl;
    }

    void RemoveAt(int index) {
        if (index < 0 || index >= size_) {
            cout << "잘못된 인덱스입니다." << endl;
            return;
        }

        for (int i = index; i < size_ - 1; i++) {
            pItems_[i] = pItems_[i + 1];
        }

        size_--;
    }

    void RemoveLastItem() {
        if (size_ <= 0) {
            cout << "인벤토리가 비어 있습니다." << endl;
            return;
        }

        size_--;
    }

    void PrintAllItems() const {
        if (size_ == 0) {
            cout << "인벤토리가 비어 있습니다." << endl;
            return;
        }

        for (int i = 0; i < size_; i++) {
            cout << i + 1 << ". ";
            pItems_[i].PrintInfo();
        }
    }



    void SortItems() {
        sort(pItems_, pItems_ + size_, [](const T& a, const T& b) {
            return a.price < b.price;
            });
    }

    T& GetItem(int index) {
        return pItems_[index];
    }

    int GetSize() const {
        return size_;
    }

    int GetCapacity() const {
        return capacity_;
    }
};