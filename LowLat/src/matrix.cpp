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
    const int m1=A->m;
    const int m2=B->m;
    const int n2=B->n;
    struct Mat *C=new Mat();
    C->m=m1;
    C->n=n2;
    C->data.assign(static_cast<size_t>(C->m) * static_cast<size_t>(C->n), 0);
    const double *adata=A->data.data();
    const double *bdata=B->data.data();
    double *cdata=C->data.data();
    #pragma omp parallel for schedule(static) if(static_cast<long long>(m1)*m2*n2 > 100000)
    for(int i=0;i<m1;i++){
        double *__restrict Row=cdata+static_cast<size_t>(i)*n2;
        int j=0;
        for(;j+3<m2;j+=4){
            const double aij0=adata[static_cast<size_t>(i)*m2+j];
            const double aij1=adata[static_cast<size_t>(i)*m2+j+1];
            const double aij2=adata[static_cast<size_t>(i)*m2+j+2];
            const double aij3=adata[static_cast<size_t>(i)*m2+j+3];
            const double *__restrict bj0=bdata+static_cast<size_t>(j)*n2;
            const double *__restrict bj1=bj0+n2;
            const double *__restrict bj2=bj1+n2;
            const double *__restrict bj3=bj2+n2;
            #pragma omp simd
            for(int k=0;k<n2;k+=1){
                Row[k]+=(aij0*bj0[k]+aij1*bj1[k]+aij2*bj2[k]+aij3*bj3[k]);
            }
        }
        for(;j<m2;j+=1){
            const double aij=adata[static_cast<size_t>(i)*m2+j];
            const double *__restrict bj=bdata+static_cast<size_t>(j)*n2;
            #pragma omp simd
            for(int k=0;k<n2;k+=1){
                Row[k]+=(aij*bj[k]);
            }
        }

    }


    return C;
}

struct Mat *Vals(int n,int m,double val){
    struct Mat *C=new Mat();
    C->m=m;
    C->n=n;
    C->data.assign(static_cast<size_t>(m) * static_cast<size_t>(n), val);
    return C;   
}
};