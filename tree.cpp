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

struct Error : public runtime_error {
    using runtime_error::runtime_error;
};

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
class BTree {
private:
    fstream file;
    u64 root = 0;
    u64 next = 1;

    u64 allocate() {
        return next++;
    }

    void write(u64 id, const char *block) {
        file.seekp(static_cast<streamoff>(id * BLOCK_SIZE));
        if (!file.write(block, BLOCK_SIZE).flush()) {
            throw Error("could not write to the index file");
        }
    }

    //need to keep header block synced with root and next
    void writeHeader() {
        char block[BLOCK_SIZE] = {};
        memcpy(block, MAGIC, 8);
        put(block, 8, root);
        put(block, 16, next);
        write(0, block);
    }

    Node readNode(u64 id) {
        char block[BLOCK_SIZE];
        file.seekg(static_cast<streamoff>(id * BLOCK_SIZE));
        if (!file.read(block, BLOCK_SIZE)) {
            throw Error("could not read from the index file");
        }
        Node node;
        node.id = get(block, 0);
        node.parent = get(block, 8);
        u64 num = get(block, 16);
        if (node.id != id || num > MAX_KEYS) {
            throw Error("invalid node id or number of keys");
        }

        node.num = static_cast<int>(num);
        for (int i = 0; i < node.num; i++) {
            node.keys[i] = get(block, KEYS_AT + 8 * i);
            node.values[i] = get(block, VALUE_AT + 8 * i);
        }
        for (int i = 0; i <= node.num; i++) {
            node.children[i] = get(block, CHILDREN_AT + 8 * i);
        }
        return node;
    }

    void writeNode(const Node &node) {
        char block[BLOCK_SIZE] = {};
        put(block, 0, node.id);
        put(block, 8, node.parent);
        put(block, 16, node.num);
        for (int i = 0; i < node.num; i++) {
            put(block, KEYS_AT + 8 * i, node.keys[i]);
            put(block, VALUE_AT + 8 * i, node.values[i]);
        }
        for (int i = 0; i <= node.num; i++) {
            put(block, CHILDREN_AT + 8 * i, node.children[i]);
        }
        write(node.id, block);
    }

    //
    u64 split(Node &node, u64 &val, u64 &right, u64 &key) {
       const int mid = DEGREE - 1;
       const u64 upVal = node.values[mid];
         const u64 upKey = node.keys[mid];

        Node sibling;
        sibling.id = allocate();
        sibling.parent = node.parent;
        sibling.num = MAX_KEYS - mid - 1;

        for(int i = 0; i < sibling.num; i++) {
            sibling.keys[i] = node.keys[mid + 1 + i];
            sibling.values[i] = node.values[mid + 1 + i];
        }
        for (int i = 0; i <= sibling.num; i++) {
            sibling.children[i] = node.children[mid + 1 + i];
            node.children[mid + 1 + i] = 0;
        }
        node.num = mid;
        (key < upKey ? node : sibling).add(key, val, right);

        u64 pid = node.parent;
        if (pid == 0) {
            pid = allocate();
            node.parent = sibling.parent = pid = root;
            Node newRoot;
            newRoot.id = pid;
            newRoot.children[0] = node.id;
            writeNode(newRoot);
        }
        writeNode(node);
        writeNode(sibling);
        //need to reassign parent to the children of the sibling node
        for (int i = 0; i <= sibling.num; i++) {
            if (sibling.children[i] == 0) continue;
            Node child = readNode(sibling.children[i]);
            child.parent = sibling.id;
            writeNode(child);
    }
    writeHeader();


    key = upKey;
    val = upVal;
    right = sibling.id;
    return pid;
    }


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
    } //end of create function


BTree(const string &path, bool write) {
    if(!fs::is_regular_file(path)) {
        //make error handling struct
    }
    //write the magic number to the file
        // //open in read only or binary mode based on flag
        auto mode = ios::in | ios::binary;
        if (write) mode |= ios::out;
        file.open(path, mode);
        if (!file) throw Error("failed to open " + path + " ");

        char block[BLOCK_SIZE];
        u64 size = fs::file_size(path);
        if (file.read(block, BLOCK_SIZE) && size >= BLOCK_SIZE && memcmp(block, MAGIC, 8) == 0) {
            u64 root = get(block, 8);
            u64 next = get(block, 16);
        if (root < next && next <= size / BLOCK_SIZE && next >=1) 
    return;
        }
        throw Error(" " + path + " is not a valid B-tree file");
}

bool search(u64 key, u64 &value) {
    
    u64 id = root;
    while (id && id !=0) {
        Node node = readNode(id);
        int i = node.spot(key);
        if (i < node.num && node.keys[i] == key) {
            value = node.values[i];
            return true;
    }
    id = node.children[i];
    }
    return false;
    }

    bool insert(u64 key, u64 value) {
        if (root == 0) {
            Node lead;
            lead.id = allocate();
            root = allocate();
            lead.add(key, value, 0);
            writeNode(lead);
            writeHeader();
            return 1;
        }

        Node node = readNode(root);
        while (true) {
            int i = node.spot(key);
            if (i < node.num && node.keys[i] == key) {
                return false;
            }
            if (node.is_leaf()) {
                break;
            }
            node = readNode(node.children[i]);
        }

        u64 right = 0;
        if (node.num == MAX_KEYS) {
            //split the node
            //note: NEED SPLIT FUNCTION
            u64 pid; 
        }
        node.add(key, value, right);
        writeNode(node);
        writeHeader();
        return 1;

    } //end of insert

    //traverse function needed
    //one at a time
    void traverse(const function<void(u64, u64)> &visit) {
        vector<pair<u64, int>> stack;
        if(root && root != 0) stack.push_back({root, 0});
        while (!stack.empty()) {    
            auto [id, i] = stack.back();
            stack.pop_back();
            Node node = readNode(id);
            if (node.is_leaf()) {
                for (int j = 0; j < node.num; j++) {
                    visit(node.keys[j], node.values[j]);
                }
                continue;
            } 
            if (i > 0) {
                visit(node.keys[i - 1], node.values[i - 1]);
            }
            if (i < node.num) {
                stack.push_back({id, i + 1});
                stack.push_back({node.children[i], 0});
        }
    }
}
};       

//quick trim function to remove whitespace from the beginning and end of a string
//ensures clean input for the BTree functions - processing
string trim(const string &s) {
    size_t start = s.find_first_not_of(" \t\n\r");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\n\r");
    return s.substr(start, end - start + 1);
}

//with input validation
//converts string to unsigned 64 bit integer
// need this to ensure that the input is a valid unsigned integee
u64 to_u64(const string &s) {
    string phrase = trim(s);
    Error err(" " + phrase + " is not a valid unsigned integer");
    if (phrase.empty()) throw err;
    u64 x = 0;
    for (char c : phrase) {
        if (c < '0' || c > '9') throw err;
        u64 digit = c - '0';
        if (x > (UINT64_MAX - digit) / 10) throw err;
        x = x * 10 + digit;
}
    return x;
}

void readCsv(const string &filename, const function<void(u64, u64)> &visit) {
    ifstream in(filename); 
    if (!in) throw Error("failed to open " + filename);
    string line;
    for (int fig = 1; getline(in, line); fig++) {
        if (fig == 1 && line.rfind("\xEF\xBB\xBF", 0) == 0) {
            line.erase(0,3);
        }
        if (trim(line).empty()) continue;
        
    
}
