#include <ctype.h>
#include <wchar.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
int main(void){
 if(toupper('a')!='A'||!isdigit('9'))return 1;
 if(wcslen(L"日本😀")!=4)return 2;
 if(strspn("123xyz","123")!=3)return 3;
 if(fmod(8.5,3.0)!=2.5)return 4;
 return atol("42");
}
