int big(int i){char buf[540000];buf[i]=42;return buf[i];}
int medium(int i){char buf[8192];buf[i]=1;return buf[i];}
int main(void){return big(medium(0));}
