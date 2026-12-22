// iblis: lang:c
/* libcurl's Curl_conninfo_local (lib/connect.c, 7.7x-7.8x), with Curl_addr2string inlined. */
#include <string.h>
#include <errno.h>

typedef unsigned long long curl_socket_t;
typedef int curl_socklen_t;
typedef unsigned char bool_t;

#define AF_INET 2
#define STRERROR_LEN 256
#undef EAFNOSUPPORT
#define EAFNOSUPPORT 10047 /* WSAEAFNOSUPPORT */
#define MAX_IPADR_LEN sizeof("ffff:ffff:ffff:ffff:ffff:ffff:255.255.255.255")

struct in_addr { unsigned long s_addr; };
struct sockaddr { unsigned short sa_family; char sa_data[14]; };
struct sockaddr_in { short sin_family; unsigned short sin_port; struct in_addr sin_addr; char sin_zero[8]; };

struct Curl_sockaddr_storage
{
    union
    {
        struct sockaddr sa;
        struct sockaddr_in sa_in;
        long long align;
        char cbuf[128];
    } buffer;
};

struct Curl_easy;

__declspec(dllimport) int __stdcall getsockname(curl_socket_t s, struct sockaddr* name, int* namelen);
__declspec(dllimport) int __stdcall WSAGetLastError(void);
__declspec(dllimport) unsigned short __stdcall ntohs(unsigned short netshort);

const char* sub_0000000140B7B2D0(int err, char* buf);   // 0x0000000140B7B2D0
#define Curl_strerror(err, buf, len) sub_0000000140B7B2D0((err), (buf))
const char* sub_0000000140BA09A0(int nFamily, const void* pSrc, char* pDst, unsigned long long nSize);   // 0x0000000140BA09A0
#define Curl_inet_ntop sub_0000000140BA09A0
void Curl_failf(struct Curl_easy* data, const char* fmt, ...);   // 0x0000000140B80AC0
#define failf Curl_failf

/* retrieves ip address and port from a sockaddr structure. note it calls Curl_inet_ntop which sets errno on fail,
   not SOCKERRNO. */
static __inline bool_t Curl_addr2string(struct sockaddr* sa, curl_socklen_t salen, char* addr, int* port)
{
    struct sockaddr_in* si = NULL;
    (void)salen;

    switch (sa->sa_family) {
    case AF_INET:
        si = (struct sockaddr_in*)(void*)sa;
        if (Curl_inet_ntop(sa->sa_family, &si->sin_addr, addr, MAX_IPADR_LEN)) {
            unsigned short us_port = ntohs(si->sin_port);
            *port = us_port;
            return 1;
        }
        break;
    default:
        break;
    }

    addr[0] = '\0';
    *port = 0;
    errno = EAFNOSUPPORT;
    return 0;
}

/* retrieves the start/end point information of a socket of an established connection */
// 0x0000000140B819F0
void sub_0000000140B819F0(struct Curl_easy* data, curl_socket_t sockfd, char* local_ip, int* local_port)
{
    char buffer[STRERROR_LEN];
    struct Curl_sockaddr_storage ssloc;
    curl_socklen_t slen;
    slen = sizeof(struct Curl_sockaddr_storage);
    memset(&ssloc, 0, sizeof(ssloc));
    if (getsockname(sockfd, (struct sockaddr*)&ssloc, &slen)) {
        int error = WSAGetLastError();
        failf(data, "getsockname() failed with errno %d: %s",
              error, Curl_strerror(error, buffer, sizeof(buffer)));
        return;
    }
    if (!Curl_addr2string((struct sockaddr*)&ssloc, slen, local_ip, local_port)) {
        failf(data, "ssloc inet_ntop() failed with errno %d: %s",
              errno, Curl_strerror(errno, buffer, sizeof(buffer)));
        return;
    }
}
