
#pragma once

#include <string>
#include <vector>

#include "Inventory.h"
#include "StorageManager.h"
#include "FileManager.h"

class Action {
private:
    Inventory inventory;
    StorageManager storageManager;
    std::vector<Item> itemCatalog;

    const std::string itemFile = "items.txt";
    const std::string inventoryFile = "inventory.txt";
    const std::string storageFolder = "storages";

    int readInt(const std::string& message);

    void showMenu();
    void handleInput(int choice);

    void manageInventory();
    void transferToStorage();
    void showInventory();
    void showItemCatalog();
    void addItem();
    void useItem();
    void removeItem();

    void manageStorage();
    void showStorageMenu();
    void createStorage();
    void removeStorage();
    void renameStorage();
    void openStorage();
    void depositItem(Storage& storage);
    void withdrawItem(Storage& storage);

    void saveData();
    void loadData();

    // 인벤토리 정렬
    void sortInventory();

    // 인벤토리 검색
    void searchInventory();

    // 검색 결과 출력
    void printSearchResults(
        const std::vector<SearchResult>& results
    );

public:
    void run();
};
