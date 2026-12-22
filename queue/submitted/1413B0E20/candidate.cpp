typedef unsigned long long dnssd_sock_t;
extern "C" __declspec(dllimport) int __stdcall send(dnssd_sock_t s, const char* buf, int len, int flags);
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError(void);

void sub_00000001413B0D60(void* pUnused, const char* pFormat, ...);   // 0x00000001413B0D60
char* sub_00000001413B30B0(unsigned int nError);   // 0x00000001413B30B0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

#define syslog sub_00000001413B0D60
#define LOG_WARNING ((void*)0x1388)
#define dnssd_errno WSAGetLastError()
#define dnssd_strerror(X) sub_00000001413B30B0(X)

// dnssd_clientstub.c write_all: sends the whole buffer, looping over partial sends.
// 0x00000001413B0E20
int sub_00000001413B0E20(dnssd_sock_t sd, char* buf, size_t len)
{
    while (len)
    {
        int num_written = send(sd, buf, (long)len, 0);
        if (num_written < 0 || (size_t)num_written > len)
        {
            syslog(LOG_WARNING, "dnssd_clientstub write_all(%d) failed %ld/%ld %d %s", sd,
                   (long)num_written, (long)len,
                   (num_written < 0) ? dnssd_errno                 : 0,
                   (num_written < 0) ? dnssd_strerror(dnssd_errno) : g_00000001415F6C40);
            return -1;
        }
        buf += num_written;
        len -= num_written;
    }
    return 0;
}
