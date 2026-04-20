# SmartCache CLI

A console-based application in C++ that simulates a Least Recently Used (LRU) Cache system efficiently.

## 🚀 Features
- **O(1) Time Complexity**: Optimized performance using a custom Doubly Linked List and Hash Map (`std::unordered_map`).
- **Interactive CLI**: Menu-driven interface for straightforward interaction.
- **Dynamic Capacity**: Define the cache's maximum size at runtime.
- **Robust Error Handling**: Safely handles invalid commands and types preventing unexpected crashes.
- **Metrics Tracking**: Monitors and displays cache hits and misses (Optional Requirement fulfilled).

## 🧠 Data Structures Used
1. **Doubly Linked List (`struct Node`)**: Maintains the order of cache item usage. The head points to the most recently used item while the tail targets the least recently used item.
2. **Hash Map (`std::unordered_map`)**: Associates element keys (integers) with the exact memory addresses (pointers) of nodes in the DLL, allowing for instant $O(1)$ lookups without traversing the list.

## 🛠️ How to Compile & Run

### 1. Compile the Code
You can use `g++` to compile the source code from your terminal. Since it's already compiled for you, you can optionally skip this step:
```bash
# Ensure you are inside the 'smartcache-cli' directory
g++ main.cpp -o smartcache_cli.exe
```

### 2. Run the Program
Start the compiled executable:
```bash
./smartcache_cli.exe
```

## 🎮 Command Usage

Inside the interactive application menu, you can execute the following operations:

- `PUT <key> <value>`: Insert or update a key-value pair.
- `GET <key>`: Retrieve the value corresponding to `<key>`. Returns `-1` if not found.
- `DISPLAY`: Show the current cache items ordered from Most Recent to Least Recent.
- `METRICS`: Display the total number of Cache Hits and Misses.
- `HELP`: Displays the CLI menu.
- `EXIT`: Exits the program softly.

### Example Console Session
```text
Welcome to SmartCache CLI (LRU Cache)

Enter cache capacity: 2

> PUT 1 10
> PUT 2 20
> GET 1
Output: 10

> PUT 3 30
(Evicts key 2)

> DISPLAY
Cache: [3=30] [1=10]
```
