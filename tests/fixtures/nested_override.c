int calls;
int side(int x){calls+=x;return x;}
struct Container{int v[2];int n;};
int main(void){
 struct Container c={.v={side(1),side(2)},.n=5,.v[0]=33};
 return calls+c.v[0]+c.v[1]+c.n;
}
