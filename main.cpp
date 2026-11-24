#include <iostream>
#include "Room.h"
#include "Player.h"
#include "Item.h"
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    srand(time(0));

    Player player;
    Room room(20, 10, &player);

    Item key('k', "key");
    room.placeItem(&key, 2, 2);

    bool isRunning = true;
    while (isRunning) {
        room.draw();
        cout << "Inventory: " << player.printInventory() << endl;
        char input;
        cout << "Please use the wasd keys to move or press q to quit: ";
        cin >> input;
        if (input == 'q') {
            isRunning = false;
        } else {
            player.move(input, &room);
        }
    }
    return 0;
}