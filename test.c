#include <stdio.h>
#include "math_complex.h"

int main() {
    Complex z;
    int power;

    printf("Enter complex number (real imaginary): ");
    scanf("%lf %lf", &z.real, &z.imag);

    printf("Enter power: ");
    scanf("%d", &power);

    double magnitude = complex_abs_value(z);
    Complex powered = complex_power(z, power);

    printf("\nMagnitude = %.2f\n", magnitude);
    printf("Power result = %.2f + %.2fi\n", powered.real, powered.imag);

    return 0;
}

/*
Ubuntu Run Commands:
cd Q2_Static_Dynamic_Libraries/Set_B_Dynamic_Math_Library
gcc -fPIC -shared -o libmathcomplex.so math_complex.c -lm
gcc test.c -L. -lmathcomplex -Wl,-rpath,. -o test -lm
./test
*/
