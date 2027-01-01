#include <uchar.h>
#include <wchar.h>
#include <ctype.h>
#include <stddef.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
char16_t s[]=u"😀";
char32_t t[]=U"日本";
static_assert(sizeof(L"A" "B")==6);
static_assert(sizeof(U"😀")==8);
struct Fixed{int (*row)[3];};
int main(void){
 static_assert(sizeof(struct Fixed)==8);
 wchar_t w[]=L"\u3042";
 if(w[0]!=0x3042||s[0]!=0xd83d||s[1]!=0xde00||t[1]!=0x672c)return 1;
 return 42;
}
