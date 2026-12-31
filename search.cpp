#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>   // sort ke liye
using namespace std;

float euclidean(const vector<float>& a, const vector<float>& b) {
    float sum = 0;
    for (size_t i = 0; i < a.size(); i++) {
        float d = a[i] - b[i];
        sum += d * d;
    }
    return sqrt(sum);
}

int main() {
    vector<int> ids = {101, 102, 103};
    vector<vector<float>> data = {{1, 0}, {0, 1}, {1, 2}};
    vector<float> q = {1, 0};            // query
    size_t k = 2;                        // kitne results chahiye

    vector<pair<float, int>> results;    // (distance, ID) ki jodi
    for (size_t i = 0; i < data.size(); i++)
        results.push_back({euclidean(q, data[i]), ids[i]});

    sort(results.begin(), results.end());   // chhoti distance pehle

    for (size_t i = 0; i < k && i < results.size(); i++)
        cout << results[i].second << " " << results[i].first << endl;
}
