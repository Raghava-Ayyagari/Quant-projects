#include <bits/stdc++.h>
#include "matrix.h"
#include <chrono>
#include <fstream>
#include <cmath>

std::vector<std::pair<double,double>> measure(int r,int N){
    std::vector<std::pair<double,double>> Ans;
    for(int n=1;n<=100;n+=1){
        std::cout<<"processing nxn n= "<<n;
        struct LinAlg::Mat *A=LinAlg::Vals(n,n,1);
        struct LinAlg::Mat *B=LinAlg::Vals(n,n,1);
        float avg=0.0;
        float std=0.0;
        for(int i=0;i<r;i+=1){
            auto start=std::chrono::high_resolution_clock::now();
            for(int j=0;j<N;j+=1){
                struct LinAlg::Mat *C=LinAlg::Matmul(A,B);
            }
            auto end=std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration<double, std::micro>(end - start).count();
            duration=duration/N;
            avg+=duration;
            std+=duration*duration;
        }
        std=(std-(avg*avg)/r)/(r-1);
        avg=avg/r;
        std=std::sqrt(std);
        Ans.push_back({avg,std});
        std::cout<<"     finished n= "<<n<<"\n";
    }
    return Ans;
}

int main(){
    std::vector<std::pair<double,double>> Data=measure(10,300);
    std::cout<<"got data\n";
    std::ofstream out("./build/CppOutput.bin", std::ios::binary);
    out.write(reinterpret_cast<const char*>(Data.data()), Data.size() * sizeof(std::pair<double, double>));
}