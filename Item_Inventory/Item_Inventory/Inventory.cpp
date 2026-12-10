#include "Inventory.h"
#include <iostream>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <cctype>

using namespace std;

// 생성자
Inventory::Inventory() {}

// 아이템 추가
AddResult Inventory::addItem(const Item& item) {
    int id = item.getId();
    int requested = item.getQuantity();
    AddResult result = {0, requested};

    if (requested <= 0) {
        return result;
    }

    // 중첩 불가능한 아이템은 1개씩 삽입
    if (!item.isStackable()) {
        for (int i = 0; i < requested; i++) {
            if (items.getSize() >= maxSlots) {
                break;
            }
            Item newItem = item;
            newItem.setQuantity(1);

            // 처음 생성되는 슬롯에 추가 시간 기록
            if (newItem.getAddedTime() == 0) {
                newItem.setAddedTime(static_cast<int64_t>(std::time(nullptr)));
            }

            ItemNode* newNode = items.add(newItem);
            itemMap[id].push_back(newNode);
            result.added++;
            result.remaining--;
        }
        return result;
    }

    // 같은 ID의 아이템이 이미 존재하면 수량만 증가
    auto it = itemMap.find(id);
    if (it != itemMap.end()) {
        for (ItemNode* node : it->second) {
            if (result.remaining <= 0) {
                break;
            }
            int currentQuantity = node->data.getQuantity();
            if (currentQuantity >= maxStack) {
                continue;
            }
            int space = maxStack - currentQuantity;
            int amount = min(space, result.remaining);
            node->data.addQuantity(amount);
            result.added += amount;
            result.remaining -= amount;
        }
    }

    // 기존 슬롯에 더이상 못넣으면 새 슬롯 생성
    while (result.remaining > 0 && items.getSize() < maxSlots) {
        int amount = min(maxStack, result.remaining);
        Item newItem = item;
        newItem.setQuantity(amount);
        if (newItem.getAddedTime() == 0) {
            newItem.setAddedTime(static_cast<int64_t>(std::time(nullptr)));
        }
        ItemNode* newNode = items.add(newItem);
        itemMap[id].push_back(newNode);
        result.added += amount;
        result.remaining -= amount;
    }
    return result;
}

// 슬롯 단위로 추가(파일에서 불러올때 사용)
bool Inventory::addLoadedSlot(const Item& item, bool favorite) {
    if (items.getSize() >= maxSlots) {
        return false;
    }

    int quantity = item.getQuantity();
    if (quantity <= 0) {
        return false;
    }
    if (item.isStackable()) {
        if (quantity > maxStack) {
            return false;
        }
    }
    else if (quantity != 1) {
        return false;
    }

    ItemNode* newNode = items.add(item);
    itemMap[item.getId()].push_back(newNode);

    // 파일에 저장된 즐겨찾기 상태 복원
    if (favorite) {
        newNode->favorite = true;
        items.prioritizeFavorites();
        syncItemMap();
    }
    return true;
}

// 인벤토리의 특정 인덱스 아이템 삭제
bool Inventory::removeItemAt(int index) {
    Item* item = items.get(index);
    if (item == nullptr) {
        return false;
    }
    int id = item->getId();
    auto it = itemMap.find(id);
    if (it == itemMap.end()) {
        return false;
    }

    // 해당 아이템의 노드 찾기
    for (int i = 0; i < static_cast<int>(it->second.size()); i++) {
        if (&it->second[i]->data == item) {
            ItemNode* node = it->second[i];
            items.removeNode(node);
            it->second.erase(it->second.begin() + i);
            if (it->second.empty()) {
                itemMap.erase(it);
            }
            return true;
        }
    }
    return false;
}

// 지정한 슬롯에서 원하는 수량만큼 아이템 삭제
bool Inventory::removeItemQuantity(int index, int quantity) {
    Item* item = getItem(index);
    if (item == nullptr || quantity < 0) {
        return false;
    }
    int currentQuantity = item->getQuantity();

    // 0이면 슬롯 전체 삭제
    if (quantity == 0) {
        return removeItemAt(index);
    }
    if (quantity > currentQuantity) {
        return false;
    }
    if (quantity == currentQuantity) {
        return removeItemAt(index);
    }
    if (!item->isStackable()) {
        return false;
    }
    return item->removeQuantity(quantity);
}

// 같은 ID 중 특정 아이템 하나 삭제
bool Inventory::removeItem(int id, int index) {
    auto it = itemMap.find(id);
    if (it == itemMap.end()) {
        return false;
    }
    vector<ItemNode*>& nodes = it->second;
    if (index < 0 || index >= static_cast<int>(nodes.size())) {
        return false;
    }
    ItemNode* target = nodes[index];
    if (!items.removeNode(target)) {
        return false;
    }
    nodes.erase(nodes.begin() + index);
    if (nodes.empty()) {
        itemMap.erase(it);
    }
    return true;
}

// 같은 ID 아이템 전부 삭제
bool Inventory::removeAllItems(int id) {
    auto it = itemMap.find(id);
    if (it == itemMap.end()) {
        return false;
    }
    for (ItemNode* node : it->second) {
        items.removeNode(node);
    }
    itemMap.erase(it);
    return true;
}

// 인덱스로 아이템 조회
Item* Inventory::getItem(int index) {
    return items.get(index);
}

// 같은 ID를 가진 모든 아이템 조회
vector<Item*> Inventory::findItemsById(int id) {
    vector<Item*> result;
    auto it = itemMap.find(id);
    if (it == itemMap.end()) {
        return result;
    }
    for (ItemNode* node : it->second) {
        result.push_back(&node->data);
    }
    return result;
}

// 같은 ID 중 특정 아이템 사용
bool Inventory::useItem(int id, int index) {
    auto it = itemMap.find(id);
    if (it == itemMap.end()) {
        return false;
    }
    vector<ItemNode*>& nodes = it->second;
    if (index < 0 || index >= static_cast<int>(nodes.size())) {
        return false;
    }
    ItemNode* node = nodes[index];
    Item& item = node->data;
    if (!item.isUsable() || !item.use()) {
        return false;
    }

    // 내구도가 전부 소모되면 노드 삭제
    if (item.getType() == ItemType::Durability && item.isBroken()) {
        items.removeNode(node);
        nodes.erase(nodes.begin() + index);
        if (nodes.empty()) {
            itemMap.erase(it);
        }
        return true;
    }

    // 소모품이면 수량 1 감소
    if (item.getType() == ItemType::Consumable) {
        item.removeQuantity(1);
        if (item.getQuantity() == 0) {
            items.removeNode(node);
            nodes.erase(nodes.begin() + index);
            if (nodes.empty()) {
                itemMap.erase(it);
            }
        }
    }
    return true;
}

int Inventory::getItemCount() const {
    return items.getSize();
}

bool Inventory::isEmpty() const {
    return items.isEmpty();
}

// 남은 슬롯 개수
int Inventory::getRemainingSlots() const {
    return maxSlots - items.getSize();
}

// 인벤토리 전체 비우기
void Inventory::clear() {
    itemMap.clear();
    items.clear();
}

// 인벤토리 전체 출력
void Inventory::printAll(bool isStorage) {
    if (items.isEmpty()) {
        cout << (isStorage ? "Storage is empty." : "Inventory is empty.") << endl;
        return;
    }

    int slotWidth = 0;
    int idWidth = 0;
    int nameWidth = 0;
    int rarityWidth = 0;
    int durabilityWidth = 0;

    // 현재 연결 순서대로 노드를 가져옴
    vector<ItemNode*> nodes = items.getNodes();

    // 각 열에서 가장 긴 문자열의 길이를 계산
    for (int i = 0; i < static_cast<int>(nodes.size()); i++) {
        Item* item = &nodes[i]->data;
        string slot = "[" + to_string(i) + "]";
        if (nodes[i]->favorite) {
            slot += " [F]";
        }
        string id = "ID: " + to_string(item->getId());
        string name = "Name: " + item->getName();
        string rarity = to_string(item->getRarity());
        string durability = "Durability: None";
        if (item->getType() == ItemType::Durability) {
            durability = "Durability: " + to_string(item->getDurability()) + " / " + to_string(item->getMaxDurability());
        }
        slotWidth = max(slotWidth, static_cast<int>(slot.size()));
        idWidth = max(idWidth, static_cast<int>(id.size()));
        nameWidth = max(nameWidth, static_cast<int>(name.size()));
        rarityWidth = max(rarityWidth, static_cast<int>(rarity.size()));
        durabilityWidth = max(durabilityWidth, static_cast<int>(durability.size()));
    }

    // 계산한 너비에 맞춰 아이템 출력
    for (int i = 0; i < static_cast<int>(nodes.size()); i++) {
        Item* item = &nodes[i]->data;
        string slot = "[" + to_string(i) + "]";
        if (nodes[i]->favorite) {
            slot += " [F]";
        }
        string id = "ID: " + to_string(item->getId());
        string name = "Name: " + item->getName();
        string durability = "Durability: None";
        if (item->getType() == ItemType::Durability) {
            durability = "Durability: " + to_string(item->getDurability()) + " / " + to_string(item->getMaxDurability());
        }
        int quantity = item->isStackable() ? item->getQuantity() : 1;
        cout << left << setw(slotWidth) << slot << " "
            << setw(idWidth) << id << " | "
            << setw(nameWidth) << name << " | "
            << "★ " << setw(rarityWidth) << item->getRarity() << " | "
            << setw(durabilityWidth) << durability << " | "
            << "Quantity: " << quantity << endl;
    }
}

// 최대 슬롯 개수 설정
bool Inventory::setMaxSlots(int value) {
    if (value <= 0 || value < items.getSize()) {
        return false;
    }
    maxSlots = value;
    return true;
}

// 최대 중첩 수량 설정
bool Inventory::setMaxStack(int value) {
    if (value <= 0) {
        return false;
    }
    // 기존 수량이 새로운 제한을 넘는 경우 설정 불가
    for (ItemNode* node : items.getNodes()) {
        if (node->data.isStackable() && node->data.getQuantity() > value) {
            return false;
        }
    }
    maxStack = value;
    return true;
}

int Inventory::getMaxSlots() const {
    return maxSlots;
}

int Inventory::getMaxStack() const {
    return maxStack;
}

// 연결리스트 순서가 바뀌었으므로 맵의 순서도 맞춰줌
void Inventory::syncItemMap() {
    map<int, vector<ItemNode*>> newMap;
    for (ItemNode* node : items.getNodes()) {
        newMap[node->data.getId()].push_back(node);
    }
    itemMap.swap(newMap);
}

// 인벤토리 아이템 정렬
void Inventory::sortItems(SortField field, bool ascending) {
    items.sortItems(field, ascending);
    syncItemMap();
}

// 영문 문자열을 소문자로 변환
static string toLowerCase(string text) {
    for (char& ch : text) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return text;
}

// ID 검색
vector<SearchResult> Inventory::searchById(int id) const {
    if (itemMap.find(id) == itemMap.end()) {
        return {};
    }
    return items.findMatchingSlots([id](const Item& item) {
        return item.getId() == id;
    });
}

// 이름 검색
vector<SearchResult> Inventory::searchByName(const string& keyword) const {
    if (keyword.empty()) {
        return {};
    }
    string target = toLowerCase(keyword);
    return items.findMatchingSlots([target](const Item& item) {
        string name = toLowerCase(item.getName());
        return name.find(target) != string::npos;
    });
}

// 카테고리 검색
vector<SearchResult> Inventory::searchByCategory(const string& keyword) const {
    if (keyword.empty()) {
        return {};
    }
    string target = toLowerCase(keyword);
    return items.findMatchingSlots([target](const Item& item) {
        string category = toLowerCase(item.getCategory());
        return category.find(target) != string::npos;
    });
}

// 희귀도 검색
vector<SearchResult> Inventory::searchByRarity(int rarity) const {
    return items.findMatchingSlots([rarity](const Item& item) {
        return item.getRarity() == rarity;
    });
}

// 해당 슬롯이 즐겨찾기인지 확인
bool Inventory::isFavorite(int index) const {
    return items.isFavorite(index);
}

// 즐겨찾기 상태 변경 후 맵도 연결리스트 순서에 맞게 변경
bool Inventory::setFavorite(int index, bool favorite) {
    if (!items.setFavorite(index, favorite)) {
        return false;
    }
    syncItemMap();
    return true;
}
