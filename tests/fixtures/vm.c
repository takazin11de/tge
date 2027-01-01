int rows(int n, int (*p)[n]){
    return p[1][2]+sizeof *p;
}
int second(int n,int a[][n]){return a[1][1];}
int main(void){
    int a[2][3]={{1,2,3},{4,5,6}};
    int (*p)[3]=a;
    int n=3;
    typedef int Row[n];
    Row *q=p;
    static_assert(sizeof(int (*)[3])==8);
    return rows(n,q)+second(n,a)+q[1][0]+sizeof(Row)+p[0][2];
}
