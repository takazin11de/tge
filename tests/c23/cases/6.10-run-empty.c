int a[]={
#embed "data.bin" limit(0) if_empty(42)
};
#define X a[0]
int main(void){return X;}
