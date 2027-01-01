int a[]={10,20,30};
int *p = &a[1];
char *msg = "abc";
int twice(int x){return x*2;}
int (*op)(int)=twice;
int main(void){
    return op(*p)+msg[2]-msg[0];
}
