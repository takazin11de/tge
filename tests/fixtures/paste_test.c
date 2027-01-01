#define CAT(a,b) a ## b
#define THREE(a,b,c) a ## b ## c
#define ANSWER 4 ## 2
#define XY 42
int main(void){
 int v=CAT(4,2);
 if(THREE(X,,Y)!=42||CAT(,XY)!=42||CAT(XY,)!=42)return 1;
 if(!(v CAT(>,=) ANSWER))return 2;
 return ANSWER;
}
