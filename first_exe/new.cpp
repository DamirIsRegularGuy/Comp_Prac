#include <iostream>  

class Complex{
private:
    double re;
    double im;

public:
    Complex(double r=0, double i=0):re(r),im(i){};
    //Complex(const Complex& z):re(z.re),im(z.im){};
    double real() const{return re;}
    void real(double r){re=r;}
    
    double imag() const{return im;}
    void imag(double i){im=i;}
    
    Complex& operator+=(const Complex& z){
        re += z.re;
        im += z.im;
        return *this;
    }
    
    Complex& operator *=(const Complex& z){
        double r = re*z.re - im*z.im;
        double i = im*z.re + re*z.im;
        re=r;
        im=i;
        return *this;
    }
    
    Complex conj() const{return Complex(re,-im);}
    double abs2() const{return re*re + im*im;}
    Complex inverse() const {
        Complex res = conj();
        res *=(1./abs2());
        return res;
    }
    Complex& operator/(const Complex& z){*this *= inverse(); return *this;}
};

inline Complex operator+(const Complex& x, const Complex* y){
    Complex res = x;
    res += y;
    return res;
}

inline std::ostream& operator<<(std::ostream& s, const Complex& z){
    s << z.real() << '+' << z.imag() << "*i";
    return s;
}

inline std::istream operator>>(std::istream s, Complex& z){
    double r, i;
    s >> r >> i;
    if(s) z = Complex(r, i);
    return s;
    
}

int main(){
    
    return 0;
}
