#include <stddef.h>
struct Point{int x;alignas(16) int y;};
constexpr struct Point point={.x=8,.y=10};
constexpr int table[]={10,20,30};
union Data{int n;unsigned u;};
constexpr union Data d={.n=4};
static_assert(point.y==10);
static_assert(offsetof(struct Point,y)==16);
static_assert(alignof(struct Point)==16);
static_assert(sizeof(struct Point)==32);
static_assert(d.n==4);
static_assert(sizeof table==12);
int *get(void){return &(static int){2};}
int main(void){
 constexpr struct Point local={5,6};
 static_assert(local.y==6);
 int *v=(int[]){2,4,8};
 int n=1;
 (*get())++;
 return table[n]+local.y+v[2]+*get()+5;
}
