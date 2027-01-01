typedef struct Pair {int x; int y;} Pair;
int total = 1;
int sum(int a,int b,int c,int d,int e,int f){return a+b+c+d+e+f;}
double twice(double a){return a*2.0;}
void inc(int *p){(*p)++;}
int main(void){
 Pair pt={3,4}; Pair *q=&pt;
 int a[]={1,2,3,4,5};
 for(int i=0;i<5;i++){if(i==3)continue; total+=a[i];}
 if(total!=12)return 1;
 inc(&total);
 if(q->x+pt.y!=7||total!=13)return 2;
 if(sum(1,2,3,4,5,6)!=21)return 3;
 if(twice(1.75)!=3.5)return 4;
 long long x=1LL<<40;
 if((x>>38)!=4)return 5;
 int j=0;
 do{j++;}while(j<5);
 switch(j){case 5: break; default:return 6;}
 return total==13?42:7;
}
