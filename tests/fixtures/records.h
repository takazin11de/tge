#ifndef WCC_RECORDS_H
#define WCC_RECORDS_H
typedef struct { unsigned char x; } One;
typedef struct { short x; } Two;
typedef struct { unsigned char a,b,c; } Three;
typedef struct { float x; } Four;
typedef struct { int x,y; } Pair;
typedef struct { int x,y,z; } Triple;
typedef struct { double x,y; } Vec;
typedef struct { Pair pair; int v[3]; unsigned tag:3; signed delta:5; } Packet;
typedef union { Pair p; unsigned long long bits; } Either;
One inc1(One x);
Two inc2(Two x);
Three rotate(Three x);
Four half4(Four x);
Pair shift(Pair p, int dx);
Triple move3(Triple a, int n, double b, Pair c, int d);
Vec addvec(Vec a, Vec b);
Packet change(Packet p, Packet q);
Either flip(Either u);
Triple recurse(Triple x,int n);
#endif
