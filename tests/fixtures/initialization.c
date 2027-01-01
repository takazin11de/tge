#include "linkage.h"
int table[];
int table[3]={11,12,13};
static int arr[]={[3]=1,2};
typedef const int CI;
struct A { union { int x; unsigned bits; }; int y; };
int main(void){
    struct A a={.bits=8,.y=4};
    Node nodes[]={{10,nullptr},{12,nullptr}};
    CI i=3;
    typeof_unqual(i) j=4;
    j++;
    if(sizeof arr!=20 || table[2]!=13)return 1;
    return visit(&nodes[0])+step(nodes[1].x)+a.x+a.y+j+arr[3];
}
