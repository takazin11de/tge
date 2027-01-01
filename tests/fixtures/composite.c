extern int (*p)[];
extern int (*p)[3];
extern int (*q)[3];
extern int (*q)[];
static_assert(sizeof(*p)==12);
static_assert(sizeof(*q)==12);
int both(int (*)[],int (*)[4]);
int both(int (*x)[3],int (*y)[]){return sizeof *x+sizeof *y;}
extern int (*cb)(int (*)[],int (*)[4]);
extern int (*cb)(int (*)[3],int (*)[]);
int main(void){
 int a[3]={},b[4]={};
 int (*fn)(int (*)[],int (*)[4])=both;
 if(fn(&a,&b)!=28)return 1;
 int (*u)[]=&a;
 int (*v)[3]=&a;
 static_assert(sizeof *(true?u:v)==12);
 return both(&a,&b)+sizeof *(false?u:v)+2;
}
