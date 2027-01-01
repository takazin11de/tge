// Invalid in combination with records.c. A wrong return convention could
// cause the called function to write through a non-pointer argument.
typedef struct {int x,y;} Pair;
typedef struct {int x,y,z;} Triple;
Triple shift(Pair p,int dx);
int main(void){Pair p={3,4};return shift(p,2).x;}
