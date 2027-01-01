/* The comma operator yields a value, without promoting narrow integers. */
struct Pair { int x, y; };
static int answer(void){ return 42; }
int main(void){
 int a[3]={10,20,30}, i=0;
 char c=1;
 struct Pair p={5,6}, q;
 _Static_assert(sizeof((0,a))==sizeof(int*),"comma array decay");
 _Static_assert(sizeof((0,c))==sizeof(char),"no integer promotion");
 if(sizeof((i++,a))!=sizeof(int*) || i!=0)return 1;
 if((i++,i++,i)!=2)return 2;
 (0,a)[1]=40;
 if(*(i=1,a+i)!=40)return 3;
 q=(i++,p);
 if(q.x!=5 || (0,p).y!=6 || i!=2)return 4;
 (i++, (void)0);
 if(i!=3 || (0,answer)()!=42)return 5;
 return a[1]+2;
}
