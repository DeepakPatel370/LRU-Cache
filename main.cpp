#include <iostream>
#include <unordered_map>
#include <string>
#include <sstream>

using namespace std;

// Doubly Linked List Node
struct Node {
    int key;
    int value;
    Node* prev;
    Node* next;
    Node(int k, int v) : key(k), value(v), prev(nullptr), next(nullptr) {}
};

class LRUCache {
private:
    int capacity;
    unordered_map<int, Node*> cacheMap;
    Node* head;
    Node* tail;
    
    // Enhancements: metrics
    int hits;
    int misses;

    void removeNode(Node* node) {
        Node* prevNode = node->prev;
        Node* nextNode = node->next;
        prevNode->next = nextNode;
        nextNode->prev = prevNode;
    }

    void addToHead(Node* node) {
        Node* nextNode = head->next;
        head->next = node;
        node->prev = head;
        node->next = nextNode;
        nextNode->prev = node;
    }

public:
    LRUCache(int cap) : capacity(cap), hits(0), misses(0) {
        head = new Node(-1, -1);
        tail = new Node(-1, -1);
        head->next = tail;
        tail->prev = head;
    }

    ~LRUCache() {
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    int get(int key) {
        if (cacheMap.find(key) != cacheMap.end()) {
            Node* node = cacheMap[key];
            removeNode(node);
            addToHead(node);
            hits++;
            return node->value;
        }
        misses++;
        return -1;
    }

    int put(int key, int value) {
        int evictedKey = -1;
        if (cacheMap.find(key) != cacheMap.end()) {
            Node* node = cacheMap[key];
            node->value = value;
            removeNode(node);
            addToHead(node);
        } else {
            if (cacheMap.size() == capacity) {
                // Evict LRU from tail
                Node* lruNode = tail->prev;
                evictedKey = lruNode->key;
                removeNode(lruNode);
                cacheMap.erase(lruNode->key);
                delete lruNode;
            }
            Node* newNode = new Node(key, value);
            addToHead(newNode);
            cacheMap[key] = newNode;
        }
        return evictedKey; // Return evicted key to show in console if needed, or -1
    }

    void display() {
        if (cacheMap.empty()) {
            cout << "Cache is empty." << endl;
            return;
        }
        cout << "Cache: ";
        Node* current = head->next;
        while (current != tail) {
            cout << "[" << current->key << "=" << current->value << "] ";
            current = current->next;
        }
        cout << endl;
    }

    void displayMetrics() {
        cout << "Metrics - Hits: " << hits << ", Misses: " << misses << endl;
    }
};

void printMenu() {
    cout << "\n===============================" << endl;
    cout << "       SmartCache CLI Menu       " << endl;
    cout << "===============================" << endl;
    cout << "Commands:" << endl;
    cout << "  PUT <key> <value>  : Insert/update a key-value pair" << endl;
    cout << "  GET <key>          : Retrieve value for <key>" << endl;
    cout << "  DISPLAY            : Show current cache state" << endl;
    cout << "  METRICS            : Show cache hits and misses" << endl;
    cout << "  HELP               : Show this menu again" << endl;
    cout << "  EXIT               : Terminate program" << endl;
    cout << "===============================" << endl;
}

bool processCommand(const string& line, LRUCache* lruCache) {
    if (line.empty()) return true;

    stringstream ss(line);
    string cmd;
    ss >> cmd;
    
    // Convert cmd to uppercase
    for (char &c : cmd) c = toupper(c);

    if (cmd == "EXIT") {
        cout << "Exiting SmartCache CLI. Goodbye!" << endl;
        return false;
    } else if (cmd == "PUT") {
        string keyStr, valStr;
        if (ss >> keyStr >> valStr) {
            try {
                int k = stoi(keyStr);
                int v = stoi(valStr);
                int evicted = lruCache->put(k, v);
                if (evicted != -1) {
                    cout << "(Evicts key " << evicted << ")" << endl;
                }
            } catch (...) {
                cout << "Error: Keys and values must be integers." << endl;
            }
        } else {
            cout << "Error: Invalid syntax. Usage: PUT <key> <value>" << endl;
        }
    } else if (cmd == "GET") {
        string keyStr;
        if (ss >> keyStr) {
            try {
                int k = stoi(keyStr);
                int result = lruCache->get(k);
                cout << "Output: " << result << endl;
            } catch (...) {
                cout << "Error: Key must be an integer." << endl;
            }
        } else {
            cout << "Error: Invalid syntax. Usage: GET <key>" << endl;
        }
    } else if (cmd == "DISPLAY") {
        lruCache->display();
    } else if (cmd == "METRICS") {
        lruCache->displayMetrics();
    } else if (cmd == "HELP") {
        printMenu();
    } else {
         cout << "Error: Unknown command '" << cmd << "'." << endl;
    }
    return true;
}

int main() {
    cout << "Welcome to SmartCache CLI (LRU Cache)\n" << endl;
    int capacity;
    
    while (true) {
        cout << "Enter cache capacity: ";
        string input;
        getline(cin, input);
        stringstream ss(input);
        if (ss >> capacity && capacity > 0) {
            break;
        }
        cout << "Error: Invalid capacity. Please enter a positive integer." << endl;
    }

    LRUCache lruCache(capacity);
    cout << "\nLRU Cache initialized with capacity " << capacity << "." << endl;
    printMenu();

    string line;
    while (true) {
        cout << "\n> ";
        if (!getline(cin, line)) {
            break; // EOF
        }
        if (!processCommand(line, &lruCache)) {
            break;
        }
    }

    return 0;
}
