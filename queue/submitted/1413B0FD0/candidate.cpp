typedef unsigned long long dnssd_sock_t;
#define FD_SETSIZE 64
typedef struct fd_set
{
    unsigned int fd_count;
    dnssd_sock_t fd_array[FD_SETSIZE];
} fd_set;
struct timeval
{
    long tv_sec;
    long tv_usec;
};
extern "C" __declspec(dllimport) int __stdcall select(int nfds, fd_set* readfds, fd_set* writefds, fd_set* exceptfds, const struct timeval* timeout);

#define FD_ZERO(set) (((fd_set*)(set))->fd_count = 0)
#define FD_SET(fd, set) do { \
    unsigned int __i; \
    for (__i = 0; __i < ((fd_set*)(set))->fd_count; __i++) { \
        if (((fd_set*)(set))->fd_array[__i] == (fd)) \
            break; \
    } \
    if (__i == ((fd_set*)(set))->fd_count) { \
        if (((fd_set*)(set))->fd_count < FD_SETSIZE) { \
            ((fd_set*)(set))->fd_array[__i] = (fd); \
            ((fd_set*)(set))->fd_count++; \
        } \
    } \
} while (0)

void sub_00000001413B0D60(void* pUnused, const char* pFormat, ...);   // 0x00000001413B0D60
#define syslog sub_00000001413B0D60
#define LOG_WARNING ((void*)0x1388)
#define DNSSD_CLIENT_TIMEOUT 10
#define kDNSServiceErr_Timeout (-65568)

extern int g_0000000141F67FE8;   // 0x0000000141F67FE8
#define gDaemonErr g_0000000141F67FE8

// dnssd_clientstub.c wait_for_daemon: waits for the daemon to answer on the socket, remembering a timeout.
// 0x00000001413B0FD0
int sub_00000001413B0FD0(dnssd_sock_t sock)
{
    if (!gDaemonErr)
    {
        fd_set set;
        struct timeval tv;
        FD_ZERO(&set);
        FD_SET(sock, &set);
        tv.tv_sec = DNSSD_CLIENT_TIMEOUT;
        tv.tv_usec = 0;
        if (!select((int)(sock + 1), &set, 0, 0, &tv))
        {
            syslog(LOG_WARNING, "dnssd_clientstub wait_for_daemon timed out");
            gDaemonErr = kDNSServiceErr_Timeout;
        }
    }
    return gDaemonErr;
}
