#include "ItemLinkedList.h"
#include <algorithm>

// ItemNode 생성자
ItemNode::ItemNode(const Item& item) {
    data = item;
    prev = nullptr;
    next = nullptr;
}

// ItemLinkedList 생성자
ItemLinkedList::ItemLinkedList() {
    head = nullptr;
    tail = nullptr;
    size = 0;
}

// ItemLinkedList 소멸자
ItemLinkedList::~ItemLinkedList() {
    clear();
}

// 맨 뒤에 아이템 추가(맵에서도 노드를 사용하기 위해 포인터 반환)
ItemNode* ItemLinkedList::add(const Item& item) {
    ItemNode* newNode = new ItemNode(item);

    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    }
    else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }

    size++;
    return newNode;
}

// 인덱스에 해당하는 노드 찾기
ItemNode* ItemLinkedList::getNode(int index) const {
    if (index < 0 || index >= size) {
        return nullptr;
    }

    ItemNode* current;

    // 앞이나 뒤에서 더 가까운쪽부터 탐색
    if (index < size / 2) {
        current = head;
        for (int i = 0; i < index; i++) {
            current = current->next;
        }
    }
    else {
        current = tail;
        for (int i = size - 1; i > index; i--) {
            current = current->prev;
        }
    }

    return current;
}

// 인덱스를 기준으로 아이템 삭제
bool ItemLinkedList::remove(int index) {
    return removeNode(getNode(index));
}

// 노드 포인터를 기준으로 삭제
bool ItemLinkedList::removeNode(ItemNode* node) {
    if (node == nullptr) {
        return false;
    }

    if (node->prev != nullptr) {
        node->prev->next = node->next;
    }
    else {
        head = node->next;
    }

    if (node->next != nullptr) {
        node->next->prev = node->prev;
    }
    else {
        tail = node->prev;
    }

    delete node;
    size--;
    return true;
}

// 인덱스를 기준으로 아이템 반환
Item* ItemLinkedList::get(int index) {
    ItemNode* node = getNode(index);
    return node == nullptr ? nullptr : &node->data;
}

// 같은 ID를 가진 모든 아이템 노드 반환
vector<ItemNode*> ItemLinkedList::findById(int id) {
    vector<ItemNode*> result;
    ItemNode* current = head;

    while (current != nullptr) {
        if (current->data.getId() == id) {
            result.push_back(current);
        }
        current = current->next;
    }
    return result;
}

// 같은 ID를 가진 모든 아이템 삭제
bool ItemLinkedList::removeById(int id) {
    ItemNode* current = head;
    bool removed = false;

    while (current != nullptr) {
        ItemNode* nextNode = current->next;
        if (current->data.getId() == id) {
            removeNode(current);
            removed = true;
        }
        current = nextNode;
    }
    return removed;
}

int ItemLinkedList::getSize() const {
    return size;
}

bool ItemLinkedList::isEmpty() const {
    return size == 0;
}

// 전체 리스트 비우기
void ItemLinkedList::clear() {
    ItemNode* current = head;
    while (current != nullptr) {
        ItemNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
    tail = nullptr;
    size = 0;
}

// 현재 연결 순서대로 노드 반환
vector<ItemNode*> ItemLinkedList::getNodes() const {
    vector<ItemNode*> nodes;
    nodes.reserve(size);
    ItemNode* current = head;

    while (current != nullptr) {
        nodes.push_back(current);
        current = current->next;
    }
    return nodes;
}

// 선택한 기준으로 연결리스트 정렬
void ItemLinkedList::sortItems(SortField field, bool ascending) {
    if (size < 2) {
        return;
    }

    // 노드를 삭제하지 않고 연결 순서만 바꿀 예정
    vector<ItemNode*> nodes = getNodes();

    auto compare = [field, ascending](ItemNode* a, ItemNode* b) {
        // 오름차순 내림차순 상관없이 즐겨찾기가 항상 앞에 오도록 함
        if (a->favorite != b->favorite) {
            return a->favorite;
        }

        const Item& first = a->data;
        const Item& second = b->data;

        switch (field) {
        case SortField::Id:
            return ascending ? first.getId() < second.getId() : first.getId() > second.getId();
        case SortField::Name:
            return ascending ? first.getName() < second.getName() : first.getName() > second.getName();
        case SortField::Quantity:
            return ascending ? first.getQuantity() < second.getQuantity() : first.getQuantity() > second.getQuantity();
        case SortField::AddedTime:
            return ascending ? first.getAddedTime() < second.getAddedTime() : first.getAddedTime() > second.getAddedTime();
        case SortField::Rarity:
            return ascending ? first.getRarity() < second.getRarity() : first.getRarity() > second.getRarity();
        }
        return false;
    };

    // 값이 같은 아이템들의 기존 순서는 유지
    stable_sort(nodes.begin(), nodes.end(), compare);

    head = nodes.front();
    tail = nodes.back();

    for (int i = 0; i < size; i++) {
        nodes[i]->prev = i == 0 ? nullptr : nodes[i - 1];
        nodes[i]->next = i == size - 1 ? nullptr : nodes[i + 1];
    }
}

// 조건에 맞는 아이템 검색
vector<SearchResult> ItemLinkedList::findMatchingSlots(const std::function<bool(const Item&)>& condition) const {
    vector<SearchResult> result;
    const ItemNode* current = head;
    int slot = 0;

    while (current != nullptr) {
        if (condition(current->data)) {
            result.push_back({slot, current->data, current->favorite});
        }
        current = current->next;
        slot++;
    }
    return result;
}

// 즐겨찾기 여부 확인
bool ItemLinkedList::isFavorite(int index) const {
    ItemNode* node = getNode(index);
    return node != nullptr && node->favorite;
}

// 즐겨찾기 상태 변경
bool ItemLinkedList::setFavorite(int index, bool favorite) {
    ItemNode* node = getNode(index);
    if (node == nullptr) {
        return false;
    }

    node->favorite = favorite;
    prioritizeFavorites();
    return true;
}

// 즐겨찾기와 일반 아이템을 각각 연결한 뒤 하나의 리스트로 합침
void ItemLinkedList::prioritizeFavorites() {
    ItemNode* favoriteHead = nullptr;
    ItemNode* favoriteTail = nullptr;
    ItemNode* normalHead = nullptr;
    ItemNode* normalTail = nullptr;
    ItemNode* current = head;

    while (current != nullptr) {
        // 연결을 바꾸기 전에 다음 노드 주소 저장
        ItemNode* nextNode = current->next;
        current->next = nullptr;
        current->prev = nullptr;

        // 즐겨찾기 여부에 따라 연결할 리스트 선택
        ItemNode*& first = current->favorite ? favoriteHead : normalHead;
        ItemNode*& last = current->favorite ? favoriteTail : normalTail;

        if (first == nullptr) {
            first = current;
        }
        else {
            last->next = current;
            current->prev = last;
        }
        last = current;
        current = nextNode;
    }

    // 두 리스트가 모두 있으면 이어붙임
    if (favoriteTail != nullptr && normalHead != nullptr) {
        favoriteTail->next = normalHead;
        normalHead->prev = favoriteTail;
    }

    head = favoriteHead != nullptr ? favoriteHead : normalHead;
    tail = normalTail != nullptr ? normalTail : favoriteTail;
}
