typedef struct {int x;} A;
typedef struct {int x;} B;
A f(void){B b={1};return b;}
int main(void){return 0;}
