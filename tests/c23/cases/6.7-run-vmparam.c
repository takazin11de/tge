int f(int n,int a[][n]){return a[1][1];}
int main(void){int a[2][2]={{0},{0,42}};return (f(2,a)==42)?42:1;}
