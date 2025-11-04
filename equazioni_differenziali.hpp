#ifndef equazioni_vettoriali_hpp
#define equazioni_vettoriali_hpp

#include "algebra_vettoriale.hpp"
#include <iostream>
#include <cmath>
using namespace std;

class FunzioneVettorialeBase {
public:
    virtual ~FunzioneVettorialeBase(){;};
    virtual vector<double> Eval(double t, const vector<double> & c0) const = 0;
};

class FUNC : public FunzioneVettorialeBase {
public:
    FUNC (){;};
    ~FUNC(){;};

    vector<double> Eval(double t, const vector<double> & c0) const override {
            if (c0.size()>1){
                cout << "non stai cercando di risolvere un equazione di primo grado" << endl;
                exit (-1);
            }
            vector <double> c;
            c.push_back((12*exp(-2*t))/(pow(t,3)+1));
        return c;
    }
    
};


class EquazioneDifferenzialeBase {
public:
    virtual ~EquazioneDifferenzialeBase() {;};
    virtual vector<double> passo (double t, const vector<double>& c0, const FunzioneVettorialeBase &f, double h) const =0;
    
};

class Eulero : public EquazioneDifferenzialeBase {
public:
    ~Eulero(){;};
    vector<double> passo (double t, const vector<double>& c0, const FunzioneVettorialeBase &f, double h) const override;
};

vector<double> Eulero::passo (double t, const vector<double>& c0, const FunzioneVettorialeBase &f, double h) const {
    
    return c0 + (f.Eval(t,c0))*h;
}

class RK4 : public EquazioneDifferenzialeBase {
public:
    ~RK4(){;};
    vector<double> passo (double t, const vector<double>& c0, const FunzioneVettorialeBase &f, double h) const override;
};

vector<double> RK4::passo (double t, const vector<double>& c0, const FunzioneVettorialeBase &f, double h) const {
    vector<double> K1 = f.Eval(t,c0);
    vector<double> K2 = f.Eval(t+h/2,c0+(h*K1)/2.);
    vector<double> K3 = f.Eval(t+h/2,c0+(h*K2)/2.);
    vector<double> K4 = f.Eval(t+h,c0+h*K3);
    
    return c0 + h*(K1+ 2.*K2 + 2.*K3 + K4)/6.;
}

#endif
