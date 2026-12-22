typedef unsigned long long dnssd_sock_t;
extern "C" __declspec(dllimport) int __stdcall recv(dnssd_sock_t s, char* buf, int len, int flags);
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError(void);
extern "C" int* __cdecl _errno(void);
#define errno (*_errno())
#define EINTR 4

void sub_00000001413B0D60(void* pUnused, const char* pFormat, ...);   // 0x00000001413B0D60
char* sub_00000001413B30B0(unsigned int nError);   // 0x00000001413B30B0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

#define syslog sub_00000001413B0D60
#define LOG_WARNING ((void*)0x1388)
#define LOG_INFO ((void*)0x3E8)
#define dnssd_errno WSAGetLastError()
#define dnssd_strerror(X) sub_00000001413B30B0(X)
#define dnssd_EWOULDBLOCK 10035

// dnssd_clientstub.c read_all: reads exactly len bytes, retrying on EINTR; 0 on success, -2 when it would
// block, else -1.
// 0x00000001413B0ED0
int sub_00000001413B0ED0(dnssd_sock_t sd, char* buf, int len)
{
    while (len)
    {
        int num_read = recv(sd, buf, len, 0);
        if ((num_read < 0) && (errno == EINTR))
        {
            syslog(LOG_INFO, "dnssd_clientstub read_all: EINTR continue");
            continue;
        }
        if ((num_read == 0) || (num_read < 0) || (num_read > len))
        {
            int printWarn = 0;
            printWarn = (dnssd_errno != dnssd_EWOULDBLOCK);
            if (printWarn)
                syslog(LOG_WARNING, "dnssd_clientstub read_all(%d) failed %ld/%ld %d %s", sd,
                       (long)num_read, (long)len,
                       (num_read < 0) ? dnssd_errno                 : 0,
                       (num_read < 0) ? dnssd_strerror(dnssd_errno) : g_00000001415F6C40);
            return (num_read < 0 && dnssd_errno == dnssd_EWOULDBLOCK) ? -2 : -1;
        }
        buf += num_read;
        len -= num_read;
    }
    return 0;
}
