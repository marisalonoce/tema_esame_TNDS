#ifndef integrale_hpp
#define integrale_hpp
#include "funzioni.hpp"

class Integral {
public:
    virtual double integrale (FunzioneBase &f, unsigned int nstep)=0;
    double GetA (){return m_a;};
    double GetB (){return m_b;};
    void SetA (double a){m_a =a;};
    void SetB (double b){m_b =b;};


protected:
    double m_a, m_b;
};

class Simpson : public Integral {
public:
    Simpson(){
        m_a=0;
        m_b=0;
    }
    Simpson(double xmin, double xmax){
        m_a= xmin;
        m_b=xmax;
    }
    double integrale (FunzioneBase &f, unsigned int nstep) override;
};

double Simpson::integrale (FunzioneBase &f, unsigned int nstep){
    if (nstep%2 !=0){
        cout << "il numero di passi deve essere pari"<< endl;
        exit(-2);
    }
    
    double area = 0;
    double h = fabs(GetA()-GetB())/nstep;
    for (int i=0; i<nstep+1; i++){
        if (i==0 or i==nstep){
            area = area + f.Eval(GetA()+i*h)/3.;
            //cout << "i =0 o i=nstep" << endl;
        }
        
        if (i%2==0 and i!=nstep and i!=0){
            area = area + 2.*f.Eval(GetA()+i*h)/3.;
            //cout << f.Eval(GetA()+i*h) << endl;
            //cout << "i pari" << endl;
            //cout << "area" << area << endl;
        }
        
        if (i%2!=0){
            area = area + 4.*f.Eval(GetA()+i*h)/3.;
            //cout << f.Eval(GetA()+i*h) << endl;
            //cout << "i dispari" << endl;
            //cout << "area" << area << endl;
        }
    }
        return area*h;
    
}

#endif