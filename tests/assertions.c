#include <assert.h>
#include <signal.h>
#include <stdlib.h>
static void caught(int sig){_Exit(sig==SIGABRT?42:1);}
#define NDEBUG
#include <assert.h>
static int disabled(void){int i=0;assert(++i);return i;}
#undef NDEBUG
#include <assert.h>
static void check_value(int x){
 assert(x == 42);
}
int main(void){
 if(disabled())return 2;
 if(signal(SIGABRT,caught)==SIG_ERR)return 3;
 check_value(1);
 return 4;
}
