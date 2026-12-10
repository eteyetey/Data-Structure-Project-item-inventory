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

    //일단 성공0개 실패n개
    AddResult result = { 0, requested };

    // 잘못된 수량은 삽입하지 않음
    if (requested <= 0) {
        return result;
    }

    // 중첩 불가능한 아이템인 경우
    if (!item.isStackable()) {

        // 중첩 불가능한 아이템은 1개씩 삽입
        for (int i = 0; i < requested; i++) {

            //현재 연결리스트에 들어있는 아이템개수(정확히는 슬롯개수) 가 맥스를 초과할경우 넣는것을 멈춤
            if (items.getSize() >= maxSlots) {
                break;
            }

            //하나씩 넣는법 : 일단 추가하려는 아이템의 개수 1짜리 item 임시 객체를 생성하고 
            Item newItem = item;
            newItem.setQuantity(1);
            // 처음 생성되는 슬롯에 추가 시간 기록
            if (newItem.getAddedTime() == 0) {
                newItem.setAddedTime(static_cast<std::int64_t>(std::time(nullptr)));
            }

            // 새로운 노드 추가
            ItemNode* newNode = items.add(newItem);

            // 맵에도 추가
            itemMap[id].push_back(newNode);

            //하나 추가 성공할때마다 성공이 1개씩 늘고 남은게 1개씩 줄음
            result.added++;
            result.remaining--;
        }

        //성공 몇개 실패 몇개 반환
        return result;
    }

    // 중첩 가능한 아이템인 경우
    auto it = itemMap.find(id);

    // 같은 ID의 아이템이 이미 존재하면 수량만 증가

    if (it != itemMap.end()) {

        //이미 존재하는 슬롯에 대해 일단 남는 공간이 있으면 집어넣고봄
        for (ItemNode* node : it->second) {

            //더이상 넣을게 없이 다넣었다면 정지
            if (result.remaining <= 0) {
                break;
            }

            int currentQuantity = node->data.getQuantity();

            // 이미 꽉 찬 스택은 건너뛰기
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

    //남는슬롯은 이제 없다면 슬롯 개수가 초과되지않는한 슬롯을 새로 만듬
    while (result.remaining > 0 &&
        items.getSize() < maxSlots) {

        //남은 아이템 개수랑 슬롯 하나의 최대치중 적은거 만큼 채워햐함(남으면 또 다음 슬롯 만들면됨)
        int amount = min(maxStack, result.remaining);

        Item newItem = item;
        newItem.setQuantity(amount);
        // 처음 생성되는 슬롯에 추가 시간 기록
        if (newItem.getAddedTime() == 0) {
            newItem.setAddedTime(static_cast<std::int64_t>(std::time(nullptr)));
        }

        // 새로운 노드 추가
        ItemNode* newNode = items.add(newItem);

        // 맵에도 추가
        itemMap[id].push_back(newNode);

        result.added += amount;
        result.remaining -= amount;
    }
    

    return result;
}




// 슬롯 단위로 추가(새로운 슬롯을 추가하는 느낌) 그러나 개수 초과분을 저장하지 않음(초과시 오류)
bool Inventory::addLoadedSlot(const Item& item) {

    // 인벤토리 슬롯 초과
    if (items.getSize() >= maxSlots) {
        return false;
    }

    int quantity = item.getQuantity();

    // 수량 검사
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

    // 새로운 노드 추가
    ItemNode* newNode = items.add(item);

    // 맵에도 추가
    itemMap[item.getId()].push_back(newNode);

    return true;
}

//인벤토리의 특정 인덱스 아이템 삭제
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

    // 보유 수량보다 많이 삭제할 수 없음
    if (quantity > currentQuantity) {
        return false;
    }

    // 모든 수량을 삭제하면 노드도 삭제
    if (quantity == currentQuantity) {
        return removeItemAt(index);
    }

    // 내구도형 아이템은 수량 단위로 삭제할 수 없음
    if (!item->isStackable()) {
        return false;
    }

    // 일부 수량만 삭제하는 경우 노드는 유지
    return item->removeQuantity(quantity);
}


// 같은 ID 중 특정 아이템 하나 삭제
bool Inventory::removeItem(int id, int index) {

    auto it = itemMap.find(id);

    // 해당 ID가 없는 경우
    if (it == itemMap.end()) {
        return false;
    }

    vector<ItemNode*>& nodes = it->second;

    // 인덱스 범위 확인
    if (index < 0 || index >= nodes.size()) {
        return false;
    }


    ItemNode* target = nodes[index];

    // 연결리스트에서 삭제
    if (!items.removeNode(target)) {
        return false;
    }

    // 맵의 vector에서도 삭제
    nodes.erase(nodes.begin() + index);


    // 같은 ID 아이템이 더 이상 없으면 map에서도 제거
    if (nodes.empty()) {
        itemMap.erase(it);
    }

    return true;
}


// 같은 ID 아이템 전부 삭제
bool Inventory::removeAllItems(int id) {

    auto it = itemMap.find(id);

    // 해당 ID가 없는 경우
    if (it == itemMap.end()) {
        return false;
    }


    vector<ItemNode*>& nodes = it->second;


    // 같은 ID의 모든 노드 삭제
    for (ItemNode* node : nodes) {
        items.removeNode(node);
    }


    // 맵에서도 제거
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

    // 해당 ID가 없는 경우
    if (it == itemMap.end()) {
        return result;
    }


    for (ItemNode* node : it->second) {
        result.push_back(&node->data);
    }


    return result;
}


bool Inventory::useItem(int id, int index) {

    auto it = itemMap.find(id);

    // 해당 ID가 없는 경우
    if (it == itemMap.end()) {
        return false;
    }

    vector<ItemNode*>& nodes = it->second;

    // 인덱스 범위 확인
    if (index < 0 || index >= nodes.size()) {
        return false;
    }


    ItemNode* node = nodes[index];
    Item& item = node->data;


    // 사용 불가능한 경우
    if (!item.isUsable()) {
        return false;
    }


    // 아이템 사용 실패
    if (!item.use()) {
        return false;
    }


    // 내구도형 아이템이 사용 후 파괴된 경우
    if (item.getType() == ItemType::Durability && item.isBroken()) {

        items.removeNode(node);

        nodes.erase(nodes.begin() + index);

        // 같은 ID 아이템이 더 이상 없으면 map에서도 제거
        if (nodes.empty()) {
            itemMap.erase(it);
        }

        return true;
    }


    // 소모품이면 수량 1 감소
    if (item.getType() == ItemType::Consumable) {

        item.removeQuantity(1);


        // 수량이 0이 되면 노드 자체 삭제
        if (item.getQuantity() == 0) {

            items.removeNode(node);

            nodes.erase(nodes.begin() + index);

            // 같은 ID 아이템이 더 이상 없으면 map에서도 제거
            if (nodes.empty()) {
                itemMap.erase(it);
            }
        }
    }


    return true;
}


// 현재 인벤토리 슬롯 개수 반환
int Inventory::getItemCount() const {
    return items.getSize();
}


// 인벤토리가 비어있는지 확인
bool Inventory::isEmpty() const {
    return items.isEmpty();
}


//남은 슬롯의 개수를 반환
int Inventory::getRemainingSlots() const {
    return maxSlots - items.getSize();
}



// 인벤토리 전체 비우기
void Inventory::clear() {

    // 맵에는 포인터만 있으므로 먼저 제거
    itemMap.clear();

    // 실제 노드 삭제
    items.clear();
}


// 인벤토리 전체 출력

 // 인벤토리 전체 출력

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

    // 각 열에서 가장 긴 문자열의 길이를 계산
    for (int i = 0; i < items.getSize(); i++) {
        Item* item = items.get(i);

        if (item == nullptr) {
            continue;
        }

        string slot = "[" + to_string(i) + "]";
        string id = "ID: " + to_string(item->getId());
        string name = "Name: " + item->getName();
        string rarity = to_string(item->getRarity());

        string durability = "Durability: None";

        if (item->getType() == ItemType::Durability) {
            durability = "Durability: "
                + to_string(item->getDurability())
                + " / "
                + to_string(item->getMaxDurability());
        }

        slotWidth = max(slotWidth, static_cast<int>(slot.size()));
        idWidth = max(idWidth, static_cast<int>(id.size()));
        nameWidth = max(nameWidth, static_cast<int>(name.size()));
        rarityWidth = max(rarityWidth, static_cast<int>(rarity.size()));
        durabilityWidth = max(durabilityWidth, static_cast<int>(durability.size()));
    }

    // 계산한 너비에 맞춰 아이템 출력
    for (int i = 0; i < items.getSize(); i++) {
        Item* item = items.get(i);

        if (item == nullptr) {
            continue;
        }

        string slot = "[" + to_string(i) + "]";
        string id = "ID: " + to_string(item->getId());
        string name = "Name: " + item->getName();

        string durability = "Durability: None";

        if (item->getType() == ItemType::Durability) {
            durability = "Durability: "
                + to_string(item->getDurability())
                + " / "
                + to_string(item->getMaxDurability());
        }

        int quantity = item->isStackable()
            ? item->getQuantity() : 1;

        cout << left
            << setw(slotWidth) << slot << " "
            << setw(idWidth) << id << " | "
            << setw(nameWidth) << name << " | "
            << "★ " << setw(rarityWidth) << item->getRarity() << " | "
            << setw(durabilityWidth) << durability << " | "
            << "Quantity: " << quantity
            << endl;
    }
}



// 최대 슬롯 개수 설정
bool Inventory::setMaxSlots(int value) {

    // 1 이상의 값만 허용
    if (value <= 0) {
        return false;
    }

    // 현재 사용 중인 슬롯보다 작게 설정 불가
    if (value < items.getSize()) {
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

    // 기존 아이템의 수량이 새로운 제한을 초과하는지 검사(90개 이미 들어있는데 최대치를 50개로 바꿀수는 없음)
    for (int i = 0; i < items.getSize(); i++) {

        Item* item = items.get(i);

        if (item != nullptr && item->isStackable()
            && item->getQuantity() > value) {
            return false;
        }
    }

    maxStack = value;
    return true;
}


// 최대 슬롯 개수 반환
int Inventory::getMaxSlots() const {
    return maxSlots;
}


// 최대 중첩 수량 반환
int Inventory::getMaxStack() const {
    return maxStack;
}

// 인벤토리 아이템 정렬
void Inventory::sortItems(SortField field, bool ascending) {
    items.sortItems(field, ascending);

    // 노드 연결 순서가 바뀌었으므로 map의 순서도 맞춰줌
    for (auto& entry : itemMap) {
        entry.second = items.findById(entry.first);
    }
}


// 영문 문자열을 소문자로 변환
static string toLowerCase(string text) {

    for (char& ch : text) {
        ch = static_cast<char>(
            std::tolower(
                static_cast<unsigned char>(ch)
            )
            );
    }

    return text;
}


// ID 검색
vector<SearchResult> Inventory::searchById(
    int id
) const {

    // Map에서 해당 ID가 존재하는지 먼저 확인
    if (itemMap.find(id) == itemMap.end()) {
        return {};
    }

    // 현재 슬롯 번호까지 함께 검색
    return items.findMatchingSlots(
        [id](const Item& item) {
            return item.getId() == id;
        }
    );
}


// 이름 검색
vector<SearchResult> Inventory::searchByName(
    const string& keyword
) const {

    if (keyword.empty()) {
        return {};
    }

    string target = toLowerCase(keyword);

    return items.findMatchingSlots(
        [target](const Item& item) {

            string name = toLowerCase(
                item.getName()
            );

            return name.find(target) != string::npos;
        }
    );
}


// 카테고리 검색
vector<SearchResult> Inventory::searchByCategory(
    const string& keyword
) const {

    if (keyword.empty()) {
        return {};
    }

    string target = toLowerCase(keyword);

    return items.findMatchingSlots(
        [target](const Item& item) {

            string category = toLowerCase(
                item.getCategory()
            );

            return category.find(target) != string::npos;
        }
    );
}


// 희귀도 검색
vector<SearchResult> Inventory::searchByRarity(
    int rarity
) const {

    return items.findMatchingSlots(
        [rarity](const Item& item) {
            return item.getRarity() == rarity;
        }
    );
}