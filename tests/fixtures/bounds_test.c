int advance(int n,int a[n++]){return n+a[0];}
int matrix(int n,int (*p)[2][n]){return sizeof *p;}
int readrow(int *n,int (*p)[*n]){return sizeof *p;}
int main(void){
 int n=3;
 int a[2][3]={{2,1,1},{1,1,1}};
 return advance(n,a[0])+matrix(n,&a)+readrow(&n,a);
}
