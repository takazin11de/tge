typedef struct {int x;} A;
typedef struct {int x;} B;
int f(A x){return x.x;}
int main(void){B b={0};return f(b);}
