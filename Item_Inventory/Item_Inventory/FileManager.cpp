#include "FileManager.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cstdint>

using namespace std;

// 파일에 문자열로 쓰여있는 타입을 ItemType으로 변환
static bool stringToItemType(const string& type, ItemType& result) {
    if (type == "Consumable") {
        result = ItemType::Consumable;
    }
    else if (type == "Durability") {
        result = ItemType::Durability;
    }
    else if (type == "Permanent") {
        result = ItemType::Permanent;
    }
    else if (type == "Unusable") {
        result = ItemType::Unusable;
    }
    else {
        return false;
    }
    return true;
}

// 파일에 저장할때는 ItemType을 문자열로 바꿔서 저장
static string itemTypeToString(ItemType type) {
    switch (type) {
    case ItemType::Consumable:
        return "Consumable";
    case ItemType::Durability:
        return "Durability";
    case ItemType::Permanent:
        return "Permanent";
    case ItemType::Unusable:
        return "Unusable";
    }
    return "Unusable";
}

// 문자열을 정수로 변환
static bool parseInt(const string& text, int& result) {
    try {
        size_t pos = 0;
        int value = stoi(text, &pos);
        if (pos != text.size()) {
            return false;
        }
        result = value;
        return true;
    }
    catch (const exception&) {
        return false;
    }
}

// 저장된 추가 시간을 정수로 변환
static bool parseTime(const string& text, std::int64_t& result) {
    try {
        size_t pos = 0;
        long long value = stoll(text, &pos);
        if (pos != text.size() || value < 0) {
            return false;
        }
        result = static_cast<std::int64_t>(value);
        return true;
    }
    catch (const exception&) {
        return false;
    }
}

// 문자열을 | 기준으로 분리해서 벡터로 반환
static vector<string> splitLine(const string& line) {
    vector<string> result;
    string field;
    stringstream ss(line);
    while (getline(ss, field, '|')) {
        result.push_back(field);
    }
    // 마지막 빈 필드 처리
    if (!line.empty() && line.back() == '|') {
        result.push_back("");
    }
    return result;
}

// 아이템 원본 데이터 불러오기
bool FileManager::loadItems(const string& fileName, vector<Item>& items) {
    ifstream file(fileName);
    if (!file.is_open()) {
        return false;
    }
    string line;
    vector<Item> loadedItems;
    if (!getline(file, line)) {
        return false;
    }
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        vector<string> data = splitLine(line);
        if (data.size() != 6) {
            return false;
        }
        int id, rarity, maxDurability;
        ItemType type;
        if (!parseInt(data[0], id) || !parseInt(data[3], rarity) || !parseInt(data[5], maxDurability) || !stringToItemType(data[4], type)) {
            return false;
        }
        if (id < 0 || rarity < 0 || maxDurability < 0) {
            return false;
        }
        Item item(id, data[1], data[2], rarity, type, maxDurability);
        loadedItems.push_back(item);
    }
    if (file.bad()) {
        return false;
    }
    // 정상적으로 읽었을 때만 기존 데이터 교체
    items.swap(loadedItems);
    return true;
}

// 인벤토리 데이터 불러오기
bool FileManager::loadInventory(const string& fileName, Inventory& inventory) {
    ifstream file(fileName);
    if (!file.is_open()) {
        return false;
    }
    string line;
    vector<Item> loadedItems;
    vector<bool> loadedFavorites; // 아이템과 같은 순서로 즐겨찾기 상태 저장

    // 헤더 읽기
    if (!getline(file, line)) {
        return false;
    }
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        vector<string> data = splitLine(line);
        // 기존 8개 9개 필드와 즐겨찾기가 포함된 10개 필드 지원
        if (data.size() != 8 && data.size() != 9 && data.size() != 10) {
            return false;
        }
        int id, rarity, durability, maxDurability, quantity;
        ItemType type;
        if (!parseInt(data[0], id) || !parseInt(data[3], rarity) || !parseInt(data[5], durability) || !parseInt(data[6], maxDurability) || !parseInt(data[7], quantity) || !stringToItemType(data[4], type)) {
            return false;
        }
        if (id < 0 || rarity < 0 || maxDurability < 0 || quantity <= 0) {
            return false;
        }
        if (type == ItemType::Durability) {
            if (durability < 0 || durability > maxDurability || quantity != 1) {
                return false;
            }
        }
        else if (durability != 0 || maxDurability != 0) {
            return false;
        }
        // 중첩 가능한 아이템은 슬롯당 최대 수량을 넘을 수 없음
        if (type != ItemType::Durability && quantity > inventory.getMaxStack()) {
            return false;
        }
        if (loadedItems.size() >= static_cast<size_t>(inventory.getMaxSlots())) {
            return false;
        }
        Item item(id, data[1], data[2], rarity, type, durability, maxDurability);
        item.setQuantity(quantity);
        if (data.size() >= 9) {
            std::int64_t addedTime;
            if (!parseTime(data[8], addedTime)) {
                return false;
            }
            item.setAddedTime(addedTime);
        }
        // 기존 파일에는 즐겨찾기 정보가 없으므로 기본값은 false
        int favorite = 0;
        if (data.size() == 10) {
            if (!parseInt(data[9], favorite) || (favorite != 0 && favorite != 1)) {
                return false;
            }
        }
        loadedItems.push_back(item);
        loadedFavorites.push_back(favorite == 1);
    }
    if (file.bad()) {
        return false;
    }
    inventory.clear();
    // 인벤토리에 로딩된 아이템을 즐겨찾기 상태와 함께 슬롯단위로 추가
    for (size_t i = 0; i < loadedItems.size(); i++) {
        if (!inventory.addLoadedSlot(loadedItems[i], loadedFavorites[i])) {
            return false;
        }
    }
    return true;
}

// 인벤토리 데이터 내보내기
bool FileManager::saveInventory(const string& fileName, Inventory& inventory) {
    ofstream file(fileName);
    if (!file.is_open()) {
        return false;
    }
    // 기존 저장 형식 맨 뒤에 즐겨찾기 추가
    file << "ID|NAME|CATEGORY|RARITY|TYPE|DURABILITY|MAX_DURABILITY|QUANTITY|ADDED_TIME|FAVORITE\n";
    for (int i = 0; i < inventory.getItemCount(); i++) {
        Item* item = inventory.getItem(i);
        if (item == nullptr) {
            return false;
        }
        // 구분자가 데이터에 포함되면 저장 형식이 깨짐
        if (item->getName().find('|') != string::npos || item->getCategory().find('|') != string::npos || item->getName().find('\n') != string::npos || item->getCategory().find('\n') != string::npos) {
            return false;
        }
        file << item->getId() << "|"
            << item->getName() << "|"
            << item->getCategory() << "|"
            << item->getRarity() << "|"
            << itemTypeToString(item->getType()) << "|"
            << item->getDurability() << "|"
            << item->getMaxDurability() << "|"
            << item->getQuantity() << "|"
            << item->getAddedTime() << "|"
            << (inventory.isFavorite(i) ? 1 : 0) << "\n";
        if (!file) {
            return false;
        }
    }
    file.close();
    return !file.fail();
}
