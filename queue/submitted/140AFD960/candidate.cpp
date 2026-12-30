// multi_wait of libcurl 7.75.0, lib/multi.c (curl licence, Copyright Daniel Stenberg and contributors), with the members of its
// structures that the function needs. Its only caller passes no extra descriptors, no timeout, no extra wait and no wakeup, and
// the link left that code out; it is left out here too.
typedef unsigned long long size_t;
typedef unsigned long long curl_socket_t;
#define CURL_SOCKET_BAD (~(curl_socket_t)0)
typedef int CURLMcode;
#define CURLM_OK 0
#define CURLM_BAD_HANDLE 1
#define CURLM_OUT_OF_MEMORY 3
#define CURLM_RECURSIVE_API_CALL 8
#define CURL_MULTI_HANDLE 0x000bab1e
#define MAX_SOCKSPEREASYHANDLE 5
#define GETSOCK_READSOCK(x) (1 << (x))
#define GETSOCK_WRITESOCK(x) (1 << ((x) + 16))
#define NUM_POLLS_ON_STACK 10
#define POLLIN (0x0100 | 0x0200)
#define POLLOUT 0x0010

struct Curl_easy
{
    unsigned int magic;                     // 0x00
    Curl_easy* next;                        // 0x08
};
struct Curl_multi
{
    int magic;                              // 0x000
    Curl_easy* easyp;                       // 0x008
    char pad010[0x17A];
    bool in_callback;                       // 0x18A
};
struct pollfd
{
    curl_socket_t fd;                       // 0x00
    short events;                           // 0x08
    short revents;                          // 0x0A
};
struct curl_waitfd
{
    curl_socket_t fd;                       // 0x00
    short events;                           // 0x08
    short revents;                          // 0x0A
};

typedef void* (*curl_malloc_callback)(size_t);
typedef void (*curl_free_callback)(void*);
extern curl_malloc_callback gpfn_00000001418A8548;      // 0x00000001418A8548
extern curl_free_callback gpfn_00000001418A86E8;        // 0x00000001418A86E8

// multi_getsock
int sub_0000000140AFD540(Curl_easy* data, curl_socket_t* socks);   // 0x0000000140AFD540
// iblis: differs this is the library's own prototype
// multi_timeout
CURLMcode sub_0000000140B00300(Curl_multi* multi, long* timeout_ms);   // 0x0000000140B00300
// Curl_poll
int sub_0000000140B1E130(pollfd* ufds, unsigned int nfds, long long timeout_ms);   // 0x0000000140B1E130

// 0x0000000140AFD960
CURLMcode sub_0000000140AFD960(Curl_multi* multi, curl_waitfd* extra_fds, unsigned int extra_nfds, int timeout_ms, int* ret, bool extrawait, bool use_wakeup)
{
    Curl_easy* data;
    curl_socket_t sockbunch[MAX_SOCKSPEREASYHANDLE];
    int bitmap;
    unsigned int i;
    unsigned int nfds = 0;
    unsigned int curlfds;
    long timeout_internal;
    int retcode = 0;
    pollfd a_few_on_stack[NUM_POLLS_ON_STACK];
    pollfd* ufds = &a_few_on_stack[0];
    bool ufds_malloc = false;

    if (!(multi && multi->magic == CURL_MULTI_HANDLE))
        return CURLM_BAD_HANDLE;

    if (multi->in_callback)
        return CURLM_RECURSIVE_API_CALL;

    // Count up how many fds we have from the multi handle
    data = multi->easyp;
    while (data)
    {
        bitmap = sub_0000000140AFD540(data, sockbunch);

        for (i = 0; i < MAX_SOCKSPEREASYHANDLE; i++)
        {
            curl_socket_t s = CURL_SOCKET_BAD;

            if (bitmap & GETSOCK_READSOCK(i))
            {
                ++nfds;
                s = sockbunch[i];
            }
            if (bitmap & GETSOCK_WRITESOCK(i))
            {
                ++nfds;
                s = sockbunch[i];
            }
            if (s == CURL_SOCKET_BAD)
                break;
        }

        data = data->next;      // check next handle
    }

    // If the internally desired timeout is actually shorter than requested from the outside, then use the shorter time; here the
    // time from the outside is zero.
    (void)sub_0000000140B00300(multi, &timeout_internal);

    curlfds = nfds;             // number of internal file descriptors

    if (nfds > NUM_POLLS_ON_STACK)
    {
        // 'nfds' is a 32 bit value and 'struct pollfd' is typically 8 bytes big, so at 2^29 sockets this value might wrap. When a
        // process gets the capability to actually handle over 500 million sockets this calculation needs a integer overflow check.
        ufds = static_cast<pollfd*>(gpfn_00000001418A8548(nfds * sizeof(pollfd)));
        if (!ufds)
            return CURLM_OUT_OF_MEMORY;
        ufds_malloc = true;
    }
    nfds = 0;

    // only do the second loop if we found descriptors in the first stage run above
    if (curlfds)
    {
        // Add the curl handles to our pollfds first
        data = multi->easyp;
        while (data)
        {
            bitmap = sub_0000000140AFD540(data, sockbunch);

            for (i = 0; i < MAX_SOCKSPEREASYHANDLE; i++)
            {
                curl_socket_t s = CURL_SOCKET_BAD;

                if (bitmap & GETSOCK_READSOCK(i))
                {
                    ufds[nfds].fd = sockbunch[i];
                    ufds[nfds].events = POLLIN;
                    ++nfds;
                    s = sockbunch[i];
                }
                if (bitmap & GETSOCK_WRITESOCK(i))
                {
                    ufds[nfds].fd = sockbunch[i];
                    ufds[nfds].events = POLLOUT;
                    ++nfds;
                    s = sockbunch[i];
                }
                if (s == CURL_SOCKET_BAD)
                    break;
            }

            data = data->next;  // check next handle
        }
    }

    if (nfds)
    {
        // wait...
        int pollrc = sub_0000000140B1E130(ufds, nfds, 0);

        if (pollrc > 0)
            retcode = pollrc;
    }

    if (ufds_malloc)
        gpfn_00000001418A86E8(ufds);
    if (ret)
        *ret = retcode;

    return CURLM_OK;
}
