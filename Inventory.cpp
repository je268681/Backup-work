#include "Inventory.h"
#include <sstream>

Inventory::Inventory() {
    this->count = 0;
    this->arrayCapacity = 2;
    this->items = new Item*[this->arrayCapacity];
}

Inventory::~Inventory() {
    for (int i = 0; i < this->count; i++) {
        delete this->items[i];
    }
    delete[] this->items;
}

bool Inventory::addItem(Item * i) {
    if (i == nullptr) {
        return false;
    }
    if (this->count == this->arrayCapacity) {
        int newCapacity = this->arrayCapacity * 2;
        Item** bigger = new Item*[newCapacity];
        for (int idx = 0; idx < this->count; idx++) {
            bigger[idx] = this->items[idx];
        }
        delete[] this->items;
        this->items = bigger;
        this->arrayCapacity = newCapacity;
    }
    this->items[this->count] = i;
    this->count++;
    return true;
}

bool Inventory::removeItem(char id) {
    for (int i = 0; i < this->count; i++) {
        if (this->items[i] != nullptr && this->items[i]->getId() == id) {
            delete this->items[i];
            for (int j = i; j < this->count - 1; j++) {
                this->items[j] = this->items[j + 1];
            }
            this->count--;
            return true;
        }
    }
    return false;
}

bool Inventory::hasItem(char id) {
    for (int i = 0; i < this->count; i++) {
        if (this->items[i] != nullptr && this->items[i]->getId() == id) {
            return true;
        }
    }
    return false;
}

std::string Inventory::printInventory() {
    std::ostringstream out;
    for (int i = 0; i < this->count; i++) {
        if (i > 0) {
            out << ", ";
        }
        out << this->items[i]->getName();
    }
    return out.str();
}