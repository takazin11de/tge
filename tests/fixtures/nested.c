typedef int Fn(int);
int inc(int x){return x+1;}
int dec(int x){return x-1;}
int (*choose(int n))(int){return n?inc:dec;}
int (*row(int (*a)[3]))[3]{return a+1;}
int apply(int f(int),int n){return f(n);}
int main(void){
 int a[2][3]={1,2,3,4,5,6};
 int (*p[2])[3]={a,a+1};
 Fn *f=inc;
 int (*funcs[2])(int)={inc,dec};
 int (*(*table)[2])(int)=&funcs;
 if((*row(a))[2]!=6||p[1][0][1]!=5)return 1;
 if(choose(0)(3)!=2||apply(f,6)!=7)return 2;
 return (*table)[0](41);
}
