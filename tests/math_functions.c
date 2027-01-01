#include <tgmath.h>
#include <errno.h>
#include <limits.h>

static int nearly_equal(double a,double b){return fabs(a-b)<1e-12;}
int main(void){
 if(sinpi(0.5)!=1.0||sinpi(-1.5)!=1.0||cospi(1)!=-1.0||cospi(-0.5)!=0.0)return 1;
 if(!signbit(sinpi(-2.0))||!signbit(tanpi(1.0))||signbit(cospi(1.5)))return 2;
 if(tanpi(0.25)!=1.0||tanpi(-0.75)!=1.0||!isinf(tanpi(-0.5))||!signbit(tanpi(-0.5)))return 3;
 if(sinpi(4503599627370495.5)!=-1.0||cospi(9007199254740992.0)!=1.0)return 4;
 if(!nearly_equal(asinpi(0.5),1.0/6.0)||!nearly_equal(acospi(0.0),0.5))return 5;
 if(!nearly_equal(atanpi(1.0),0.25)||!nearly_equal(atan2pi(1.0,-1.0),0.75))return 6;
 if(pown(-2.0,-3)!=-0.125||pown(-1.0,LLONG_MIN)!=1.0||pown(-1.0,LLONG_MAX)!=-1.0)return 7;
 if(!nearly_equal(rootn(-27.0,3),-3.0)||!nearly_equal(rootn(16,-4),0.5))return 8;
 errno=0;
 if(!isnan(rootn(-4.0,2))||errno!=EDOM||!isnan(rootn(1.0,0)))return 9;
 if(!isnan(powr(0.0,0.0))||!isnan(powr(-2.0,2.0))||powr(4.0,0.5)!=2.0)return 10;
 if(!nearly_equal(compoundn(1e-16,10000000000000000LL),2.718281828459045)||!isnan(compoundn(-2.0,2)))return 11;
 if(llogb(8.0)!=3||llogb(0.0)!=FP_LLOGB0||llogb(NAN)!=FP_LLOGBNAN)return 12;
 if(fromfp(2.5,FP_INT_TONEAREST,8)!=2||fromfp(-3.5,FP_INT_TONEAREST,8)!=-4)return 13;
 if(fromfp(-2.5,FP_INT_TONEARESTFROMZERO,8)!=-3||fromfpx(1.25,FP_INT_UPWARD,8)!=2)return 14;
 if(ufromfp(255.9,FP_INT_DOWNWARD,8)!=255||ufromfpx(7.99,FP_INT_TOWARDZERO,3)!=7)return 15;
 if(!isnan(ufromfp(-1.0,FP_INT_TOWARDZERO,32))||!isnan(fromfp(128.0,FP_INT_UPWARD,8)))return 16;
 if(fromfp(-128.0,FP_INT_TOWARDZERO,8)!=-128||!isnan(fromfp(0.0,FP_INT_UPWARD,0)))return 17;
 double x=-0.0,y=0.0,q=0.0;
 if(!totalorder(&x,&y)||totalorder(&y,&x)||!totalordermag(&y,&x))return 18;
 if(!iscanonical(x)||!iseqsig(x,y)||getpayload(&x)!=-1.0)return 19;
 if(setpayload(&q,123.0)||!isnan(q)||issignaling(q)||getpayload(&q)!=123.0)return 20;
 if(setpayloadsig(&x,17.0)||!issignaling(x)||getpayload(&x)!=17.0)return 21;
 if(canonicalize(&y,&x)||issignaling(y)||getpayload(&y)!=17.0)return 22;
 if(!setpayloadsig(&x,0.0)||x!=0.0||!setpayload(&x,1.5))return 23;
 float f=0.0f;
 if(setpayloadf(&f,4194303.0f)||getpayloadf(&f)!=4194303.0f||!setpayloadf(&f,4194304.0f))return 24;
 if(nexttowardf(1.0f,1.0000000001L)<=1.0f)return 25;
 if(fadd(2.0,3.0)!=5.0f||ffma(2.0,3.0,1.0)!=7.0f||dsqrt(4.0L)!=2.0)return 26;
 if(!_Generic(sinpi(0.5f),float:1,default:0)||!_Generic(rootn(9.0L,2),long double:1,default:0))return 27;
 if(!_Generic(pow(2.0f,3),double:1,default:0)||!_Generic(hypot(3.0f,4.0f),float:1,default:0))return 28;
 int i=0;
 if(sinpi((++i)*0.5)!=1.0||i!=1)return 29;
 if(ufromfp(9007199254740991.0,FP_INT_TONEARESTFROMZERO,53)!=9007199254740991.0)return 30;
 long double ld=0.0L;
 if(setpayloadl(&ld,255.0L)||getpayloadl(&ld)!=255.0L)return 31;
 if(!signbit(pown(-0.0,3))||signbit(pown(-0.0,4)))return 32;
 return 42;
}
