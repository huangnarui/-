#include <iostream>
#include <vector>
#include <chrono>
#include <cmath>
using namespace std;
using namespace chrono;

//  ------  一个一个加  ------
double add_naive(const vector<double>& a) {
    double s = 0.0;
    int len = a.size();
    for (int i = 0; i < len; ++i) {
        s += a[i];
    }
    return s;
}

//  ------  两路一起加（据说可以指令级并行）  ------
double add_two(const vector<double>& a) {
    double s1 = 0.0, s2 = 0.0;
    int len = a.size();
    int i = 0;
    for (; i + 1 < len; i += 2) {
        s1 += a[i];
        s2 += a[i + 1];
    }
    // 如果剩下一个没加
    for (; i < len; ++i) {
        s1 += a[i];
    }
    return s1 + s2;
}

// 计时辅助
double time_func(double (*f)(const vector<double>&), const vector<double>& arr, int rep) {
    f(arr); // 预热
    auto start = high_resolution_clock::now();
    for (int r = 0; r < rep; ++r) {
        f(arr);
    }
    auto end = high_resolution_clock::now();
    double total = duration<double>(end - start).count();
    return total / rep;
}

int main() {
    int lens[] = { 100000, 1000000, 10000000, 50000000 };
    int num = 4;

    cout << "length,time_naive,time_two,speedup" << endl;
    for (int k = 0; k < num; ++k) {
        int n = lens[k];
        vector<double> arr(n, 1.0);   // 全1，总和应为n

        int rep = 200;
        if (n >= 10000000) rep = 10;
        if (n >= 50000000) rep = 3;

        double t1 = time_func(add_naive, arr, rep);
        double t2 = time_func(add_two, arr, rep);

        cout << n << "," << t1 << "," << t2 << "," << t1 / t2 << endl;

        // 验证结果
        double v1 = add_naive(arr);
        double v2 = add_two(arr);
        if (fabs(v1 - n) > 1e-6 || fabs(v2 - n) > 1e-6) {
            cerr << "求和错误" << endl;
            return 1;
        }
        cout << "   n=" << n << " ok" << endl;
    }
    return 0;
}