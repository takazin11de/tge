#include "linkage.h"
extern int step(int);
int visit(Node*p){return step(p->x);}
