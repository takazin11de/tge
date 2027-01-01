#pragma wcc_lib ucrtbase
#pragma once
typedef int sig_atomic_t;typedef void(*__handler_t)(int);
int raise(int);
__handler_t signal(int,__handler_t);

#define SIG_ERR ((__handler_t)-1)
#define SIG_IGN ((__handler_t)1)
#define SIG_DFL ((__handler_t)0)
#define SIGABRT 22
#define SIGTERM 15
#define SIGSEGV 11
#define SIGFPE 8
#define SIGILL 4
#define SIGINT 2
