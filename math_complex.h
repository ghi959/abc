#ifndef MATH_COMPLEX_H
#define MATH_COMPLEX_H

typedef struct {
    double real;
    double imag;
} Complex;

double complex_abs_value(Complex z);
Complex complex_power(Complex z, int power);

#endif
