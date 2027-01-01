#ifndef MATRIX_H
#define MATRIX_H

#include <bits/stdc++.h>
#include <thread>
#include <typeinfo>

namespace LinAlg{
struct Mat{
    int m;
    int n;
    std::vector<int> data;
};

void RowProcess(struct Mat *A,struct Mat *B,struct Mat *C,int i);
struct Mat * Matmul(struct Mat *A,struct Mat *B);
struct Mat *Vals(int n,int m,int val);
}
#endif