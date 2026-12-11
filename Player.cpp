#include "Player.h"
#include "Room.h"
#include "Item.h"
#include "Inventory.h"

Player::Player() {
    this->x = 3;
    this->y = 3;
}

Player::~Player() {
}

int Player::getX() {
    return this->x;
}

int Player::getY() {
    return this->y;
}

void Player::placeAt(int x, int y) {
    this->x = x;
    this->y = y;
}

bool Player::move(char direction, Room * room) {
    if (direction == 'w') {
        if (room->canMove(this->x, this->y - 1)) {
            this->y -= 1;
            this->getItem(room, this->x, this->y);
            return true;
        }
    } else if (direction == 'a') {
        if (room->canMove(this->x - 1, this->y)) {
            this->x -= 1;
            this->getItem(room, this->x, this->y);
            return true;
        }
    } else if (direction == 'd') {
        if (room->canMove(this->x + 1, this->y)) {
            this->x += 1;
            this->getItem(room, this->x, this->y);
            return true;
        }
    } else if (direction == 's') {
        if (room->canMove(this->x, this->y + 1)) {
            this->y += 1;
            this->getItem(room, this->x, this->y);
            return true;
        }
    }

    return false;
}

bool Player::hasItem(char id) {
    return this->inventory.hasItem(id);
}

void Player::getItem(Room * r, int x, int y) {
    Item itemFromMap = r->takeItem(x, y);
    if (itemFromMap.getId() != ' ') {
        Item * item = new Item(itemFromMap.getId(), itemFromMap.getName());
        this->inventory.addItem(item);
    }
}

std::string Player::printInventory() {
    return this->inventory.printInventory();
}