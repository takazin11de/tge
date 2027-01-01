#define embedded_data wrong
#define LEN 2
#if __has_embed(<embedded_data.dat> limit(LEN)) != __STDC_EMBED_FOUND__
#error missing data
#endif
unsigned char a[]={
#embed <embedded_data.dat> limit(LEN)
};
int main(void){return a[0]+a[1];}
