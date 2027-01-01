#define F(x) G
#define G(x) F
#define SELF() SELF
#define CAT(x,y) x##y
#define A CAT
int F=42;
int main(void){return F(1)(2);}
