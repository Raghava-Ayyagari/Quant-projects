#include <bits/stdc++.h>
#include <thread>
#include <typeinfo>
#include "matrix.h"
#include <omp.h>


namespace LinAlg{
void RowProcess(struct Mat *A,struct Mat *B,struct Mat *C,int i){
    for(int j=0;j<A->n;j+=1){
        if(i<0||i>=A->m||j<0||j>=A->n){
            std::cerr<<"Out of bounds acsess\n";
            return;
        }
        int val=(A->data[i*A->n+j]);
        for(int k=0;k<B->n;k+=1){
            (C->data[i*C->n+k])+=(val*((B->data[j*B->n+k])));
        }
    }
}

struct Mat * Matmul(struct Mat *A,struct Mat *B){
    if(A->m<=0||A->n<=0||B->m<=0||B->n<=0||A->n!=B->m){
        std::cerr<<"Dimension mismatch A->rows!=B->cols\n";
        return nullptr;
    }
    struct Mat *C=new Mat();
    C->m=A->m;
    C->n=B->n;
    std::vector<int> Cdata(C->m*C->n,0);
    C->data.assign(static_cast<size_t>(C->m) * static_cast<size_t>(C->n), 0);
    
    #pragma omp parallel for schedule(static) if(A->m > 64)
    for(int i=0;i<A->m;i++){
    RowProcess(A,B,C,i);
    }


    return C;
}

struct Mat *Vals(int n,int m,int val){
    struct Mat *C=new Mat();
    C->m=m;
    C->n=n;
    std::vector<int> Cdata(m*n,val);
    C->data.assign(static_cast<size_t>(m) * static_cast<size_t>(n), val);
    return C;   
}
};