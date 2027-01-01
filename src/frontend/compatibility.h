typedef struct Enumerator {char*name;W value;struct Enumerator*next;} Enumerator;
static Enumerator*enumItems[32000];
static int enumMatch(int a,int b){
 if(enumBase[a]!=enumBase[b]||!!tags[a]!=!!tags[b]||(tags[a]&&!EQ(tags[a],tags[b])))return 0;
 if(!enumDefined[a]||!enumDefined[b])return 1;
 int count=0;
 for(Enumerator*x=enumItems[a];x;x=x->next){
  Enumerator*y=enumItems[b];while(y&&!EQ(x->name,y->name))y=y->next;
  if(!y||x->value!=y->value)return 0;
  count++;
 }
 for(Enumerator*y=enumItems[b];y;y=y->next)count--;
 return count==0;
}
// Cross-unit comparison. Cycle pairs terminate recursive record graphs.
typedef struct PairSeen {int a,b;struct PairSeen*prev;} PairSeen;
static int matchingTypes(int a,int b,PairSeen*stack){
 if(a==b)return 1;
 if(wideType(a)||wideType(b)||cxBase[a]||cxBase[b])return 0;
 if(enumBase[a]||enumBase[b]){
  if(!enumBase[a]||!enumBase[b])return underlying(a)==underlying(b);
  return enumMatch(a,b);
 }
 if(ty[a].k!=ty[b].k)return 0;
 for(PairSeen*s=stack;s;s=s->prev)if(s->a==a&&s->b==b)return 1;
 PairSeen here={a,b,stack};
 if(pointer(a)){
  Fn*x=signatures[a],*y=signatures[b];
  if(x||y){
   if(!x||!y||x->n!=y->n||x->varargs!=y->varargs||!matchingTypes(x->t,y->t,&here))return 0;
   for(int i=0;i<x->n;i++)if(!matchingTypes(x->params[i],y->params[i],&here))return 0;
   return 1;
  }
  return pointeeQual[a]==pointeeQual[b]&&matchingTypes(ty[a].base,ty[b].base,&here);
 }
 if(ty[a].k==ARR)
  return (!ty[a].size||!ty[b].size||ty[a].size==ty[b].size)&&matchingTypes(ty[a].base,ty[b].base,&here);
 if(ty[a].k!=REC||unions[a]!=unions[b])return 0;
 if(!!tags[a]!=!!tags[b]||(tags[a]&&!EQ(tags[a],tags[b])))return 0;
 if(!ty[a].size||!ty[b].size)return 1;
 if(ty[a].size!=ty[b].size||ty[a].al!=ty[b].al)return 0;
 Field*x=ty[a].fields,*y=ty[b].fields;
 if(unions[a]){
  int n=0;
  for(Field*m=y;m;m=m->next)n++;
  for(;x;x=x->next){
   Field*m=y;while(m&&!EQ(m->s,x->s))m=m->next;
   if(!m||m->atomic!=x->atomic||m->width!=x->width||m->ro!=x->ro||m->vol!=x->vol||
      !matchingTypes(x->t,m->t,&here))return 0;
   n--;
  }
  return !n;
 }
 while(x&&y){
  if(!EQ(x->s,y->s)||x->off!=y->off||x->atomic!=y->atomic||x->width!=y->width||x->shift!=y->shift||
     x->ro!=y->ro||x->vol!=y->vol||!matchingTypes(x->t,y->t,&here))return 0;
  x=x->next;y=y->next;
 }
 return !x&&!y;
}
