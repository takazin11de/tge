#define 足す(x,y) ((x)+(y))
#define 数値 40
static_assert(sizeof(u8"日本")==7);
static_assert(sizeof("\U0001F600")==5);
static_assert(_Generic(u8'A',unsigned char:1,default:0));
static_assert(_Generic(u8"abc",unsigned char *:1,default:0));
unsigned char 文字列[]=u8"あ" "\u3044";
int main(void){
 int 変数=数値;
 if(sizeof 文字列!=7||文字列[0]!=227||文字列[5]!=132)return 1;
 return 足す(\u5909\u6570,2);
}
