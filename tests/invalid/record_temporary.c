typedef struct {int x;} A;
A f(void){return (A){1};}
int main(void){f().x=3;return 0;}
