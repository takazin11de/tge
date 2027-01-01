struct Node{int n;struct Node *next;};
int main(void){struct Node x={42,nullptr};return (x.n==42&&!x.next)?42:1;}
