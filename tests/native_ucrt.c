// Run on Windows 11 x64 with the installed UCRT.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <wchar.h>
#include <errno.h>
#include <locale.h>
#include <fenv.h>
#include <inttypes.h>
int main(int argc,char**argv){
 if(argc!=2||strcmp(argv[1],"ucrt"))return 1;
 char b[64];int x=0;
 if(sscanf("42","%d",&x)!=1||x!=42)return 2;
 if(snprintf(b,64,"%" PRIdMAX,(intmax_t)x)!=2||strcmp(b,"42"))return 3;
 wchar_t w[10];
 if(swprintf(w,10,L"%d",x)!=2||wcscmp(w,L"42"))return 4;
 struct timespec ts;
 if(timespec_get(&ts,TIME_UTC)!=TIME_UTC||ts.tv_sec<1)return 5;
 if(!setlocale(LC_ALL,"C")||!localeconv())return 6;
 errno=0;if(errno!=0)return 7;
 fenv_t env;if(fegetenv(&env)||fesetenv(&env))return 8;
 FILE*f=tmpfile();if(!f)return 9;
 if(fprintf(f,"%d",x)!=2||fflush(f))return 10;
 rewind(f);x=0;if(fscanf(f,"%d",&x)!=1||x!=42)return 11;
 if(fclose(f))return 12;
 return 42;
}
