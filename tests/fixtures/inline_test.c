int f(int);
inline int f(int x){return x+1;}
static inline int g(int x){return f(x);}
int main(void){return g(41);}
