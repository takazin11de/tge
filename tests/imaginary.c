#include <tgmath.h>
#pragma STDC FENV_ACCESS ON
static_assert(sizeof(float imaginary)==sizeof(float));
static_assert(sizeof(_Imaginary double)==8);
static_assert(_Generic(I,float imaginary:1,default:0));
static_assert(_Generic(_Complex_I,float complex:1,default:0));
static_assert(_Generic(I*I,float:1,default:0));
static_assert(_Generic(2.0*I,double imaginary:1,default:0));
static_assert(_Generic(2.0+I,double complex:1,default:0));
static_assert(_Generic(sin(I),float imaginary:1,default:0));
static_assert(_Generic(cos(I),float:1,default:0));
static_assert(_Generic(sqrt(I),float complex:1,default:0));
static_assert(_Generic(conj(I),float complex:1,default:0));
static_assert(_Generic(I+I,float imaginary:1,default:0));
static double imaginary start=3.0*I;
long double imaginary twice(long double imaginary);
int main(void){
 double imaginary x=start,y=2.0*I;
 if(x*y!=-6||x/y!=1.5||cimag(x+y)!=5)return 1;
 if((double)x!=0||!x||(_Imaginary double)3.0!=0)return 2;
 if(twice(x)!=6*I||cimag(6/x)!=-2)return 3;
 if(CMPLX(2,3)/I!=CMPLX(3,-2)||I*CMPLX(1,2)!=CMPLX(-2,1))return 4;
 x+=I;x*=2;
 if(x!=8*I||creal(x)!=0||cimag(x)!=8)return 5;
 if(fabs(y)!=2||fabs(cimag(sin(y))-sinh(2.0))>1e-12)return 6;
 double complex z=2.0+INFINITY*I;
 if(creal(z)!=2||!isinf(cimag(z)))return 7;
 return 42;
}
