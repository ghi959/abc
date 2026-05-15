#include <stdio.h>
#include "complex.h"

int main() {
    Complex a, b;

    printf("Enter first complex number (real imaginary): ");
    scanf("%lf %lf", &a.real, &a.imag);

    printf("Enter second complex number (real imaginary): ");
    scanf("%lf %lf", &b.real, &b.imag);

    Complex sum = add_complex(a, b);
    Complex product = mul_complex(a, b);

    printf("\nAddition: %.2f + %.2fi\n", sum.real, sum.imag);
    printf("Multiplication: %.2f + %.2fi\n", product.real, product.imag);

    return 0;
}

/*
Ubuntu Run Commands:
cd Q2_Static_Dynamic_Libraries/Set_A_Static_Complex_Library
gcc -c complex.c -o complex.o
ar rcs libcomplex.a complex.o
gcc test.c -L. -lcomplex -o test
./test
*/
