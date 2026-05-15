#include <math.h>
#include "geometry.h"

double magnitude(double real, double imag) {
    return sqrt((real * real) + (imag * imag));
}

double phase(double real, double imag) {
    return atan2(imag, real);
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
