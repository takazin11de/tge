typedef unsigned __int128 U;
typedef __int128 I;
U wideMix(U x,int b,U y,unsigned d,U z){return (x+y*b)^(z<<d);}
I wideNeg(I x){return -x;}
