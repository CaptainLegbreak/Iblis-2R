// iblis: lang:c
/* libcurl's Curl_socketpair (lib/socketpair.c, 7.8x): a connected pair of loopback sockets, for systems without
   socketpair(). */
#include <string.h>

typedef unsigned long long curl_socket_t;
typedef int curl_socklen_t;
typedef long long ssize_t;
#define CURL_SOCKET_BAD (~(curl_socket_t)0)
#define SOCKET_ERROR_RESULT (-1)
#define AF_INET 2
#define SOCK_STREAM 1
#define IPPROTO_TCP 6
#define SOL_SOCKET 0xffff
#define SO_REUSEADDR 0x0004
#define INADDR_LOOPBACK 0x7f000001

struct in_addr { union { unsigned long S_addr; } S_un; };
struct sockaddr { unsigned short sa_family; char sa_data[14]; };
struct sockaddr_in { short sin_family; unsigned short sin_port; struct in_addr sin_addr; char sin_zero[8]; };

__declspec(dllimport) curl_socket_t __stdcall socket(int af, int type, int protocol);
__declspec(dllimport) unsigned long __stdcall htonl(unsigned long hostlong);
__declspec(dllimport) int __stdcall setsockopt(curl_socket_t s, int level, int optname, const char* optval, int optlen);
__declspec(dllimport) int __stdcall bind(curl_socket_t s, const struct sockaddr* name, int namelen);
__declspec(dllimport) int __stdcall getsockname(curl_socket_t s, struct sockaddr* name, int* namelen);
__declspec(dllimport) int __stdcall listen(curl_socket_t s, int backlog);
__declspec(dllimport) int __stdcall connect(curl_socket_t s, const struct sockaddr* name, int namelen);
__declspec(dllimport) curl_socket_t __stdcall accept(curl_socket_t s, struct sockaddr* addr, int* addrlen);
__declspec(dllimport) int __stdcall send(curl_socket_t s, const char* buf, int len, int flags);
__declspec(dllimport) int __stdcall recv(curl_socket_t s, char* buf, int len, int flags);
__declspec(dllimport) int __stdcall closesocket(curl_socket_t s);

int sub_0000000140B966C0(char* pBuffer, unsigned long long nCapacity, const char* szFormat, ...);   // 0x0000000140B966C0
/* curl_msnprintf */

// 0x0000000140B9EFD0
int Curl_socketpair(int domain, int type, int protocol,
                    curl_socket_t socks[2])
{
  union {
    struct sockaddr_in inaddr;
    struct sockaddr addr;
  } a;
  curl_socket_t listener;
  curl_socklen_t addrlen = sizeof(a.inaddr);
  int reuse = 1;
  char data[2][12];
  ssize_t dlen;
  (void)domain;
  (void)type;
  (void)protocol;

  listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  if(listener == CURL_SOCKET_BAD)
    return -1;

  memset(&a, 0, sizeof(a));
  a.inaddr.sin_family = AF_INET;
  a.inaddr.sin_addr.S_un.S_addr = htonl(INADDR_LOOPBACK);
  a.inaddr.sin_port = 0;

  socks[0] = socks[1] = CURL_SOCKET_BAD;

  if(setsockopt(listener, SOL_SOCKET, SO_REUSEADDR,
                (char *)&reuse, (curl_socklen_t)sizeof(reuse)) == -1)
    goto error;
  if(bind(listener, &a.addr, sizeof(a.inaddr)) == -1)
    goto error;
  if(getsockname(listener, &a.addr, &addrlen) == -1)
    goto error;
  if(listen(listener, 1) == -1)
    goto error;
  socks[0] = socket(AF_INET, SOCK_STREAM, 0);
  if(socks[0] == CURL_SOCKET_BAD)
    goto error;
  if(connect(socks[0], &a.addr, sizeof(a.inaddr)) == -1)
    goto error;
  socks[1] = accept(listener, NULL, NULL);
  if(socks[1] == CURL_SOCKET_BAD)
    goto error;

  /* verify that nothing else connected */
  sub_0000000140B966C0(data[0], sizeof(data[0]), "%p", socks);
  dlen = strlen(data[0]);
  if((ssize_t)send(socks[0], data[0], (int)dlen, 0) != dlen)
    goto error;
  if((ssize_t)recv(socks[1], data[1], (int)sizeof(data[1]), 0) != dlen)
    goto error;
  if(memcmp(data[0], data[1], dlen))
    goto error;

  closesocket(listener);
  return 0;

  error:
  closesocket(listener);
  closesocket(socks[0]);
  closesocket(socks[1]);
  return -1;
}
