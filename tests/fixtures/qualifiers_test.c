typedef int Matrix[2][3];
typedef int *IntPtr;
struct S { int a[3]; };
int sum(const int a[const 3]){return a[0]+a[1]+a[2];}
int main(void){
 const Matrix m={{1,2,3},{4,5,6}};
 const struct S s={{10,11,12}};
 volatile int x=0;
 const int *a=m[0];
 volatile int *b=&x;
 static_assert(_Generic(m,const int (*)[3]:1,default:0));
 static_assert(_Generic(m[1],const int *:1,default:0));
 static_assert(_Generic(s.a,const int *:1,default:0));
 static_assert(_Generic(x?a:b,const volatile int *:1,default:0));
 static_assert(_Generic(1,int:1,const int:0));
 const IntPtr v=nullptr;
 static_assert(_Generic(&v,int *const *:1,default:0));
 return sum(m[0])+sum(s.a)+3;
}
