extern int a[];int a[4];
int main(void){return (sizeof a==4*sizeof(int))?42:1;}
