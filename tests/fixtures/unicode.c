#include <uchar.h>
#include <wchar.h>
static_assert(u'あ'==0x3042);
static_assert(L'漢'==0x6f22);
static_assert(U'😀'==0x1f600);
static_assert(U'\U0001F600'==U'😀');
static_assert(u'\x3042'==u'あ');
static_assert(_Generic(u'あ',char16_t:1,default:0));
static_assert(_Generic(U'😀',char32_t:1,default:0));
int main(void){return U'\u002A';}
