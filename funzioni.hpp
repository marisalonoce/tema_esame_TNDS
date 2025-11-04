#ifndef _funzioni_hpp
#define _funzioni_hpp
#include <iostream>
#include <cmath>
using namespace std;

//class astratta -> metodi virtuali puri: dichiarati ma non implementati
class FunzioneBase {
public:
    virtual double Eval (double x) const =0;
    virtual ~FunzioneBase() {;}; //ditsrutture della classe madre astratta in modo che il distruttore della classe figlia venga invocato correttamenet quando un oggetto di tipo classe figlia viene distrutto
    int segno(double x);
};

int FunzioneBase::segno(double x){
    if(x>0) return 1;
    if (x==0) return 0;
    if (x<0) return -1;
}

class XSin : public FunzioneBase {
public:
    XSin(){;};
    ~XSin(){;};
    double Eval (double x) const override {return x*sin(x);};
};

class integranda : public FunzioneBase {
public:
    integranda(){;};
    ~integranda(){;};
    double Eval (double x) const override {return (12*exp(-2*x))/(pow(x,3)+1);};
};

/*class esponenziale : public FunzioneBase {
public:
    esponenziale(){;};
    ~esponenziale(){;};
    double Eval (double x) const override {return (exp(2)*exp(-x))/(exp(1)-1);};
};

class vero_esponenziale_int : public FunzioneBase {
public:
    vero_esponenziale_int(){;};
    ~vero_esponenziale_int(){;};
    double Eval (double x) const override {return (12*exp(-2*x))/(pow(x,3)+1)/(exp(2)*exp(-x))/(exp(1)-1);};
};*/

#endif