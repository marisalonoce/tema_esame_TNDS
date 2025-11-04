#ifndef integrale_MC_hpp
#define integrale_MC_hpp
#include "funzioni.hpp"
#include "RandomGen.hpp"
#include <vector>

class Integral_MC {
public:
    Integral_MC(){
        m_gen = NULL;
        m_a =0;
        m_b=0;
        m_err=0;
    }
    Integral_MC(unsigned int seed, double xmin, double xmax){
        m_gen = new RandomGen (seed);
        m_a = xmin;
        m_b = xmax;
        m_err =0;
    }

    Integral_MC(unsigned int seed, double xmin, double xmax, double err){
        m_gen = new RandomGen (seed);
        m_a = xmin;
        m_b = xmax;
        m_err =err;
    }

    virtual double integrale (FunzioneBase &f, unsigned int nstep)=0;
    virtual double integrale(FunzioneBase &p,FunzioneBase &f, unsigned int nstep)=0;
    double GetA (){return m_a;};
    double GetB (){return m_b;};
    void SetA (double a){m_a =a;};
    void SetB (double b){m_b =b;};
    
    double GetErr(){return m_err;};
    void SetErr(double val){m_err = val;};

protected:
    RandomGen * m_gen;
    double m_a, m_b;
    double m_err;
};


class media_MC :public Integral_MC{
public:
    media_MC(unsigned int seed, double xmin, double xmax){
        m_gen = new RandomGen (seed);
        m_a = xmin;
        m_b = xmax;
        m_err =0;
    }

    media_MC(unsigned int seed, double xmin, double xmax, double err){
        m_gen = new RandomGen (seed);
        m_a = xmin;
        m_b = xmax;
        m_err =err;
    }

    double integrale(FunzioneBase &p,FunzioneBase &f, unsigned int nstep)override{;};
    double integrale (FunzioneBase &f, unsigned int nstep) override{
        double somma =0;
        double xi;
        double yi;
        vector <double> v_f;

        for (int i =0; i<nstep; i++){
            xi = m_gen->Unif(GetA(), GetB());
            yi = f.Eval(xi);
            v_f.push_back(yi);
            somma = somma + yi;
        }
  
        double med = double(somma)/(v_f.size()); 
        double sommascarti=0;
    
        for (int i=0; i<v_f.size(); i++){
            sommascarti = sommascarti + pow((v_f[i]-med),2);
        }
        
        SetErr(sqrt(sommascarti/(v_f.size()-1)));

        return (GetB()-GetA())*somma/nstep;
    }

};

/*class ImportanceSampling : public Integral_MC{
public:
      ImportanceSampling (unsigned int seed, double xmin, double xmax){
        m_gen = new RandomGen (seed);
        m_a = xmin;
        m_b = xmax;
        m_err =0;
    }

    double integrale (FunzioneBase &f, unsigned int nstep) override {;};
    double integrale(FunzioneBase &p,FunzioneBase &f, unsigned int nstep) override{
        double somma =0;
        double xi;
        double yi;
        vector <double> v_f;

        for (int i =0; i<nstep; i++){
            xi = m_gen->ExpAR(p, GetA(), GetB());
            yi = f.Eval(xi);
            v_f.push_back(yi);
            somma = somma + yi;
        }
    }
};*/

#endif
