#define ADD(a,b) ((a)+(b))
#define NEXT() ADD
#define START NEXT
#define ALIAS ADD
#if ALIAS(20,22)!=42
#error alias in conditional
#endif
int main(void){
 int n=START()(10,11);
 return n+ALIAS
 (10,11);
}
