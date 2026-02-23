#include <iostream>
#include <vector>
#include <chrono>
#include <thread>
#include <atomic>
#include <cstring>

using namespace std;
using namespace chrono;

// ------------------------------------------------------------
// Utility timer
// ------------------------------------------------------------
class Timer {
    high_resolution_clock::time_point start_time;
public:
    Timer() { start_time = high_resolution_clock::now(); }
    double elapsed() {
        return duration<double>(high_resolution_clock::now() - start_time).count();
    }
};

// ------------------------------------------------------------
// 1. Memory Locality
// ------------------------------------------------------------
void memory_locality_test() {
    cout << "\n[1] Memory Locality Test\n";

    const int N = 100000000;
    vector<int> v(N, 1);

    long long sum = 0;
    Timer t1;

    for (int i = 0; i < N; ++i)
        sum += v[i];

    cout << "Sequential access time: " << t1.elapsed() << "\n";

    sum = 0;
    Timer t2;

    for (int i = 0; i < N; ++i) {
        long long index = (1LL * i * 9973) % N;
        sum += v[index];
    }

    cout << "Random access time: " << t2.elapsed() << "\n";
}

// ------------------------------------------------------------
// 2. False Sharing
// ------------------------------------------------------------
struct alignas(64) PaddedCounter {
    atomic<long long> value{0};
};

void false_sharing_test() {
    cout << "\n[2] False Sharing Test\n";

    const int iterations = 100000000;

    PaddedCounter c1, c2;

    Timer t;

    std::thread t1([&]() {
        for (int i = 0; i < iterations; ++i)
            c1.value++;
    });

    std::thread t2([&]() {
        for (int i = 0; i < iterations; ++i)
            c2.value++;
    });

    t1.join();
    t2.join();

    cout << "Time with padding: " << t.elapsed() << "\n";
}

// ------------------------------------------------------------
// 3. Branch Prediction
// ------------------------------------------------------------
void branch_prediction_test() {
    cout << "\n[3] Branch Prediction Test\n";

    const int N = 100000000;
    vector<int> data(N);

    // predictable branch
    memset(data.data(), 0, N * sizeof(int));

    int sum = 0;
    Timer t1;
    for (int i = 0; i < N; ++i)
        if (data[i] == 0)
            sum++;
    cout << "Predictable branch time: " << t1.elapsed() << "\n";

    // unpredictable branch
    for (int i = 0; i < N; ++i)
        data[i] = rand() % 2;

    sum = 0;
    Timer t2;
    for (int i = 0; i < N; ++i)
        if (data[i])
            sum++;
    cout << "Unpredictable branch time: " << t2.elapsed() << "\n";
}

// ------------------------------------------------------------
// 4. Allocation Cost
// ------------------------------------------------------------
void allocation_test() {
    cout << "\n[4] Allocation Cost Test\n";

    const int N = 1000000;

    Timer t1;
    for (int i = 0; i < N; ++i) {
        string s = "performance";
    }
    cout << "Stack allocation time: " << t1.elapsed() << "\n";

    Timer t2;
    for (int i = 0; i < N; ++i) {
        string* s = new string("performance");
        delete s;
    }
    cout << "Heap allocation time: " << t2.elapsed() << "\n";
}

// ------------------------------------------------------------

int main() {
    memory_locality_test();
    false_sharing_test();
    branch_prediction_test();
    allocation_test();
}