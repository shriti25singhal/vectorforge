#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;

struct VectorStore {                 // saari cheezein ek dabbe mein
    size_t dim;                      // har vector mein kitne numbers
    vector<int> ids;                 // IDs ki list
    vector<vector<float>> data;      // vectors ki list
    unordered_set<int> used;         // kaun si ID le li gayi hai

    bool add(int id, const vector<float>& v) {
        if (v.size() != dim) return false;   // size galat
        if (used.count(id)) return false;    // ID pehle se hai
        used.insert(id);
        ids.push_back(id);                   // list mein jodo
        data.push_back(v);
        return true;
    }
};

int main() {
    VectorStore store;
    store.dim = 2;
    store.add(101, {1, 0});
    store.add(102, {0, 1});
    store.add(101, {1, 1});
    store.add(103, {1, 2});
    cout << store.ids.size() << endl;    // kitne vectors save hue
}
