#include <stdio.h>
#include "geometry.h"

int main() {
    double real, imag;

    printf("Enter complex number (real imaginary): ");
    scanf("%lf %lf", &real, &imag);

    printf("Magnitude = %.2f\n", magnitude(real, imag));
    printf("Phase angle in radians = %.2f\n", phase(real, imag));

    return 0;
}

/*
Ubuntu Run Commands:
cd Q2_Static_Dynamic_Libraries/Set_C_Static_Dynamic_Geometry_Library
# Static library run
gcc -c geometry.c -o geometry.o
ar rcs libgeometry.a geometry.o
gcc main.c -L. -lgeometry -o static_test -lm
./static_test

# Dynamic library run
gcc -fPIC -shared -o libgeometry.so geometry.c -lm
gcc main.c -L. -lgeometry -Wl,-rpath,. -o dynamic_test -lm
./dynamic_test
*/
