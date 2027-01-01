[[deprecated("compatibility")]] int legacy(int x){return x;}
[[nodiscard("check result")]] int test(int x){return x;}
[[maybe_unused]] static int spare;
int main(void){
 int x=0;
 test(1);
 switch(1){
  case 1:x=legacy(41);[[fallthrough]];
  default:x++;
 }
 return x;
}
