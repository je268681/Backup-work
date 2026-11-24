#include "Inventory.h"
#include "Item.h"
#include <iostream>
bool Inventory::addItem(Item * i) {
if(this->count >= this->arrayCapacity) {
        Item ** bigger = new Item*[this->arrayCapacity * 2];
        for(int x = 0; x < this->arrayCapacity; x++) {
            bigger[x] = this->items[x];
        }
        delete[] items;
        this->items = bigger;
        this->arrayCapacity = this->arrayCapacity * 2;
        
    }
     this->items[count] = i;

    this->count += 1;
    
    return true;
}
bool Inventory::removeItem(char id) {
    bool deleted = false;
    for(int x = 0; x < count; x++) {
        if(this->items[x]->getId() == id) {
            delete this->items[x];
            this->items[x] = nullptr;
            deleted = true; 
        }

        if(deleted == true) {
            this->items[x - 1] = this->items[x];
            this->items[x] = nullptr;
        }

    }

    if(deleted == true) {
        count -= 1;
    }
    return deleted; 
}

bool Inventory::hasItem(char id) {
    for(int x = 0; x < count; x++) {
        if(this->items[x]->getId() == id) {
            return true;
        }
    }
    return false;
}
Inventory::Inventory() {
    this->count = 0;
    this->arrayCapacity = 2;
    this->items = new Item*[arrayCapacity];
}
Inventory::~Inventory() {
    for(int x = 0; x < count; x++) {
        delete this->items[x];
    }
    delete[] this->items;
}

std::string Inventory::printInventory() {
    std::string result = "";
    for(int x = 0; x < count; x++) {
        result += this->items[x]->getName() + "\n";
    }
    return result;
}