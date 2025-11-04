#ifndef algebra_vettoriale_hpp
#define algebra_vettoriale_hpp

#include <vector>
#include <iostream>
#include <cmath>
using namespace std;

// =========================================================
// somma di due vettori : somma componente per componente
// =========================================================

template<typename T> vector<T> operator+(const vector<T> &a, const vector<T> &b) {
    if(a.size()!=b.size()){
        cout << "i due vettori hanno dimensioni diverse" << endl;
        exit (-11);
    }
    vector <T> c;
    for (int i =0; i<a.size(); i++){
        c.push_back(a[i]+b[i]);
    }
    return c;
}

// =========================================================
// differenza di due vettori componente per componente
// =========================================================
template<typename T> vector<T> operator-(const vector<T> &a, const vector<T> &b) {
    if(a.size()!=b.size()){
        cout << "i due vettori hanno dimensioni diverse" << endl;
        exit (-11);
    }
    vector <T> c;
    for (int i =0; i<a.size(); i++){
        c.push_back(a[i]-b[i]);
    }
    return c;
}

// ========================================================
// prodotto scalare tra due vettori
// ========================================================

template<typename T> T operator*(const vector<T> &a, const vector<T> &b) {
    if(a.size()!=b.size()){
        cout << "i due vettori hanno dimensioni diverse" << endl;
        exit (-11);
    }
    T c =0;
    for (int i =0; i<a.size(); i++){
        c = c+ a[i]*b[i];
    }
    return c;
}
  
// ========================================================
// prodotto tra uno scalare e un vettore
// ========================================================

template<typename T> vector<T> operator*(const T &a, const vector<T> &b) {
    vector<T> c;
    for (int i =0; i<b.size(); i++){
        c.push_back(a*b[i]);
    }
    return c;
}

// ========================================================
// prodotto tra uno vettore e uno scalare
// ========================================================

template<typename T> vector<T> operator*(const vector<T> &b, const T &a) {
    vector<T> c ;
    for (int i =0; i<b.size(); i++){
        c.push_back(a*b[i]);
    }
    return c;
}

// =========================================================
// divisione tra un vettore e uno scalare
// =========================================================

template<typename T> vector<T> operator/(const vector<T> &b, const T &a) {
    vector<T> c;
    for (int i =0; i<b.size(); i++){
        c.push_back(b[i]/a);
    }
    return c;
}


// =========================================================
// somma ad a un vettore b e il risultato viene messo in a
// =========================================================
template<typename T> vector<T>& operator+=(vector<T> &a, const vector<T> &b) {
    if(a.size()!=b.size()){
        cout << "i due vettori hanno dimensioni diverse" << endl;
        exit (-11);
    }
    for (int i =0; i<a.size(); i++){
        a[i]+=b[i];
    }
    return a;
}

// =========================================================
// sottrae ad a un vettore b e il risultato viene messo in a
// =========================================================
template<typename T> vector<T>& operator-=(vector<T> &a, const vector<T> &b) {
    if(a.size()!=b.size()){
        cout << "i due vettori hanno dimensioni diverse" << endl;
        exit (-11);
    }
    for (int i =0; i<a.size(); i++){
        a[i]-=b[i];
    }
    return a;
}



#endif
