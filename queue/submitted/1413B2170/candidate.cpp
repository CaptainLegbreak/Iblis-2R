// From mDNSResponder's client library (dnssd_clientstub.c, Copyright Apple Inc., Three-Clause BSD License):
// asks the daemon to resolve a service to its host and port.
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
#include <stdlib.h>
extern "C" void* __cdecl malloc(size_t nSize);   // 0x0000000141585E48
// iblis: differs the runtime's malloc, declared as its header does
extern "C" void* memset(void*, int, size_t);   // 0x0000000141571240
extern "C" size_t strlen(const char*);
extern "C" char* strcpy(char*, const char*);
#pragma intrinsic(strlen, strcpy)

static __forceinline void put_string(const char* str, char** ptr)
{
    if (!str) str = "";
    strcpy(*ptr, str);
    *ptr += strlen(str) + 1;
}
static __forceinline void put_uint32(const unsigned int l, char** ptr)
{
    (*ptr)[0] = (char)((l >> 24) & 0xFF);
    (*ptr)[1] = (char)((l >> 16) & 0xFF);
    (*ptr)[2] = (char)((l >>  8) & 0xFF);
    (*ptr)[3] = (char)((l      ) & 0xFF);
    *ptr += 4;
}
static __forceinline ipc_msg_hdr* create_hdr(unsigned int op, size_t* len, char** data_start, int SeparateReturnSocket, DNSServiceOp* ref)
{
    char* msg = 0;
    ipc_msg_hdr* hdr;
    int datalen;
    if (SeparateReturnSocket) *len += 2;    // Allocate space for two-byte port number
    datalen = (int)*len;
    *len += sizeof(ipc_msg_hdr);

    // Write message to buffer
    msg = (char*)malloc(*len);
    if (!msg)
    {
        syslog(LOG_WARNING, "dnssd_clientstub create_hdr: malloc failed");
        return 0;
    }
    memset(msg, 0, *len);
    hdr = (ipc_msg_hdr*)msg;
    *data_start = msg + sizeof(ipc_msg_hdr);
    hdr->version        = VERSION;
    hdr->datalen        = datalen;
    hdr->ipc_flags      = 0;
    hdr->op             = op;
    hdr->client_context = ref->uid;
    hdr->reg_index      = 0;
    char* q = *data_start;
    if (SeparateReturnSocket)
    {
        *q++ = 0;
        *q++ = 0;
        *data_start = q;
    }
    return hdr;
}

int ConnectToServer(DNSServiceOp** ref, unsigned int flags, unsigned int op, ProcessReplyFn ProcessReply, void* AppCallback, void* AppContext);   // 0x00000001413B1140
int deliver_request(ipc_msg_hdr* hdr, DNSServiceOp* sdr);   // 0x00000001413B1610
void DNSServiceRefDeallocate(DNSServiceOp* sdRef);   // 0x00000001413B1E00
// iblis: differs its definition takes the operation itself
void handle_resolve_response(DNSServiceOp* const sdr, const CallbackHeader* const cbh, const char* data, const char* const end);   // 0x00000001413B1FB0
// iblis: differs the same object, seen through the types this unit names
int sub_00000001413903B0(void* a1, void* a2, void* a3, void* a4, void* p5, void* p6, unsigned short n7, void* a8, void* a9, void* p10);   // 0x00000001413903B0

// The one caller always passes the same flags and the same function, so both are written here.
#define kDNSServiceFlagsForceMulticast 0x400
// 0x00000001413B2170
int DNSServiceResolve(DNSServiceOp** sdRef, unsigned int, unsigned int interfaceIndex, const char* name, const char* regtype, const char* domain, void* pfnReply, void* context)
{
    void* callBack = pfnReply;
    const unsigned int flags = kDNSServiceFlagsForceMulticast;
    char* ptr;
    size_t len;
    ipc_msg_hdr* hdr;
    int err;

    callBack = (void*)sub_00000001413903B0;
    if (!name || !regtype || !domain || !callBack) return -65540;

    err = ConnectToServer(sdRef, flags, 7, handle_resolve_response, callBack, context);
    if (err) return err;    // On error ConnectToServer leaves *sdRef set to NULL

    // Calculate total message length
    len = sizeof(flags);
    len += sizeof(interfaceIndex);
    len += strlen(name) + 1;
    len += strlen(regtype) + 1;
    len += strlen(domain) + 1;

    hdr = create_hdr(7, &len, &ptr, (*sdRef)->primary ? 1 : 0, *sdRef);
    if (!hdr)
    {
        DNSServiceRefDeallocate(*sdRef);
        *sdRef = 0;
        return -65539;
    }

    put_uint32(flags, &ptr);
    put_uint32(interfaceIndex, &ptr);
    put_string(name, &ptr);
    put_string(regtype, &ptr);
    put_string(domain, &ptr);

    err = deliver_request(hdr, *sdRef);     // Will free hdr for us
    if (err)
    {
        DNSServiceRefDeallocate(*sdRef);
        *sdRef = 0;
    }
    return err;
}
