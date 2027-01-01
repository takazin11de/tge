thread_local int current=38;
static _Thread_local int unit=1;
extern thread_local int extra;
int step(void){static thread_local int k=1;return current++ + unit + extra + k++;}
int main(void){int x=step();if(step()!=44)return 1;return x;}
