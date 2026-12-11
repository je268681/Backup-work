#include <iostream>
#include "Room.h"
#include "Player.h"
#include "Item.h"
#include "Door.h"
#include "KeyLock.h"
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    srand(time(0));

    Player player;
    Room lobby(9, 5, &player);
    Room gallery(7, 5, &player);
    Door door(&lobby, 8, 2, &gallery, 0, 2);
    KeyLock lock('k');

    lobby.setDoor(&door);
    gallery.setDoor(&door);
    door.setLock(&lock);

    Item potion('p', "potion");
    Item key('k', "key");
    lobby.placeItem(&potion, 7, 3);
    lobby.placeItem(&key, 6, 1);

    Room* currentRoom = &lobby;

    bool isRunning = true;
    while (isRunning) {
        currentRoom->draw();
        cout << "Inventory: " << player.printInventory() << endl;
        char input;
        cout << "Please use the wasd keys to move or press q to quit: ";
        cin >> input;
        if (input == 'q') {
            isRunning = false;
        } else {
            if (!player.move(input, currentRoom)) {
                Door* d = currentRoom->getDoor();
                Room* previousRoom = currentRoom;
                if (d != nullptr) {
                    currentRoom = d->goThrough(player, currentRoom, input);
                }
                if (currentRoom == previousRoom) {
                    cout << "You can't go that way." << endl;
                }
            }
        }
    }
    return 0;
}