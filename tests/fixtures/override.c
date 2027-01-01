int count;
int touch(void){count++;return 1;}
struct S {int x,y;};
int main(void){
 struct S s={.x=touch(),.y=2,.x=40};
 return count?0:s.x+s.y;
}
