#pragma wcc_lib ucrtbase
#pragma once
int*_errno(void);

#define ENOENT 2
#define ENOMEM 12
#define EINVAL 22
#define EILSEQ 42
#define ERANGE 34
#define EDOM 33
#define errno (*_errno())
