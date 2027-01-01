
int main(void){int a[2];return (_Generic(a,int*:1,default:0))?42:1;}
