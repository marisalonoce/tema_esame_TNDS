#ifndef RandomGen_hpp
#define RandomGen_hpp
#include <cmath>
#include <iostream>
#include "funzioni.hpp"
#define pi 3.14159
using namespace std;

class RandomGen {
public:
    RandomGen(unsigned int v){
        m_a = 1664525;
        m_c = 1013904223;
        m_m = 1<<31;
        m_seed = v;
    };
    ~RandomGen(){;};
    
    void SetA(unsigned int a) {m_a=a;}
    void SetC(unsigned int c) {m_c=c;}
    void SetM(unsigned int m) {m_m=m;}
    
    double Rand( );                                  // distribuzione uniforme tra 0 e 1
    double Unif(double xmin, double xmax);           // distribuzione uniforme tra xmin e xmax
    double Exp(double lambda);                       // distribuzione esponenziale con costante lambda
    double Gaus(double mean, double sigma);          // distribuzione gaussiana (Box-Muller)
    double GausAR(double mean, double sigma, FunzioneBase &f, double a, double b);  // distribuzione gaussiana (Accept-Reject)
    double ExpAR (FunzioneBase &f, double a, double b);

private:
    unsigned int m_a, m_c, m_m;
    unsigned int m_seed;
};

double RandomGen::Rand(){
    m_seed = (m_a*m_seed+m_c) % m_m;
    return ((m_a*m_seed+m_c) % m_m)/(double)m_m;
}

double RandomGen::Unif(double xmin, double xmax){
    return (xmax - xmin)*Rand()+xmin;
}

double RandomGen::Exp(double lambda){
    return -(log(1-Rand()))/lambda;
}

double RandomGen::Gaus(double mean, double sigma){
    double s=Rand();
    double t=Rand();
    double x=sqrt(-2.*log(1.-s))*cos(2.*pi*t);
    return mean+x*sigma;
}

double RandomGen::GausAR(double mean, double sigma,FunzioneBase &f, double a, double b){
    double max = f.Eval(mean);
    double x;
    double y;
    double check;
    
    do{
        x = Unif(a,b);
        y = Unif(0,max);
        check = f.Eval(x);
    }while (y > check);
    return x;
}

/*double RandomGen::ExpAR(FunzioneBase &f, double a, double b){
    double max = f.Eval(b);
    double x;
    double y;
    double check;
    
    do{
        x = Unif(a,b);
        y = Unif(0,max);
        check = f.Eval(x);
    }while (y > check);
    return x;
}*/



#endif
