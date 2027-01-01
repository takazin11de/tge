struct S{int a;};
int main(void){
 static_assert(sizeof(struct S)==4);
 {struct S{double d;};static_assert(sizeof(struct S)==8);}
 constexpr unsigned char x=(unsigned char)298;
 return x;
}
