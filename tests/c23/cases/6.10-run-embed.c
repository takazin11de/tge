unsigned char a[]={
#embed "data.bin" limit(1) prefix(1,) suffix(,1)
};
#define X (a[0]+a[1]+a[2])
int main(void){return X;}
