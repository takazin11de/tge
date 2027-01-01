#include <stdatomic.h>
struct Cell {atomic_int value;};
atomic_int array[3];
int main(void){
 struct Cell cell={3};
 atomic_short x=7;
 atomic_uchar c=1;
 atomic_llong big=0x100000000LL;
 _Atomic double d=2.5;
 int a[3];
 _Atomic(int*) p=a;
 p++;
 if(p!=a+1)return 1;
 d+=1.5;
 if(d!=4.0)return 2;
 if(atomic_fetch_xor(&x,3)!=7||x!=4)return 3;
 if(++c!=2)return 4;
 if(++big!=0x100000001LL)return 5;
 array[1]=30;
 cell.value+=3;
 return array[1]+cell.value+c+x;
}
