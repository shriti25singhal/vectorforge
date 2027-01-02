#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <unordered_set>
using namespace std;

float euclidean(const vector<float>& a, const vector<float>& b) {
    float sum = 0;
    for (size_t i = 0; i < a.size(); i++) {
        float d = a[i] - b[i];
        sum += d * d;
    }
    return sqrt(sum);
}
vector<vector<float>> kmeans(const vector<vector<float>>& data, size_t nlist) {
    // starting centroids: data mein se barabar doori par
    vector<vector<float>> centroids;
    for (size_t c = 0; c < nlist; c++)
        centroids.push_back(data[c * data.size() / nlist]);

    vector<int> group(data.size(), -1);
    for (int iter = 0; iter < 100; iter++) {
        bool changed = false;
        for (size_t i = 0; i < data.size(); i++) {
            int best = 0;
            for (size_t c = 1; c < nlist; c++)
                if (euclidean(data[i], centroids[c]) < euclidean(data[i], centroids[best]))
                    best = c;
            if (group[i] != best) { group[i] = best; changed = true; }
        }
        if (!changed) break;

        for (size_t c = 0; c < nlist; c++) {
            vector<float> sum(data[0].size(), 0);
            int count = 0;
            for (size_t i = 0; i < data.size(); i++)
                if (group[i] == (int)c) {
                    for (size_t j = 0; j < sum.size(); j++) sum[j] += data[i][j];
                    count++;
                }
            if (count > 0)
                for (size_t j = 0; j < sum.size(); j++) centroids[c][j] = sum[j] / count;
        }
    }
    return centroids;
}
int main() {
    vector<int> ids = {101, 102, 103, 104};                          // A B C D
    vector<vector<float>> data = {{1, 1}, {2, 1}, {8, 8}, {9, 8}};
    vector<vector<float>> centroids = kmeans(data, 2);          // k-means se
    vector<float> q = {8, 7};
    size_t k = 3, nprobe = 1;

    // 1. lists banao: har point apne paas wale centroid ki list mein
    vector<vector<int>> lists(centroids.size());
    for (size_t i = 0; i < data.size(); i++) {
        size_t best = 0;
        for (size_t c = 1; c < centroids.size(); c++)
            if (euclidean(data[i], centroids[c]) < euclidean(data[i], centroids[best]))
                best = c;
        lists[best].push_back(i);
    }

    // 2. centroids ko query se doori ke hisaab se sort karo
    vector<pair<float, int>> order;
    for (size_t c = 0; c < centroids.size(); c++)
        order.push_back({euclidean(q, centroids[c]), (int)c});
    sort(order.begin(), order.end());

    // 3. sirf paas wali nprobe lists mein search karo
    vector<pair<float, int>> results;
    for (size_t p = 0; p < nprobe && p < order.size(); p++)
        for (int i : lists[order[p].second])
            results.push_back({euclidean(q, data[i]), ids[i]});
    sort(results.begin(), results.end());

    for (size_t i = 0; i < k && i < results.size(); i++)
        cout << results[i].second << " " << results[i].first << endl;

      // 4. brute force: har point check karo
    vector<pair<float, int>> exact;
    for (size_t i = 0; i < data.size(); i++)
        exact.push_back({euclidean(q, data[i]), ids[i]});
    sort(exact.begin(), exact.end());

    // 5. Recall@K
    unordered_set<int> truth;                  // sahi Top-K IDs
    for (size_t i = 0; i < k && i < exact.size(); i++)
        truth.insert(exact[i].second);
    int common = 0;
    for (size_t i = 0; i < k && i < results.size(); i++)
        if (truth.count(results[i].second)) common++;
    cout << "Recall: " << (float)common / truth.size() << endl;
}
