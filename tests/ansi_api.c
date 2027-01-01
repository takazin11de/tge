#undef UNICODE
#undef _UNICODE
#include <windows.h>
static_assert(sizeof(TCHAR)==1 && sizeof(LOGFONT)==60 && sizeof(WIN32_FIND_DATA)==320);
static_assert(sizeof(TEXT("test"))==5);
static_assert(_Generic(&CreateWindowEx,typeof(&CreateWindowExA):1,default:0));
static_assert(_Generic(&GetFileAttributes,typeof(&GetFileAttributesA):1,default:0));
static_assert(_Generic(&MessageBox,typeof(&MessageBoxA):1,default:0));
int main(void){WNDCLASSEX c={0};c.lpszClassName=TEXT("WCC");return c.lpszClassName[0]=='W'?42:1;}
