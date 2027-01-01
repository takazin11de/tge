#define S(x) #x
#define X (sizeof(S(a   b))==4?42:1)
int main(void){return X;}
