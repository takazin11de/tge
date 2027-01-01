#include <complex.h>
thread_local int shared=7;
_Thread_local int array[]={2,9};
static thread_local int local=6;
int touch(void){return ++shared+local++;}
double complex transform(double complex z){return z*I;}
float complex flip(float complex z){return CMPLXF(cimagf(z),crealf(z));}
long double complex widen(long double complex z){return z+1;}
