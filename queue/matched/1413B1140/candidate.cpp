// From mDNSResponder's client library (dnssd_clientstub.c, Copyright Apple Inc., Three-Clause BSD License):
// opens the connection to the daemon, or joins an operation to a shared one.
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
#include <stdlib.h>
extern "C" void* __cdecl malloc(size_t nSize);   // 0x0000000141585E48
// iblis: differs the runtime's malloc, declared as its header does
extern "C" void __cdecl free(void* pMemory);   // 0x000000014157AA04
// iblis: differs the runtime's free, declared as its header does
void FreeDNSServiceOp(DNSServiceOp* x);   // 0x00000001413B1080
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError(void);
char* sub_00000001413B30B0(unsigned int nError);   // 0x00000001413B30B0
#define dnssd_errno WSAGetLastError()
#define dnssd_strerror(X) sub_00000001413B30B0(X)
extern "C" __declspec(dllimport) int __stdcall closesocket(dnssd_sock_t s);
struct sockaddr_in
{
    unsigned short sin_family;              // 0x00
    unsigned short sin_port;                // 0x02
    unsigned long sin_addr;                 // 0x04
    char sin_zero[8];                       // 0x08
};
struct sockaddr;
extern "C" __declspec(dllimport) dnssd_sock_t __stdcall socket(int af, int type, int protocol);
extern "C" __declspec(dllimport) unsigned long __stdcall inet_addr(const char* cp);
extern "C" int __cdecl strcmp(const char* a, const char* b);   // 0x00000001415A95C0
extern "C" __declspec(dllimport) unsigned short __stdcall htons(unsigned short hostshort);
extern "C" __declspec(dllimport) int __stdcall connect(dnssd_sock_t s, const sockaddr* name, int namelen);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
struct WSADATA { char aData[408]; };
extern "C" __declspec(dllimport) int __stdcall WSAStartup(unsigned short wVersionRequired, WSADATA* lpWSAData);
struct SC_HANDLE__;
typedef SC_HANDLE__* SC_HANDLE;
struct SERVICE_STATUS
{
    unsigned long dwServiceType;            // 0x00
    unsigned long dwCurrentState;           // 0x04
    unsigned long dwControlsAccepted;       // 0x08
    unsigned long dwWin32ExitCode;          // 0x0C
    unsigned long dwServiceSpecificExitCode;   // 0x10
    unsigned long dwCheckPoint;             // 0x14
    unsigned long dwWaitHint;               // 0x18
};
struct ENUM_SERVICE_STATUSA
{
    char* lpServiceName;                    // 0x00
    char* lpDisplayName;                    // 0x08
    SERVICE_STATUS ServiceStatus;           // 0x10
};
extern "C" __declspec(dllimport) SC_HANDLE __stdcall OpenSCManagerA(const char* lpMachineName, const char* lpDatabaseName, unsigned long dwDesiredAccess);
extern "C" __declspec(dllimport) int __stdcall EnumServicesStatusA(SC_HANDLE hSCManager, unsigned long dwServiceType, unsigned long dwServiceState,
    ENUM_SERVICE_STATUSA* lpServices, unsigned long cbBufSize, unsigned long* pcbBytesNeeded, unsigned long* lpServicesReturned, unsigned long* lpResumeHandle);
extern "C" __declspec(dllimport) int __stdcall CloseServiceHandle(SC_HANDLE hSCObject);

#define translate_errno(TEST, ERRNO, ALTERNATE) (TEST) ? 0 : (ERRNO) ? (ERRNO) : (ALTERNATE)

// Says whether the Bonjour service is there but stopped or paused.
static __forceinline int IsSystemServiceDisabled()
{
    ENUM_SERVICE_STATUSA* lpService = 0;
    SC_HANDLE sc;
    int ret = 0;
    unsigned long bytesNeeded = 0;
    unsigned long srvCount;
    unsigned long resumeHandle = 0;
    unsigned long dwBytes = 0;
    unsigned long i;
    int ok;
    long err;

    sc = OpenSCManagerA(0, 0, 4);
    err = translate_errno(sc, GetLastError(), -1);
    if (err) goto exit;

    for (;;)
    {
        ok = EnumServicesStatusA(sc, 0x30, 3, lpService, dwBytes, &bytesNeeded, &srvCount, &resumeHandle);
        if (ok || GetLastError() != 234) break;

        // Now we have enough information to allocate the memory
        if (lpService) free(lpService);
        dwBytes = bytesNeeded;
        lpService = (ENUM_SERVICE_STATUSA*)malloc(dwBytes);
        if (!lpService) goto exit;
    }

    err = translate_errno(ok, GetLastError(), -1);
    if (err) goto exit;

    for (i = 0; i < srvCount; i++)
    {
        if (strcmp(lpService[i].lpServiceName, "Bonjour Service") == 0)
        {
            ret = (lpService[i].ServiceStatus.dwCurrentState == 7) || (lpService[i].ServiceStatus.dwCurrentState == 1);
            break;
        }
    }

exit:
    if (lpService) free(lpService);
    if (sc) CloseServiceHandle(sc);
    return ret;
}

extern int g_0000000141F67FEC;   // 0x0000000141F67FEC
#define g_initWinsock g_0000000141F67FEC

// 0x00000001413B1140
int ConnectToServer(DNSServiceOp** ref, unsigned int flags, unsigned int op, ProcessReplyFn ProcessReply, void* AppCallback, void* AppContext)
{
    int NumTries = 0;
    sockaddr_in saddr;
    DNSServiceOp* sdr;

    if (!ref)
    {
        syslog(LOG_WARNING, "dnssd_clientstub DNSService operation with NULL DNSServiceRef");
        return -65540;
    }

    if (flags & 0x4000)
    {
        if (!*ref)
        {
            syslog(LOG_WARNING, "dnssd_clientstub kDNSServiceFlagsShareConnection used with NULL DNSServiceRef");
            return -65540;
        }
        if (!DNSServiceRefValid(*ref) || (*ref)->op != 1 || (*ref)->primary)
        {
            syslog(LOG_WARNING, "dnssd_clientstub kDNSServiceFlagsShareConnection used with invalid DNSServiceRef %p %08X %08X", (*ref), (*ref)->sockfd, (*ref)->validator);
            *ref = 0;
            return -65541;
        }
    }

    if (!g_initWinsock)
    {
        WSADATA wsaData;
        g_initWinsock = 1;
        if (WSAStartup(0x0202, &wsaData) != 0)
        {
            *ref = 0;
            return -65563;
        }
    }
    // If the system service is disabled, we only want to try to connect once
    if (IsSystemServiceDisabled())
        NumTries = 4;

    sdr = (DNSServiceOp*)malloc(sizeof(DNSServiceOp));
    if (!sdr)
    {
        syslog(LOG_WARNING, "dnssd_clientstub ConnectToServer: malloc failed");
        *ref = 0;
        return -65539;
    }
    sdr->next          = 0;
    sdr->primary       = 0;
    sdr->sockfd        = dnssd_InvalidSocket;
    sdr->validator     = sdr->sockfd ^ ValidatorBits;
    sdr->op            = op;
    sdr->max_index     = 0;
    sdr->logcounter    = 0;
    sdr->moreptr       = 0;
    sdr->uid.u32[0]    = 0;
    sdr->uid.u32[1]    = 0;
    sdr->ProcessReply  = ProcessReply;
    sdr->AppCallback   = AppCallback;
    sdr->AppContext    = AppContext;
    sdr->rec           = 0;
    sdr->kacontext     = 0;

    if (flags & 0x4000)
    {
        DNSServiceOp** p = &(*ref)->next;       // Append ourselves to end of primary's list
        while (*p) p = &(*p)->next;
        *p = sdr;
        // Preincrement counter before we use it -- it helps with debugging if we know the all-zeroes ID should never appear
        if (++(*ref)->uid.u32[0] == 0) ++(*ref)->uid.u32[1];    // Carry into the upper half
        sdr->primary    = *ref;                                 // Set our primary pointer
        sdr->sockfd     = (*ref)->sockfd;                       // Inherit primary's socket
        sdr->validator  = (*ref)->validator;
        sdr->uid        = (*ref)->uid;
    }
    else
    {
        *ref = 0;
        sdr->sockfd    = socket(2, 1, 0);
        sdr->validator = sdr->sockfd ^ ValidatorBits;
        if (sdr->sockfd == dnssd_InvalidSocket)
        {
            syslog(LOG_WARNING, "dnssd_clientstub ConnectToServer: socket failed %d %s", dnssd_errno, dnssd_strerror(dnssd_errno));
            FreeDNSServiceOp(sdr);
            return -65539;
        }
        saddr.sin_family = 2;
        saddr.sin_addr   = inet_addr("127.0.0.1");
        saddr.sin_port   = htons(5354);

        while (1)
        {
            int err = connect(sdr->sockfd, (sockaddr*)&saddr, sizeof(saddr));
            if (!err) break;    // If we succeeded, return sdr
            // If we failed, then it may be because the daemon is still launching.
            NumTries++;
            if (NumTries < 4) Sleep(1000);
            else
            {
                closesocket(sdr->sockfd);
                FreeDNSServiceOp(sdr);
                return -65563;
            }
        }
    }

    *ref = sdr;
    return 0;
}
