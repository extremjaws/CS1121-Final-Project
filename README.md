**Find something to do in Eastern Washington: The Video Game**
*University of Idaho CS1121 final project*

Find something to do in Eastern Washington: The Video Game is a text-adventure game showcasing several data structures and algorithms.
The project is written in C++ and has several subsystems:

- Quests: Uses a priority queue to keep track of the next important task for the player to complete
- Inventory: Uses a linked list to keep track of items in the player's inventory.
- Movement history: Keeps track of where the player has been with a stack and allows the player to backtrack.
- World: Uses a graph to represent different towns around Eastern Washington.
  - The world system also implements Dijkstra to find the shortest path between two places on the map
- A command system for the player to interact with the game
-----

Building:
Linux/macOS

Using CMake:
Run in the repository directory:
```bash
mkdir -p build && cd build
cmake ..
make
```
Then run the game:
`./game`
