#include <stdio.h>
int main(void){
 FILE*f=fopen("tests/fixtures/header_coverage.c","rb");
 if(!f){puts("file_io: cannot open tests/fixtures/header_coverage.c");return 1;}
 char buf[8];
 size_t n=fread(buf,1,8,f);
 if(fclose(f)||n!=8||buf[0]!='#'||buf[7]!='e')return 2;
 return 42;
}
