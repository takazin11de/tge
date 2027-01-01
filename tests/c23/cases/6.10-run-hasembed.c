#if __has_embed("data.bin") == __STDC_EMBED_FOUND__
#define X 42
#endif
int main(void){return X;}
