typedef _Atomic(int) AI;
typedef int _Atomic BI;
typedef int * _Atomic AP;
typedef _Atomic(int *) BP;
extern thread_local int counter;
_Thread_local extern int counter;
extern AI flag;
extern _Atomic int flag;
extern thread_local _Atomic(int) ready;
static_assert(sizeof(flag)==sizeof(int));
static_assert(sizeof(counter)==sizeof(int));
static_assert(sizeof(AP)==sizeof(BP));
static_assert(sizeof(_Atomic int)==sizeof(int));
typedef typeof(flag) Copy;
typedef typeof_unqual(flag) Plain;
int main(void){
 _Atomic int *local_ptr=nullptr;
 extern thread_local int counter;
 static_assert(sizeof(counter)==4);
 AI *a=nullptr;
 BI *b=a;
 Copy *c=b;
 AP *d=nullptr;
 BP *e=d;
 Plain i=42;
 return local_ptr==nullptr && c==nullptr && e==nullptr ? i : 0;
}
