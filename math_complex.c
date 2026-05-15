#include <math.h>
#include "math_complex.h"

double complex_abs_value(Complex z) {
    return sqrt((z.real * z.real) + (z.imag * z.imag));
}

Complex complex_power(Complex z, int power) {
    Complex result = {1, 0};

    for (int i = 0; i < power; i++) {
        Complex temp;
        temp.real = (result.real * z.real) - (result.imag * z.imag);
        temp.imag = (result.real * z.imag) + (result.imag * z.real);
        result = temp;
    }

    return result;
}

/*
Ubuntu Run Commands:
cd Q2_Static_Dynamic_Libraries/Set_B_Dynamic_Math_Library
gcc -fPIC -shared -o libmathcomplex.so math_complex.c -lm
gcc test.c -L. -lmathcomplex -Wl,-rpath,. -o test -lm
./test
*/
