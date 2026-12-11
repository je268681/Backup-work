#include "Door.h"
#include "Room.h"
#include "Player.h"

Door::Door(Room* first, int firstX, int firstY, Room* second, int secondX, int secondY)
    : first(first), firstX(firstX), firstY(firstY),
      second(second), secondX(secondX), secondY(secondY),
      lock(nullptr) {}

void Door::setLock(KeyLock* lock) {
    this->lock = lock;
}

KeyLock* Door::getLock() const {
    return this->lock;
}

int Door::getX(const Room* room) const {
    if (room == first) {
        return firstX;
    }
    if (room == second) {
        return secondX;
    }
    return -1;
}

int Door::getY(const Room* room) const {
    if (room == first) {
        return firstY;
    }
    if (room == second) {
        return secondY;
    }
    return -1;
}

Room* Door::goThrough(Player& player, Room* room, char direction) {
    if (room == nullptr) {
        return room;
    }

    int doorX = getX(room);
    int doorY = getY(room);
    if (doorX == -1 || doorY == -1) {
        return room;
    }

    int dx = 0;
    int dy = 0;
    if (direction == 'w') {
        dy = -1;
    } else if (direction == 'a') {
        dx = -1;
    } else if (direction == 's') {
        dy = 1;
    } else if (direction == 'd') {
        dx = 1;
    } else {
        return room;
    }

    int nextX = player.getX() + dx;
    int nextY = player.getY() + dy;
    if (nextX != doorX || nextY != doorY) {
        return room;
    }

    if (lock != nullptr && !lock->isUnlocked()) {
        if (player.hasItem(lock->getKeyId())) {
            lock->tryKey(lock->getKeyId());
        }
        if (!lock->isUnlocked()) {
            return room;
        }
    }

    Room* otherRoom = (room == first) ? second : first;
    int destX = getX(otherRoom) + dx;
    int destY = getY(otherRoom) + dy;

    player.placeAt(destX, destY);
    return otherRoom;
}