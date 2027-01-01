#define CAT_(a,b) a##b
#define CAT(a,b) CAT_(a,b)
#define FLT FLT
#define FLT_VALUE 40
struct A { int a[2]; };
static struct A get(void){ struct A x={{1,2}};return x; }
int item=0;
static int read_item(void){
 static long item;
 item=1;
 {extern int item;return item;}
}
static int safe(int flag){return flag?1/0:flag?(int)1e100:CAT(FLT,_VALUE);}
int main(void){return safe(read_item())+get().a[1];}
