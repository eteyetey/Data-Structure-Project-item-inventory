#pragma once

#include <vector>
#include <map>
#include "ItemLinkedList.h"

using namespace std;

// 넣을 수 있는 아이템 수량이 정해져있기 때문에 얼마나 못넣었는지 반환하기 위함
struct AddResult {
    int added;
    int remaining;
};

class Inventory {
private:
    // 실제 아이템 저장 및 순서 관리
    ItemLinkedList items;

    // ID를 통해 같은 종류 아이템에 빠르게 접근
    map<int, vector<ItemNode*>> itemMap;

    int maxSlots = 100;
    int maxStack = 100;

    // 연결리스트 순서에 맞게 맵 갱신
    void syncItemMap();

public:
    Inventory();

    AddResult addItem(const Item& item);
    bool addLoadedSlot(const Item& item, bool favorite = false);
    bool removeItemAt(int index);
    bool removeItem(int id, int index);
    bool removeItemQuantity(int index, int quantity);
    bool removeAllItems(int id);
    Item* getItem(int index);
    vector<Item*> findItemsById(int id);
    bool useItem(int id, int index);

    int getItemCount() const;
    bool isEmpty() const;
    int getRemainingSlots() const;

    void clear();
    void printAll(bool isStorage = false);

    bool setMaxSlots(int value);
    bool setMaxStack(int value);
    int getMaxSlots() const;
    int getMaxStack() const;

    void sortItems(SortField field, bool ascending = true);

    // 아이템 검색
    vector<SearchResult> searchById(int id) const;
    vector<SearchResult> searchByName(const string& keyword) const;
    vector<SearchResult> searchByCategory(const string& keyword) const;
    vector<SearchResult> searchByRarity(int rarity) const;

    // 슬롯 단위 즐겨찾기
    bool isFavorite(int index) const;
    bool setFavorite(int index, bool favorite);
};
