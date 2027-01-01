#define literal(L) (L'A'+(L))
typedef struct {int n;} Item;
struct Box {Item item;};
int main(void){
 struct Box x={.item=(Item){40}};
 int i=0;
 do label: ++i; while(i<1);
 switch(i) case 1: if(i) case 2: ++i;
 if(sizeof (Item){1}!=sizeof(Item)||literal(1)!=66)return 1;
 return x.item.n+i;
}
