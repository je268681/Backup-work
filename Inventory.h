#include "Item.h"
#include <iostream>
#ifndef INVENTORY_H
#define INVENTORY_H

class Inventory {
    private:
        int count; 
        int arrayCapacity;
        Item ** items;
    public: 
        bool addItem(Item * i);
        bool removeItem(char id);
        bool hasItem(char id);
        Inventory();       // allocate space for 2 items initially
        ~Inventory(); // deallocate the items array
        std::string printInventory();
};

#endif