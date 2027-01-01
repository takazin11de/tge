#pragma wcc_lib ws2_32
#pragma once
#include <_wcc_win.h>
typedef UINT_PTR SOCKET;typedef struct WSAData{WORD wVersion,wHighVersion;USHORT iMaxSockets,iMaxUdpDg;char*lpVendorInfo;char szDescription[257],szSystemStatus[129];}WSADATA;typedef struct sockaddr{USHORT sa_family;char sa_data[14];}SOCKADDR;typedef struct in_addr{ULONG s_addr;}IN_ADDR;typedef struct sockaddr_in{short sin_family;USHORT sin_port;IN_ADDR sin_addr;char sin_zero[8];}SOCKADDR_IN;
int WSAStartup(WORD,WSADATA*);
int WSACleanup(void);
int WSAGetLastError(void);
SOCKET socket(int,int,int);
int closesocket(SOCKET);
int bind(SOCKET,const SOCKADDR*,int);
int listen(SOCKET,int);
SOCKET accept(SOCKET,SOCKADDR*,int*);
int connect(SOCKET,const SOCKADDR*,int);
int send(SOCKET,const char*,int,int);
int recv(SOCKET,char*,int,int);
int shutdown(SOCKET,int);
USHORT htons(USHORT);
USHORT ntohs(USHORT);
ULONG htonl(ULONG);
ULONG ntohl(ULONG);

#define INADDR_ANY 0UL
#define SOCKET_ERROR (-1)
#define INVALID_SOCKET ((SOCKET)-1)
#define SOCK_DGRAM 2
#define SOCK_STREAM 1
#define AF_INET6 23
#define AF_INET 2

typedef enum {
 IPPROTO_TCP = 6,
 IPPROTO_UDP = 17
} IPPROTO;

#define AF_UNSPEC 0
typedef SOCKADDR *PSOCKADDR,*LPSOCKADDR;
typedef struct _SOCKET_ADDRESS { LPSOCKADDR lpSockaddr; int iSockaddrLength; } SOCKET_ADDRESS,*PSOCKET_ADDRESS;
typedef struct in6_addr { union { BYTE Byte[16]; WORD Word[8]; } u; } IN6_ADDR,*PIN6_ADDR;
#define s6_addr u.Byte
typedef struct sockaddr_in6 {
 USHORT sin6_family,sin6_port; ULONG sin6_flowinfo; IN6_ADDR sin6_addr; ULONG sin6_scope_id;
} SOCKADDR_IN6,*PSOCKADDR_IN6;
