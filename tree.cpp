// At most 3 nodes are held in memory at any time.
#include <cstdio>
#include <string>
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <utility>
#include <vector>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>

using namespace std;

namespace fs = filesystem;
using u64 = uint64_t;

constexpr int BLOCK_SIZE = 4096;
//magic
constexpr char MAGIC[] = "DEADBEEF";
constexpr int DEGREE = 4;

constexpr int MAX_KEYS = (DEGREE - 1)*2;
constexpr int MAX_CHILDREN = 2 * DEGREE;

//make sure to include error handling

void put(char *block, int offset, u64 x) {
    for (int i = 7; i >= 0; i--, x >>= 8) {
        block[offset + i] = x & 0xFF; //must be char
    }
}

u64 get(const char *block, int offset) {
    u64 x = 0;
    for (int i = 0; i < 8; i++) {
        x = (x << 8) | (static_cast<unsigned char>(block[offset + i]));
    }
    return x;
}

//must make offsets in order to use in the struct contruction
//will then be used in the tree node struct to access the data in the block

constexpr int KEYS_AT = 24;
constexpr int VALUE_AT = KEYS_AT + 8 * MAX_KEYS;
constexpr int CHILDREN_AT = VALUE_AT + 8 * MAX_KEYS;

struct Node {
    u64 id = 0;
    u64 parent = 0;
    int num = 0;  
    u64 keys [MAX_KEYS] = {};
    u64 values[MAX_KEYS] = {};
    u64 children[MAX_CHILDREN] = {};

    bool is_leaf() const {
        return all_of(children, children + MAX_CHILDREN,
            [](u64 child) { return child == 0; });
    }

    int spot(u64 key) const {
        return lower_bound(keys, keys + num, key) - keys;
    }

    void add(u64 key, u64 value, u64 right) {
        int i = spot(key);
        for (int j = num; j > i; j--) {
            keys[j] = keys[j - 1];
            values[j] = values[j - 1];
            children[j + 1] = children[j];
        }
        keys[i] = key;
        values[i] = value;
        children[i + 1] = right;
        num++;


    }
};

//BTREE CLASS!!!
class Btree {
private:
    fs::path path;
    fstream file;

public:
    static void create(const fs::path &path) {
        FILE *f = fopen(path.c_str(), "wbx");
        // Adding the x makes fopen fail if the file already exists.
        if (!f) {
            throw runtime_error("failed to create " + path.string() + " (does it already exist?)");
        }
        char block[BLOCK_SIZE] = {};
        memcpy(block, MAGIC, 8);
        put(block, 16, 1);
        bool pass = fwrite(block, 1, BLOCK_SIZE, f) == BLOCK_SIZE;
        pass = fclose(f) == 0 && pass;
        if (!pass) {
            //throw Error("failed to create " + path);
        }
    }
}

BTree(const string &path, bool write) {
    if(!fs::is_regular_file(path)) {
        //make error handling struct
    }
    //write the magic number to the file
        // //open in read only or binary mode based on flag
        auto mode = ios::in | ios::binary;
        if (write) mode |= ios::out;
        file.open(path, mode);
}

