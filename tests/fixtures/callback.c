typedef int (*Op)(int,int);
int sum(int x,int y){return x+y;}
int apply(int (*fn)(int,int), int x, int y){return (*fn)(x,y);}
int main(void){
    Op f=&sum;
    struct Test { int a; int b; } v={.b=3,.a=7};
    int a[5]={[3]=22};
    union Number {int x; unsigned y;} n={.x=10};
    return f(n.x,a[3])+apply(sum,v.a,v.b);
}
