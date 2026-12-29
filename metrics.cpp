#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

float dot(const vector<float>& a, const vector<float>& b) {
    float sum = 0;
    for (size_t i = 0; i < a.size(); i++)
        sum += a[i] * b[i];
    return sum;
}

float euclidean(const vector<float>& a, const vector<float>& b) {
    float sum = 0;
    for (size_t i = 0; i < a.size(); i++) {
        float d = a[i] - b[i];   // difference
        sum += d * d;            // square jodo
    }
    return sqrt(sum);            // square root
}
float cosine(const vector<float>& a, const vector<float>& b) {
    float lenA = sqrt(dot(a, a));               // a ki length
    float lenB = sqrt(dot(b, b));               // b ki length
    if (lenA == 0 || lenB == 0) return 0;       // 0 se divide nahi karna
    return dot(a, b) / (lenA * lenB);           // cosine formula
}

int main() {
    cout << dot({1, 1}, {1, 0}) << endl;
    cout << euclidean({1, 1}, {1, 0}) << endl;
    cout << cosine({1, 1}, {1, 0}) << endl;
    cout << cosine({1, 0}, {0, 1}) << endl;

}
