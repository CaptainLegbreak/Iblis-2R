// From mDNSResponder's client library (dnssd_clientstub.c, Copyright Apple Inc., Three-Clause BSD License):
// registers a service with the daemon.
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
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0
static __forceinline void put_uint16(unsigned short s, char** ptr)
{
    (*ptr)[0] = (char)((s >> 8) & 0xFF);
    (*ptr)[1] = (char)((s     ) & 0xFF);
    *ptr += 2;
}
static __forceinline void put_rdata(const int rdlen, const unsigned char* rdata, char** ptr)
{
    memcpy(*ptr, rdata, rdlen);
    *ptr += rdlen;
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
void handle_regservice_response(DNSServiceOp* const sdr, const CallbackHeader* const cbh, const char* data, const char* const end);   // 0x00000001413B2960
void sub_000000014138F1C0();   // 0x000000014138F1C0

// The one caller always passes the same flags and function, and no interface, domain, host or text record, so those are written here.
#define kDNSServiceFlagsNoAutoRename 0x8
// 0x00000001413B2B10
int DNSServiceRegister(DNSServiceOp** sdRef, unsigned int, unsigned int, const char* name, const char* regtype, const char*, const char*,
    unsigned short PortInNetworkByteOrder, unsigned short, const void*, void*, void* context)
{
    const unsigned int flags = kDNSServiceFlagsNoAutoRename;
    const unsigned int interfaceIndex = 0;
    const char* const domain = "";
    const char* const host = "";
    const unsigned short txtLen = 0;
    const void* txtRecord = 0;
    char* ptr;
    size_t len;
    ipc_msg_hdr* hdr;
    int err;
    union { unsigned short s; unsigned char b[2]; } port = { PortInNetworkByteOrder };

    if (!name) name = "";
    if (!regtype) return -65540;
    txtRecord = (void*)"";

    err = ConnectToServer(sdRef, flags, 5, handle_regservice_response, (void*)sub_000000014138F1C0, context);
    if (err) return err;    // On error ConnectToServer leaves *sdRef set to NULL

    len = sizeof(flags);
    len += sizeof(unsigned int);    // interfaceIndex
    len += strlen(name) + strlen(regtype) + strlen(domain) + strlen(host) + 4;
    len += 2 * sizeof(unsigned short);  // port, txtLen
    len += txtLen;

    hdr = create_hdr(5, &len, &ptr, (*sdRef)->primary ? 1 : 0, *sdRef);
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
    put_string(host, &ptr);
    *ptr++ = port.b[0];
    *ptr++ = port.b[1];
    put_uint16(txtLen, &ptr);
    put_rdata(txtLen, (const unsigned char*)txtRecord, &ptr);

    err = deliver_request(hdr, *sdRef);     // Will free hdr for us
    if (err)
    {
        DNSServiceRefDeallocate(*sdRef);
        *sdRef = 0;
    }
    return err;
}
