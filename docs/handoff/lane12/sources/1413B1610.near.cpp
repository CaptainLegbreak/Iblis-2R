// From mDNSResponder's client library (dnssd_clientstub.c, Copyright Apple Inc., Three-Clause BSD License):
// sends a request to the daemon and waits for its error code.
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
extern "C" __declspec(dllimport) unsigned long __stdcall htonl(unsigned long hostlong);

static __forceinline void ConvertHeaderBytes(ipc_msg_hdr* hdr)
{
    hdr->version   = htonl(hdr->version);
    hdr->datalen   = htonl(hdr->datalen);
    hdr->ipc_flags = htonl(hdr->ipc_flags);
    hdr->op        = htonl(hdr->op);
    hdr->reg_index = htonl(hdr->reg_index);
}
extern "C" void __cdecl free(void* pMemory);   // 0x000000014157AA04
// iblis: differs the runtime's free, declared as its header does
int sub_00000001413B0E20(dnssd_sock_t sd, char* buf, size_t len);   // 0x00000001413B0E20
#define write_all sub_00000001413B0E20
int sub_00000001413B0ED0(dnssd_sock_t sd, char* buf, int len);   // 0x00000001413B0ED0
#define read_all sub_00000001413B0ED0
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
extern "C" __declspec(dllimport) int __stdcall bind(dnssd_sock_t s, const sockaddr* name, int namelen);
extern "C" __declspec(dllimport) int __stdcall getsockname(dnssd_sock_t s, sockaddr* name, int* namelen);
extern "C" __declspec(dllimport) int __stdcall listen(dnssd_sock_t s, int backlog);
extern "C" __declspec(dllimport) dnssd_sock_t __stdcall accept(dnssd_sock_t s, sockaddr* addr, int* addrlen);
extern "C" __declspec(dllimport) unsigned long __stdcall ntohl(unsigned long netlong);
int sub_00000001413B0FD0(dnssd_sock_t sock);   // 0x00000001413B0FD0
#define set_waitlimit sub_00000001413B0FD0

#define deliver_request_bailout(MSG) \
    do { syslog(LOG_WARNING, "dnssd_clientstub deliver_request: %s failed %d (%s)", (MSG), dnssd_errno, dnssd_strerror(dnssd_errno)); goto cleanup; } while(0)

// 0x00000001413B1610
int deliver_request(ipc_msg_hdr* hdr, DNSServiceOp* sdr)
{
    unsigned int datalen = hdr->datalen;    // We take a copy here because we're going to convert hdr->datalen to network byte order
    char* const data = (char*)hdr + sizeof(ipc_msg_hdr);
    dnssd_sock_t listenfd = dnssd_InvalidSocket, errsd = dnssd_InvalidSocket;
    int err = -65537;
    int MakeSeparateReturnSocket = 0;

    // Note: need to check hdr->op, not sdr->op.
    if (sdr->primary || hdr->op == 2 || hdr->op == 3 || hdr->op == 10 || hdr->op == 11)
        MakeSeparateReturnSocket = 1;

    if (!DNSServiceRefValid(sdr))
    {
        syslog(LOG_WARNING, "dnssd_clientstub deliver_request: invalid DNSServiceRef %p %08X %08X", sdr, sdr->sockfd, sdr->validator);
        return -65541;
    }

    if (MakeSeparateReturnSocket)
    {
        union { unsigned short s; unsigned char b[2]; } port;
        sockaddr_in caddr;
        int len = sizeof(caddr);
        listenfd = socket(2, 1, 0);
        if (listenfd == dnssd_InvalidSocket) deliver_request_bailout("TCP socket");

        caddr.sin_family = 2;
        caddr.sin_port   = 0;
        caddr.sin_addr   = inet_addr("127.0.0.1");
        if (bind(listenfd, (sockaddr*)&caddr, sizeof(caddr)) < 0) deliver_request_bailout("TCP bind");
        if (getsockname(listenfd, (sockaddr*)&caddr, &len)   < 0) deliver_request_bailout("TCP getsockname");
        if (listen(listenfd, 1)                              < 0) deliver_request_bailout("TCP listen");
        port.s = caddr.sin_port;
        data[0] = port.b[0];  // don't switch the byte order, as the
        data[1] = port.b[1];  // daemon expects it in network byte order
    }

    ConvertHeaderBytes(hdr);
    if (write_all(sdr->sockfd, (char*)hdr, datalen + sizeof(ipc_msg_hdr)) < 0)
    {
        syslog(0x3e8, "dnssd_clientstub deliver_request ERROR: write_all(%d, %lu bytes) failed", sdr->sockfd, (unsigned long)(datalen + sizeof(ipc_msg_hdr)));
        goto cleanup;
    }

    if (!MakeSeparateReturnSocket) errsd = sdr->sockfd;
    if (MakeSeparateReturnSocket || sdr->op == 16)
    {
        // At this point we may block in accept for a few milliseconds waiting for the daemon to connect back to us
        sockaddr_in daddr;
        int len = sizeof(daddr);
        if ((err = set_waitlimit(listenfd)) != 0) goto cleanup;
        errsd = accept(listenfd, (sockaddr*)&daddr, &len);
        if (errsd == dnssd_InvalidSocket) deliver_request_bailout("accept");
        closesocket(listenfd);
        listenfd = dnssd_InvalidSocket;
        if (sdr->op == 16)
        {
            err = 0;
            goto cleanup;
        }
    }

    // At this point we may block in read_all for a few milliseconds waiting for the daemon to send us the error code
    if ((err = set_waitlimit(errsd)) == 0)
    {
        if (read_all(errsd, (char*)&err, (int)sizeof(err)) < 0) err = -65563;
        else err = ntohl(err);
    }

cleanup:
    if (MakeSeparateReturnSocket)
    {
        if (listenfd != dnssd_InvalidSocket) closesocket(listenfd);
        if (errsd != dnssd_InvalidSocket) closesocket(errsd);
    }

    free(hdr);
    return err;
}
