#include <tgmath.h>
#include <threads.h>
#ifdef __STDC_NO_COMPLEX__
#error complex support disabled
#endif
static_assert(sizeof(float _Complex)==8);
static_assert(sizeof(_Complex double)==16);
static_assert(alignof(long double complex)==alignof(long double));
static_assert(_Generic(_Complex_I,float complex:1,default:0));
static_assert(_Generic(I+1.0,double complex:1,default:0));
extern thread_local int shared;
extern thread_local int array[];
static thread_local int local=13;
static double complex start=3.0+4.0*I;
double complex transform(double complex);
float complex flip(float complex);
long double complex widen(long double complex);
int touch(void);
static int child(void *unused){
 if(shared!=7||local!=13||array[1]!=9)return 10;
 local=20;array[1]=11;
 if(touch()!=14||shared!=8)return 11;
 return 42;
}
int main(void){
 double complex z=start;
 if(creal(z)!=3||cimag(z)!=4||fabs(z)!=5)return 1;
 if(z*conj(z)!=25||sqrt(z)!=CMPLX(2,1))return 2;
 if(transform(z)!=CMPLX(-4,3)||flip(z)!=CMPLXF(4,3))return 3;
 if(widen(z)!=CMPLXL(4,4))return 4;
 if(cabs(exp(log(z))-z)>1e-12||cabs(pow(z,2)-z*z)>1e-12)return 5;
 z*=I;z/=CMPLX(0,1);
 if(z!=start||!I||(double)z!=3||(shared?z:0)!=z)return 6;
 if(cimag(csqrt(CMPLX(-4,-0.0)))!=-2)return 7;
 if(touch()!=14||shared!=8||local!=13||array[1]!=9)return 8;
 shared=99;array[1]=33;local=17;
 thrd_t t;int r=0;
 if(thrd_create(&t,child,0)||thrd_join(t,&r))return 9;
 if(shared!=99||array[1]!=33||local!=17||touch()!=107)return 12;
 return r;
}
