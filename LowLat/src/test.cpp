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
        double avg=0.0;
        double std=0.0;
        struct LinAlg::Mat *C=nullptr;
        for(int i=0;i<r;i+=1){
            auto start=std::chrono::high_resolution_clock::now();
            for(int j=0;j<N;j+=1){
                struct LinAlg::Mat *C=LinAlg::Matmul(A,B);
            }
            auto end=std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration<double, std::micro>(end - start).count();
            int a=C->data[0];
            delete C;
            C=nullptr;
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

std::vector<double> measure2(int N,int lo,int hi){
    std::vector<double> Ans;
    for(int n=lo;n<=hi;n+=1){
        std::cout<<"processing nxn n= "<<n;
        struct LinAlg::Mat *A=LinAlg::Vals(n,n,1);
        struct LinAlg::Mat *B=LinAlg::Vals(n,n,1);
        double avg=0.0;
        double std=0.0;
        struct LinAlg::Mat *C=nullptr;
        for(int i=0;i<1;i+=1){
            auto start=std::chrono::high_resolution_clock::now();
            for(int j=0;j<N;j+=1){
                struct LinAlg::Mat *C=LinAlg::Matmul(A,B);
            }
            auto end=std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration<double, std::micro>(end - start).count();
            int a=C->data[0];
            delete C;
            C=nullptr;
            duration=duration/N;
            avg+=duration;
            std+=duration*duration;
        }
        avg=avg;
        Ans.push_back(avg);
        std::cout<<"     finished n= "<<n<<"\n";
    }
    return Ans;
}

int main(int argc,char *argv[]){
    if(argc>1){
        if(std::string(argv[1])=="F"){
            std::vector<double> Data=measure2(100,200,300);
            std::cout<<"got data\n";
            std::ofstream out("./build/CppOutput.bin", std::ios::binary);
            out.write(reinterpret_cast<const char*>(Data.data()), Data.size() * sizeof(double));
        }
    }
    else if(argc==1||std::string(argv[1])=="T"){
        std::vector<std::pair<double,double>> Data=measure(10,600);
        std::cout<<"got data\n";
        std::ofstream out("./build/CppOutput.bin", std::ios::binary);
        out.write(reinterpret_cast<const char*>(Data.data()), Data.size() * sizeof(std::pair<double, double>));
    }
    else{
        std::cout<<"Usage: ./build/LinAlg <T|F> for measure std\n";
    }

}