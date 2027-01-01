extern int unused;
int main(void){
 int n=3;
 int a[3]={0,0,42};
 typeof(int (*)[n]) p=&a;
 auto q=p;
 static_assert(_Generic(unused,int:1,default:0));
 if(sizeof *q!=12)return 1;
 return (*q)[2];
}
