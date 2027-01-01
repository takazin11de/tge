typedef struct {int x;} A;
A f(void){return (A){1};}
int main(void){A *p=&f();return p->x;}
