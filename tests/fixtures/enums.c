enum A : unsigned char { One=1 };
enum B : unsigned char { Two=2 };
static_assert(sizeof(enum A)==1);
static_assert(_Generic(One,enum A:1,enum B:0));
static_assert(_Generic(Two,enum A:0,enum B:1));
int main(void){enum A a=One; enum B b=Two;return a+b+39;}
