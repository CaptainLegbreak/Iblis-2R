// iblis: lang:c
/* libcurl's Curl_recv_plain (lib/sendf.c, 7.7x-7.8x, Windows), with get_pre_recved inlined. */
#include <string.h>

typedef unsigned long long curl_socket_t;
typedef long long ssize_t;
typedef int CURLcode;
#define CURLE_OK 0
#define CURLE_RECV_ERROR 56
#define CURLE_AGAIN 81
#define EWOULDBLOCK_ 10035 /* WSAEWOULDBLOCK */
#define STRERROR_LEN 256
#define CURLMIN(x, y) ((x) < (y) ? (x) : (y))

typedef void (*FreeFunc)(void*);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

struct postponed_data
{
    char* buffer;                           // 0x00
    size_t allocated_size;                  // 0x08
    size_t recv_size;                       // 0x10
    size_t recv_processed;                  // 0x18
};

struct connectdata
{
    char pad000[0x1F0];
    curl_socket_t sock[2];                  // 0x1F0
    char pad200[0x38];
    struct postponed_data postponed[2];     // 0x238
};

struct Curl_easy
{
    char pad000[0x18];
    struct connectdata* conn;               // 0x18
    char pad020[0xDBC - 0x20];
    int os_errno;                           // 0xDBC
};

__declspec(dllimport) int __stdcall recv(curl_socket_t s, char* buf, int len, int flags);
__declspec(dllimport) int __stdcall WSAGetLastError(void);
const char* sub_0000000140B7B2D0(int err, char* buf);   // 0x0000000140B7B2D0
void Curl_failf(struct Curl_easy* data, const char* fmt, ...);   // 0x0000000140B80AC0

static size_t get_pre_recved(struct connectdata* conn, int num, char* buf, size_t len)
{
    struct postponed_data* const psnd = &(conn->postponed[num]);
    size_t copysize;
    if (!psnd->buffer)
        return 0;
    copysize = 0;
    if (psnd->recv_size > psnd->recv_processed)
    {
        copysize = CURLMIN(len, psnd->recv_size - psnd->recv_processed);
        memcpy(buf, psnd->buffer + psnd->recv_processed, copysize);
        psnd->recv_processed += copysize;
    }
    else
        copysize = 0;
    if (psnd->recv_processed == psnd->recv_size)
    {
        gpfn_0000000141997548(psnd->buffer);
        psnd->buffer = NULL;
        psnd->allocated_size = 0;
        psnd->recv_size = 0;
        psnd->recv_processed = 0;
    }
    return copysize;
}

/* Receives from the socket, first handing out anything already read ahead. */
// 0x0000000140B80DE0
ssize_t sub_0000000140B80DE0(struct Curl_easy* data, int num, char* buf, size_t len, CURLcode* code)
{
    struct connectdata* conn;
    curl_socket_t sockfd;
    ssize_t nread;
    conn = data->conn;
    sockfd = conn->sock[num];
    nread = get_pre_recved(conn, num, buf, len);
    if (nread > 0)
    {
        *code = CURLE_OK;
        return nread;
    }

    nread = (ssize_t)recv(sockfd, buf, (int)len, 0);

    *code = CURLE_OK;
    if (-1 == nread)
    {
        int err = WSAGetLastError();
        if (EWOULDBLOCK_ == err)
            *code = CURLE_AGAIN;
        else
        {
            char buffer[STRERROR_LEN];
            Curl_failf(data, "Recv failure: %s", sub_0000000140B7B2D0(err, buffer));
            data->os_errno = err;
            *code = CURLE_RECV_ERROR;
        }
    }
    return nread;
}
