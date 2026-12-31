#include <iostream>
#include <vector>
using namespace std;

// square root ki zaroorat nahi, sirf compare karna hai
float dist(const vector<float>& a, const vector<float>& b) {
    float sum = 0;
    for (size_t i = 0; i < a.size(); i++) {
        float d = a[i] - b[i];
        sum += d * d;
    }
    return sum;
}

int main() {
    vector<vector<float>> data = {{1, 1}, {2, 1}, {8, 8}, {9, 8}};
    vector<vector<float>> centroids = {data[0], data[2]};   // A aur C
    size_t k = 2, dim = 2;
    vector<int> group(data.size(), -1);   // abhi koi group nahi

    for (int iter = 0; iter < 100; iter++) {
        bool changed = false;

        // 1. har point ko paas wale centroid mein daalo
        for (size_t i = 0; i < data.size(); i++) {
            int best = 0;
            for (size_t c = 1; c < k; c++)
                if (dist(data[i], centroids[c]) < dist(data[i], centroids[best]))
                    best = c;
            if (group[i] != best) { group[i] = best; changed = true; }
        }
        if (!changed) break;   // groups same, to ruk jao

        // 2. har group ka average = naya centroid
        for (size_t c = 0; c < k; c++) {
            vector<float> sum(dim, 0);
            int count = 0;
            for (size_t i = 0; i < data.size(); i++)
                if (group[i] == (int)c) {
                    for (size_t j = 0; j < dim; j++) sum[j] += data[i][j];
                    count++;
                }
            if (count > 0)   // khaali group mein divide nahi
                for (size_t j = 0; j < dim; j++) centroids[c][j] = sum[j] / count;
        }
    }

    for (size_t c = 0; c < k; c++)
        cout << centroids[c][0] << " " << centroids[c][1] << endl;
}
