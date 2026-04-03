#include <iostream>
#include <vector>
#include <chrono>
#include <cmath>
using namespace std;
using namespace chrono;

//  ----------  方法1 ： 按列访问，最朴素 ----------
vector<double> fun1(const vector<double>& M, const vector<double>& v, int n) {
    vector<double> ans(n, 0.0);
    for (int j = 0; j < n; ++j) {
        double tmp = 0.0;
        for (int i = 0; i < n; ++i) {
            tmp += M[i * n + j] * v[i];
        }
        ans[j] = tmp;
    }
    return ans;
}

//  ----------  方法2 ： 行优先，应该更快 ----------
vector<double> fun2(const vector<double>& M, const vector<double>& v, int n) {
    vector<double> ans(n, 0.0);
    for (int i = 0; i < n; ++i) {
        double vi = v[i];
        const double* row = &M[i * n];
        for (int j = 0; j < n; ++j) {
            ans[j] += row[j] * vi;
        }
    }
    return ans;
}

// 测时间   --  传函数指针
double get_time(vector<double>(*f)(const vector<double>&, const vector<double>&, int),
    const vector<double>& M, const vector<double>& v, int n, int loop) {
    f(M, v, n);   // 先跑一次预热
    auto t1 = high_resolution_clock::now();
    for (int k = 0; k < loop; ++k) {
        f(M, v, n);
    }
    auto t2 = high_resolution_clock::now();
    double dt = duration<double>(t2 - t1).count();
    return dt / loop;
}

int main() {
    int size_list[] = { 256, 512, 1024, 2048 };
    int num = 4;

    cout << "n,time1,time2,speedup" << endl;
    for (int idx = 0; idx < num; ++idx) {
        int n = size_list[idx];
        // 造数据：矩阵元素 i+j ，向量元素全1
        vector<double> A(n * n);
        vector<double> x(n, 1.0);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                A[i * n + j] = i + j;
            }
        }

        // 重复次数  小n多跑几次
        int rep = 1;
        if (n <= 512) rep = 100;
        else if (n <= 1024) rep = 20;
        else rep = 5;

        double t1 = get_time(fun1, A, x, n, rep);
        double t2 = get_time(fun2, A, x, n, rep);

        cout << n << "," << t1 << "," << t2 << "," << t1 / t2 << endl;

        // 简单验证正确性（检查第一列）
        vector<double> y1 = fun1(A, x, n);
        vector<double> y2 = fun2(A, x, n);
        double expect = 0.0;
        for (int i = 0; i < n; ++i) expect += (i + 0) * 1.0;
        if (fabs(y1[0] - expect) > 1e-6 || fabs(y2[0] - expect) > 1e-6) {
            cerr << "结果算错了！" << endl;
            return 1;
        }
        cout << "   n=" << n << " 正确" << endl;
    }
    return 0;
}