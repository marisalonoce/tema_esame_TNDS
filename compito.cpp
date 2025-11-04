#include "integrale.hpp"
#include "equazioni_differenziali.hpp"
#include "integrale_MC.hpp"
#include <iostream>
#include <cstdlib>
#include <iomanip>
#include <vector>
using namespace std;

int main (){
    //=======================
    //      punto 1,2
    //=======================

    int N = 10;
    double h = (2-1)/double(N);
    cout << "Metodo di Simpson" << endl;
    cout << "punto 1 : "<< endl;
    integranda f;
    Simpson I(1,2);
    double A = I.integrale(f, N);
    cout <<  "I_simp = " << A<< endl;

    //stima errore
    cout << endl << "punto 2:" << endl;
    double B = I.integrale(f,2*N);
    //cout << "A-B = " << A-B << endl;
    double err = 16*fabs(A-B)/15;

    cout << "errore commesso con N=10: err_simp =" << err << endl;

    double err_bar = 1.e-10; //precisione desiderata 
    double k; //passo necessario per ottenerla 
    int N2;
    k = pow((err_bar*15.*pow(h,4))/(16.*fabs(A-B)),1./4.);
    N2 = 1./k;
    cout << "numero di passi necessario per ottenere una precisione di 10^-10: N2 =" << N2 << endl;
    //====================
    //      punto 3,4
    //====================
    cout << endl << "Equazione differenziale"<< endl;
    cout << "punto 3 :" << endl;
    double t = 1.;
    RK4 r;
    FUNC F;
    vector<double> c0;
    c0.push_back(0);

    for (int i =0; i<N; i++){
        c0 = r.passo(t,c0,F, h);
        t+=h;
    }
   
    cout << "I_eq = " << c0[0] << endl;

    //stima errore 
    cout << endl << "punto 4: " << endl;
    vector<double> c1;
    c1.push_back(0.);
    t=1.;
    for (int i =0; i<2*N; i++){
        c1 = r.passo(t,c1,F, h/2);
        t+=h/2;
    }
    
    err = 16*fabs(c1[0]-c0[0])/15;
    cout << "errore commesso con N=10: err_eq =" << err << endl;

    //calcolo N passi 
    k = pow((err_bar*15.*pow(h,4))/(16.*fabs(c0[0]-c1[0])),1./4.);
    N2 = 1./k;
    cout << "numero di passi necessario per ottenere una precisione di 10^-10: N2 =" << N2 << endl;

    //====================
    //      punto 5,6
    //====================
    cout << endl<< "Media MonteCarlo " << endl;
    cout << "punto 5:" << endl;

    media_MC m(1,1.,2.);
    double int_media = m.integrale(f, N);
    cout << "I_MC = " << int_media<< endl;
    
    //stima N passi 
    cout << endl << "punto 6 : "<< endl;
    double N_media = pow(m.GetErr(),2)*double(N)/pow(err_bar,2);

    cout << "numero di passi necessario per ottenere una precisione di 10^-10: N_media = " << N_media << endl;

    //===================
    //      punto 7
    //===================
    /*cout << "punto 7: (Importance Sampling)" << endl;
    ImportanceSampling IS (1,1.,2.);
    esponenziale esp;
    vero_esponenziale_int v_esp;

    double Int_IS = IS.integrale(esp,v_esp,N);
    cout << "I_IS = " << Int_IS<< endl;*/



   return 0;
}
