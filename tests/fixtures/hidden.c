int A=20; int X=20;
#define A A+1
#define WRAP(x) (x)
#define X Y
#define Y X+1
int main(void){
 return WRAP(A)+WRAP(X);
}
