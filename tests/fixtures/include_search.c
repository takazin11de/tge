#define project wrong
#if !__has_include(<project.h>) || __has_include(<missing_header.h>)
#error bad include search
#endif
#include <project.h>
#define HDR "project.h"
#include HDR
#include "stdint.h"
int main(void){uint32_t x=project_answer;return x;}
