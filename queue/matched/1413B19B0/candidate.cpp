// From mDNSResponder's client library (dnssd_clientstub.c, Copyright Apple Inc., Three-Clause BSD License):
// reads one or more replies from the daemon and passes them to their handler.
void sub_00000001413B0D60(void* pUnused, const char* pFormat, ...);   // 0x00000001413B0D60
#define syslog(priority, ...) sub_00000001413B0D60((void*)(priority), __VA_ARGS__)
#define LOG_WARNING 0x1388
typedef unsigned long long dnssd_sock_t;
#define dnssd_InvalidSocket ((dnssd_sock_t)-1)
#define ValidatorBits 0x12345678
#define DNSServiceRefSocketValid(X) ((X)->sockfd != dnssd_InvalidSocket)
#define DNSServiceRefValid(X) (DNSServiceRefSocketValid(X) && (((X)->sockfd ^ (X)->validator) == ValidatorBits))

typedef struct _DNSRecordRef_t DNSRecord;
typedef struct _DNSServiceOp_t DNSServiceOp;
struct CallbackHeader;
typedef void (*ProcessReplyFn)(DNSServiceOp* const sdr, const CallbackHeader* const cbh, const char* data, const char* const end);
typedef union { void* context; unsigned int u32[2]; } client_context_t;
struct _DNSServiceOp_t
{
    DNSServiceOp* next;                     // 0x00
    DNSServiceOp* primary;                  // 0x08
    dnssd_sock_t sockfd;                    // 0x10
    dnssd_sock_t validator;                 // 0x18
    client_context_t uid;                   // 0x20
    unsigned int op;                        // 0x28
    unsigned int max_index;                 // 0x2C
    unsigned int logcounter;                // 0x30
    int* moreptr;                           // 0x38
    ProcessReplyFn ProcessReply;            // 0x40
    void* AppCallback;                      // 0x48
    void* AppContext;                       // 0x50
    DNSRecord* rec;                         // 0x58
    void* kacontext;                        // 0x60
};
#pragma pack(4)
struct ipc_msg_hdr
{
    unsigned int version;                   // 0x00
    unsigned int datalen;                   // 0x04
    unsigned int ipc_flags;                 // 0x08
    unsigned int op;                        // 0x0C
    client_context_t client_context;        // 0x10
    unsigned int reg_index;                 // 0x18
};
#pragma pack()
#define VERSION 1
struct CallbackHeader
{
    ipc_msg_hdr ipc_hdr;                        // 0x00
    unsigned int cb_flags;                  // 0x1C
    unsigned int cb_interface;              // 0x20
    int cb_err;                             // 0x24
};
extern "C" __declspec(dllimport) unsigned long __stdcall htonl(unsigned long hostlong);

static __forceinline void ConvertHeaderBytes(ipc_msg_hdr* hdr)
{
    hdr->version   = htonl(hdr->version);
    hdr->datalen   = htonl(hdr->datalen);
    hdr->ipc_flags = htonl(hdr->ipc_flags);
    hdr->op        = htonl(hdr->op);
    hdr->reg_index = htonl(hdr->reg_index);
}
#include <stdlib.h>
extern "C" void* __cdecl malloc(size_t nSize);   // 0x0000000141585E48
// iblis: differs the runtime's malloc, declared as its header does
extern "C" void __cdecl free(void* pMemory);   // 0x000000014157AA04
// iblis: differs the runtime's free, declared as its header does
int sub_00000001413B0ED0(dnssd_sock_t sd, char* buf, int len);   // 0x00000001413B0ED0
#define read_all sub_00000001413B0ED0
static __forceinline unsigned int get_uint32(const char** ptr, const char* end)
{
    if (!*ptr || *ptr + 4 > end)
    {
        *ptr = 0;
        return(0);
    }
    else
    {
        unsigned char* p = (unsigned char*)*ptr;
        *ptr += 4;
        return((unsigned int)((unsigned int)p[0] << 24 | (unsigned int)p[1] << 16 | (unsigned int)p[2] << 8 | p[3]));
    }
}
extern "C" void* __cdecl calloc(size_t nCount, size_t nSize);   // 0x00000001415885BC
// iblis: differs the runtime's calloc, declared as its header does
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

#define FD_SETSIZE 64
struct fd_set
{
    unsigned int fd_count;                  // 0x00
    dnssd_sock_t fd_array[FD_SETSIZE];      // 0x08
};
struct timeval { long tv_sec; long tv_usec; };
extern "C" __declspec(dllimport) int __stdcall select(int nfds, fd_set* readfds, fd_set* writefds, fd_set* exceptfds, const timeval* timeout);
#define FD_ZERO(set) (((fd_set*)(set))->fd_count = 0)
#define FD_SET(fd, set) do { \
    unsigned int __i; \
    for (__i = 0; __i < ((fd_set*)(set))->fd_count; __i++) { \
        if (((fd_set*)(set))->fd_array[__i] == (fd)) { \
            break; \
        } \
    } \
    if (__i == ((fd_set*)(set))->fd_count) { \
        if (((fd_set*)(set))->fd_count < FD_SETSIZE) { \
            ((fd_set*)(set))->fd_array[__i] = (fd); \
            ((fd_set*)(set))->fd_count++; \
        } \
    } \
} while(0)

// Says whether another message waits on the connection.
static __forceinline int more_bytes(dnssd_sock_t sd)
{
    timeval tv = { 0, 0 };
    fd_set readfds;
    fd_set* fs;
    int ret;

    if (sd < FD_SETSIZE)
    {
        fs = &readfds;
        FD_ZERO(fs);
    }
    else
    {
        // Compute the number of integers needed for storing "sd".
        int nfdbits = sizeof(int) * 8;
        int nints = (int)(sd / nfdbits) + 1;
        fs = (fd_set*)calloc(nints, (size_t)sizeof(int));
        if (fs == 0)
        {
            syslog(LOG_WARNING, "dnssd_clientstub more_bytes: malloc failed");
            return 0;
        }
    }
    FD_SET(sd, fs);
    ret = select((int)sd + 1, fs, 0, 0, &tv);
    if (fs != &readfds)
        free(fs);
    return (ret > 0);
}

extern int g_0000000141F67FF0;   // 0x0000000141F67FF0
#define num_logs g_0000000141F67FF0

// 0x00000001413B19B0
int DNSServiceProcessResult(DNSServiceOp* sdRef)
{
    int morebytes = 0;

    if (!sdRef)
    {
        syslog(LOG_WARNING, "dnssd_clientstub DNSServiceProcessResult called with NULL DNSServiceRef");
        return -65540;
    }

    if (!DNSServiceRefValid(sdRef))
    {
        syslog(LOG_WARNING, "dnssd_clientstub DNSServiceProcessResult called with invalid DNSServiceRef %p %08X %08X", sdRef, sdRef->sockfd, sdRef->validator);
        return -65541;
    }

    if (sdRef->primary)
    {
        syslog(LOG_WARNING, "dnssd_clientstub DNSServiceProcessResult undefined for kDNSServiceFlagsShareConnection subordinate DNSServiceRef %p", sdRef);
        return -65541;
    }

    if (!sdRef->ProcessReply)
    {
        if (num_logs < 10) syslog(LOG_WARNING, "dnssd_clientstub DNSServiceProcessResult called with DNSServiceRef with no ProcessReply function");
        if (num_logs < 1000) num_logs++;
        else Sleep(1000);
        return -65541;
    }

    do
    {
        CallbackHeader cbh;
        char* data;

        // return NoError on EWOULDBLOCK. This will handle the case
        // where a non-blocking socket is told there is data, but it was a false positive.
        int result = read_all(sdRef->sockfd, (char*)&cbh.ipc_hdr, sizeof(cbh.ipc_hdr));
        if (result == -1)
        {
            // Set the ProcessReply to NULL before callback as the sdRef can get deallocated in the callback.
            sdRef->ProcessReply = 0;
            return -65563;
        }
        else if (result == -2)
        {
            if (morebytes && sdRef->logcounter < 100)
            {
                sdRef->logcounter++;
                syslog(LOG_WARNING, "dnssd_clientstub DNSServiceProcessResult error: select indicated data was waiting but read_all returned EWOULDBLOCK");
            }
            return 0;
        }

        ConvertHeaderBytes(&cbh.ipc_hdr);
        if (cbh.ipc_hdr.version != VERSION)
        {
            syslog(LOG_WARNING, "dnssd_clientstub DNSServiceProcessResult daemon version %d does not match client version %d", cbh.ipc_hdr.version, VERSION);
            sdRef->ProcessReply = 0;
            return -65551;
        }

        data = (char*)malloc(cbh.ipc_hdr.datalen);
        if (!data) return -65539;
        if (read_all(sdRef->sockfd, data, cbh.ipc_hdr.datalen) < 0)
        {
            sdRef->ProcessReply = 0;
            free(data);
            return -65563;
        }
        else
        {
            const char* ptr = data;
            cbh.cb_flags     = get_uint32(&ptr, data + cbh.ipc_hdr.datalen);
            cbh.cb_interface = get_uint32(&ptr, data + cbh.ipc_hdr.datalen);
            cbh.cb_err       = get_uint32(&ptr, data + cbh.ipc_hdr.datalen);

            // CAUTION: We have to handle the case where the client calls DNSServiceRefDeallocate from within the callback function.
            // To do this we set moreptr to point to morebytes. If the client does call DNSServiceRefDeallocate(),
            // then that routine will clear morebytes for us, and cause us to exit our loop.
            morebytes = more_bytes(sdRef->sockfd);
            if (morebytes)
            {
                cbh.cb_flags |= 1;
                sdRef->moreptr = &morebytes;
            }
            if (ptr) sdRef->ProcessReply(sdRef, &cbh, ptr, data + cbh.ipc_hdr.datalen);
            // Careful code here:
            // If morebytes is non-zero, that means we set sdRef->moreptr above, and the operation was not
            // cancelled out from under us, so now we need to clear sdRef->moreptr so we don't leave a stray
            // dangling pointer pointing to a long-gone stack location.
            if (morebytes) sdRef->moreptr = 0;
            free(data);
        }
    } while (morebytes);

    return 0;
}
