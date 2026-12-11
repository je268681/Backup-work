#include "Room.h"
#include "Player.h"
#include "Door.h"
#include <iostream>
#include <cstdlib>
#include "Item.h"

using namespace std;

Room::Room(int x, int y, Player * player) {
    this->player = player;
    this->door = nullptr;
    this->width = x;
    this->height = y;

    this->map = new char*[y];
    for (int outerCounter = 0; outerCounter < y; outerCounter++) {
        this->map[outerCounter] = new char[x];
        for (int innerCounter = 0; innerCounter < x; innerCounter++) {
            if (outerCounter == 0 || outerCounter == (y - 1) || innerCounter == 0 || innerCounter == (x - 1)) {
                this->map[outerCounter][innerCounter] = '#';
            } else {
                this->map[outerCounter][innerCounter] = ' ';
            }
        }
    }
}

Room::~Room() {
}

void Room::setDoor(Door * door) {
    this->door = door;
}

Door * Room::getDoor() const {
    return this->door;
}

bool Room::canMove(int x, int y) {
    if (this->door != nullptr && this->door->getX(this) == x && this->door->getY(this) == y) {
        return false;
    }
    if (map[y][x] != '#') {
        return true;
    } else {
        return false;
    }
}

void Room::draw() {
    for (int outerCounter = 0; outerCounter < height; outerCounter++) {
        for (int innerCounter = 0; innerCounter < width; innerCounter++) {
            if (this->player->getX() == innerCounter && this->player->getY() == outerCounter) {
                cout << '@';
            } else if (this->door != nullptr && this->door->getX(this) == innerCounter && this->door->getY(this) == outerCounter) {
                cout << '+';
            } else {
                cout << this->map[outerCounter][innerCounter];
            }
        }
        cout << endl;
    }
}

void Room::placeItem(Item * i, int x, int y) {
    this->map[y][x] = i->getId();
}

Item Room::takeItem(int x, int y) {
    Item newItem(this->map[y][x], Item::getNameFromId(this->map[y][x]));
    this->map[y][x] = ' ';
    return newItem;
}