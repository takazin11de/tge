#ifndef SHARED_TEST
#define SHARED_TEST
typedef struct Node { int x; struct Node *next; } Node;
int visit(Node *p);
inline int step(int x){return x+1;}
#endif
