#pragma once

#include <functional>
#include <vector>
#include "Item.h"

using namespace std;

enum class SortField {
    Id = 1,
    Name,
    Quantity,
    AddedTime,
    Rarity
};

// 검색 결과
struct SearchResult {
    int slot;
    Item item;
    bool favorite = false;
};

// 아이템을 삽입, 삭제할 일이 빈번하므로 연결리스트 구조 사용
// 양방향 탐색을 위해 이중 연결리스트 사용
class ItemNode {
public:
    Item data;
    ItemNode* prev;
    ItemNode* next;
    bool favorite = false; // 슬롯 단위 즐겨찾기

    ItemNode(const Item& item);
};

class ItemLinkedList {
private:
    ItemNode* head;
    ItemNode* tail;
    int size;

    // 인덱스에 해당하는 노드 찾기
    ItemNode* getNode(int index) const;

public:
    ItemLinkedList();
    ~ItemLinkedList();

    // 맨 뒤에 아이템 추가
    ItemNode* add(const Item& item);

    // 인덱스를 기준으로 아이템 삭제
    bool remove(int index);

    // 노드 포인터를 기준으로 삭제
    bool removeNode(ItemNode* node);

    // 인덱스를 기준으로 아이템 반환
    Item* get(int index);

    // 같은 ID를 가진 모든 아이템 노드 반환
    vector<ItemNode*> findById(int id);

    // 같은 ID를 가진 모든 아이템 삭제
    bool removeById(int id);

    int getSize() const;
    bool isEmpty() const;
    void clear();

    void sortItems(SortField field, bool ascending = true);

    // 조건을 만족하는 아이템과 슬롯 번호 반환
    vector<SearchResult> findMatchingSlots(const std::function<bool(const Item&)>& condition) const;

    // 즐겨찾기 여부 확인 및 변경
    bool isFavorite(int index) const;
    bool setFavorite(int index, bool favorite);

    // 즐겨찾기 슬롯을 앞으로 모음
    void prioritizeFavorites();

    // 현재 연결 순서대로 노드 반환
    vector<ItemNode*> getNodes() const;
};
