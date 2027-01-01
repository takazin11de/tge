static int variadic,namedArgs;
// The IR arena belongs to the current function. Consume it synchronously
// before the parser reuses the arena. No code offsets are assigned by the parser.
#include "verify_ir.h"
#include "dominance.h"
#include "optimize.h"
typedef struct {
 void (*function)(Symbol*);
 void (*reserveTLS)(void);
 void (*registerTLS)(int,int);
 void (*library)(char*);
 void (*finish)(char*,char*,int);
} Backend;
static const Backend *target;
static int hosted;
#include "../link/shared.h"
static void submitFunction(Symbol*symbol){
 verifyIR();verifyFlow();optimizeIR();
 if(target)target->function(symbol);
}
