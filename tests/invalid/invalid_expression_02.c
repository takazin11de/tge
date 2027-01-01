int f(int n){return _Generic(0,int (*)[n]:1,default:0);}
int main(void){return 0;}
