#ifndef COMPLEX_H
#define COMPLEX_H

typedef struct {
    double real;
    double imag;
} Complex;

Complex add_complex(Complex a, Complex b);
Complex mul_complex(Complex a, Complex b);

#endif
