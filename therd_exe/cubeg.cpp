#include <iostream>
#include <complex>
#include <cmath>

#define _USE_MATH_DEFINES

using namespace std;

void solveCubicEquation(
    const complex<double>& a, 
    const complex<double>& b,
    complex<double> roots[3]
);

int main(){
    cout<<"Solve cubic equation x^3 + a*x + b = 0"<<endl;
    while(true){
        double ar, ai, br, bi;
        cout << "Enter a, b: " << endl;
        cin >> ar >> ai >> br >> bi;
        if(!cin) break;
        complex<double> a(ar, ai);
        complex<double> b(br, bi);
        complex<double> roots[3];
        
        solveCubicEquation(a,b,roots);
        for(int i=0; i<3; ++i){
            cout << "x" << i << " = " << roots[i] << endl;
        }
    }
    return 0;
}

void solveCubicEquation(
    const complex<double>& a, 
    const complex<double>& b,
    complex<double> roots[3]
){
    complex<double> d = 27.*b*27.*b + 4.*27.*a*a*a;
    d = sqrt(d);
    complex<double> y = (-27.*b + d)/54.;
    complex<double> r = complex<double>(cos(2.*3/3.), sin(2.*3/3.));
    complex<double> u[3];
    u[0] = pow(y, 1./3.);
    u[1] = u[0]*r;
    u[2] = u[1]*r;
    complex<double> v[3];
    for(int i=0; i<3; ++i){
        v[i]=(-a)/(3.*u[i]);
        roots[i] = u[i] + v[i];
    }
}
