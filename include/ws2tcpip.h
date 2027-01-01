#pragma wcc_lib ws2_32
#pragma once
#include <_wcc_win.h>
#include <winsock2.h>
typedef struct addrinfoW {
 int ai_flags,ai_family,ai_socktype,ai_protocol;
 size_t ai_addrlen;LPWSTR ai_canonname;SOCKADDR*ai_addr;struct addrinfoW*ai_next;
} ADDRINFOW,*PADDRINFOW;
typedef struct addrinfo {
 int ai_flags,ai_family,ai_socktype,ai_protocol;
 size_t ai_addrlen;LPSTR ai_canonname;SOCKADDR*ai_addr;struct addrinfo*ai_next;
} ADDRINFOA,*PADDRINFOA;
int InetPtonW(int,LPCWSTR,PVOID);
LPCWSTR InetNtopW(int,const void*,LPWSTR,size_t);
int GetAddrInfoW(LPCWSTR,LPCWSTR,const ADDRINFOW*,ADDRINFOW**);
void FreeAddrInfoW(ADDRINFOW*);
int inet_pton(int,LPCSTR,PVOID);
LPCSTR inet_ntop(int,const void*,LPSTR,size_t);
int getaddrinfo(LPCSTR,LPCSTR,const ADDRINFOA*,ADDRINFOA**);
void freeaddrinfo(ADDRINFOA*);
#define InetPtonA inet_pton
#define InetNtopA inet_ntop
#define GetAddrInfoA getaddrinfo
#define FreeAddrInfoA freeaddrinfo
typedef ADDRINFOA ADDRINFO,*PADDRINFO;
#ifdef UNICODE
typedef ADDRINFOW ADDRINFOT,*PADDRINFOT;
#define FreeAddrInfo FreeAddrInfoW
#define GetAddrInfo GetAddrInfoW
#define InetNtop InetNtopW
#define InetPton InetPtonW
#else
typedef ADDRINFOA ADDRINFOT,*PADDRINFOT;
#define FreeAddrInfo FreeAddrInfoA
#define GetAddrInfo GetAddrInfoA
#define InetNtop InetNtopA
#define InetPton InetPtonA
#endif
#define AI_PASSIVE 1
#define AI_CANONNAME 2
#define AI_NUMERICHOST 4
#define AI_NUMERICSERV 8
#define AI_ALL 0x100
#define AI_ADDRCONFIG 0x400
#define AI_V4MAPPED 0x800
#define INET_ADDRSTRLEN 22
#define INET6_ADDRSTRLEN 65
