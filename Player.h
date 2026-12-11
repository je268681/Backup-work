#include "Inventory.h"
#include <iostream>
#ifndef PLAYER_H
#define PLAYER_H

class Room;

class Player {
    private:
        void getItem(Room * r, int x, int y);
        Inventory inventory;
        int x;
        int y;

    public:
        Player();
        ~Player();
        int getX();
        int getY();
        void placeAt(int x, int y);
        bool move(char direction, Room * room);
        bool hasItem(char id);
        std::string printInventory();
};
#endif