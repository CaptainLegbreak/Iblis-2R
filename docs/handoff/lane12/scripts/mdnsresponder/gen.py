import sys
R='/home/claude/iblis-2r/work/%s/candidate.cpp'
HEAD='''// From mDNSResponder's client library (dnssd_clientstub.c, Copyright Apple Inc., Three-Clause BSD License):
// %s
%s'''
LOG='''void sub_00000001413B0D60(void* pUnused, const char* pFormat, ...);   // 0x00000001413B0D60
#define syslog(priority, ...) sub_00000001413B0D60((void*)(priority), __VA_ARGS__)
#define LOG_WARNING 0x1388
'''
OP='''typedef unsigned long long dnssd_sock_t;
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
'''
OPS='''struct DNSServiceOp;
struct DNSServiceOp
{
    char p00[0x48];
    void* AppCallback;                      // 0x48
    void* AppContext;                       // 0x50
};
'''
HDR='''#pragma pack(4)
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
'''
CBH='''struct CallbackHeader
{
    %s                    // 0x00
    unsigned int cb_flags;                  // 0x1C
    unsigned int cb_interface;              // 0x20
    int cb_err;                             // 0x24
};
'''
CBHS=CBH%'char ipc_hdr[0x1C];  '
CONV='''extern "C" __declspec(dllimport) unsigned long __stdcall htonl(unsigned long hostlong);

static __forceinline void ConvertHeaderBytes(ipc_msg_hdr* hdr)
{
    hdr->version   = htonl(hdr->version);
    hdr->datalen   = htonl(hdr->datalen);
    hdr->ipc_flags = htonl(hdr->ipc_flags);
    hdr->op        = htonl(hdr->op);
    hdr->reg_index = htonl(hdr->reg_index);
}
'''
MEM='''#include <stdlib.h>
extern "C" void* __cdecl malloc(size_t nSize);   // 0x0000000141585E48
// iblis: differs the runtime's malloc, declared as its header does
'''
FREE='''extern "C" void __cdecl free(void* pMemory);   // 0x000000014157AA04
// iblis: differs the runtime's free, declared as its header does
'''
GS='''// Copies one zero-terminated string out of the message; clears *ptr when it doesn't fit or the message ends first.
static __forceinline int get_string(const char** ptr, const char* const end, char* buffer, int buflen)
{
    if (!*ptr)
    {
        *buffer = 0;
        return(-1);
    }
    else
    {
        char* const lim = buffer + buflen;
        while (*ptr < end && buffer < lim)
        {
            char c = *buffer++ = *(*ptr)++;
            if (c == 0) return(0);
        }
        if (buffer == lim) buffer--;
        *buffer = 0;
        *ptr = 0;
        return(-1);
    }
}
'''
GU16='''static __forceinline unsigned short get_uint16(const char** ptr, const char* end)
{
    if (!*ptr || *ptr + 2 > end)
    {
        *ptr = 0;
        return(0);
    }
    else
    {
        unsigned char* p = (unsigned char*)*ptr;
        *ptr += 2;
        return((unsigned short)((unsigned short)p[0] << 8 | p[1]));
    }
}
static __forceinline const char* get_rdata(const char** ptr, const char* end, int rdlen)
{
    if (!*ptr || *ptr + rdlen > end)
    {
        *ptr = 0;
        return(0);
    }
    else
    {
        const char* rd = *ptr;
        *ptr += rdlen;
        return rd;
    }
}
'''
GU32='''static __forceinline unsigned int get_uint32(const char** ptr, const char* end)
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
'''
CH='''static __forceinline ipc_msg_hdr* create_hdr(unsigned int op, size_t* len, char** data_start, int SeparateReturnSocket, DNSServiceOp* ref)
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
    if (SeparateReturnSocket)
    {
        *(*data_start)++ = 0;
        *(*data_start)++ = 0;
    }
    return hdr;
}
'''
SET='extern "C" void* memset(void*, int, size_t);   // 0x0000000141571240\n#pragma intrinsic(memset)\n'
FDO='void FreeDNSServiceOp(DNSServiceOp* x);   // 0x00000001413B1080\n'
WR='int sub_00000001413B0E20(dnssd_sock_t sd, char* buf, size_t len);   // 0x00000001413B0E20\n#define write_all sub_00000001413B0E20\n'
RD='int sub_00000001413B0ED0(dnssd_sock_t sd, char* buf, int len);   // 0x00000001413B0ED0\n#define read_all sub_00000001413B0ED0\n'
WSA='''extern "C" __declspec(dllimport) int __stdcall WSAGetLastError(void);
char* sub_00000001413B30B0(unsigned int nError);   // 0x00000001413B30B0
#define dnssd_errno WSAGetLastError()
#define dnssd_strerror(X) sub_00000001413B30B0(X)
'''
SOCK='''extern "C" __declspec(dllimport) int __stdcall closesocket(dnssd_sock_t s);
'''
F={}
CREATE=1
F['1413B1E00']=(' closes a connection, or cancels one operation on a shared one.',LOG+OP+HDR+CONV+MEM+FREE+SET+FDO+WR+SOCK+CH+'''
// 0x00000001413B1E00
void DNSServiceRefDeallocate(DNSServiceOp* sdRef)
{
    if (!sdRef)
    {
        syslog(LOG_WARNING, "dnssd_clientstub DNSServiceRefDeallocate called with NULL DNSServiceRef");
        return;
    }

    if (!DNSServiceRefValid(sdRef))
    {
        syslog(LOG_WARNING, "dnssd_clientstub DNSServiceRefDeallocate called with invalid DNSServiceRef %p %08X %08X", sdRef, sdRef->sockfd, sdRef->validator);
        return;
    }

    // If we're in the middle of a DNSServiceProcessResult() invocation for this DNSServiceRef, clear its morebytes flag to break it out of its while loop
    if (sdRef->moreptr) *(sdRef->moreptr) = 0;

    if (sdRef->primary)     // If this is a subordinate DNSServiceOp, just send a 'stop' command
    {
        DNSServiceOp** p = &sdRef->primary->next;
        while (*p && *p != sdRef) p = &(*p)->next;
        if (*p)
        {
            char* ptr;
            size_t len = 0;
            ipc_msg_hdr* hdr = create_hdr(63, &len, &ptr, 0, sdRef);
            if (hdr)
            {
                ConvertHeaderBytes(hdr);
                write_all(sdRef->sockfd, (char*)hdr, sizeof(*hdr));
                free(hdr);
            }
            *p = sdRef->next;
            FreeDNSServiceOp(sdRef);
        }
    }
    else                    // else, make sure to terminate all subordinates as well
    {
        closesocket(sdRef->sockfd);
        while (sdRef)
        {
            DNSServiceOp* p = sdRef;
            sdRef = sdRef->next;
            // When there is an error reading from the daemon e.g., bad version etc., DNSServiceProcessResult can still be running
            if (p->moreptr) *(p->moreptr) = 0;
            FreeDNSServiceOp(p);
        }
    }
}
''')
F['1413B1FB0']=('unpacks a resolved service (full name, host, port and text record) for the caller.',LOG+OPS+CBHS+GS+GU16+'''
typedef void (*DNSServiceResolveReply)(DNSServiceOp* sdRef, unsigned int flags, unsigned int interfaceIndex, int errorCode, const char* fullname,
    const char* hosttarget, unsigned short port, unsigned short txtLen, const unsigned char* txtRecord, void* context);

// 0x00000001413B1FB0
void handle_resolve_response(DNSServiceOp* const sdr, const CallbackHeader* const cbh, const char* data, const char* const end)
{
    char fullname[1009];
    char target[1009];
    unsigned short txtlen;
    union { unsigned short s; unsigned char b[2]; } port;
    unsigned char* txtrecord;

    get_string(&data, end, fullname, 1009);
    get_string(&data, end, target,   1009);
    if (!data || data + 2 > end) goto fail;

    port.b[0] = *data++;
    port.b[1] = *data++;
    txtlen = get_uint16(&data, end);
    txtrecord = (unsigned char*)get_rdata(&data, end, txtlen);

    if (!data) goto fail;
    ((DNSServiceResolveReply)sdr->AppCallback)(sdr, cbh->cb_flags, cbh->cb_interface, cbh->cb_err, fullname, target, port.s, txtlen, txtrecord, sdr->AppContext);
    return;
fail:
    syslog(LOG_WARNING, "dnssd_clientstub handle_resolve_response: error reading result from daemon");
}
''')
F['1413B2580']=('unpacks one address of a host for the caller.',LOG+OPS+CBHS+'''extern "C" void* memset(void*, int, size_t);   // 0x0000000141571240
#pragma intrinsic(memset)
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct sockaddr_in
{
    unsigned short sin_family;              // 0x00
    unsigned short sin_port;                // 0x02
    unsigned int sin_addr;                  // 0x04
    char sin_zero[8];                       // 0x08
};
struct sockaddr_in6
{
    unsigned short sin6_family;             // 0x00
    unsigned short sin6_port;               // 0x02
    unsigned int sin6_flowinfo;             // 0x04
    union { unsigned char Byte[16]; unsigned short Word[8]; } sin6_addr;   // 0x08
    unsigned int sin6_scope_id;             // 0x18
};
'''+GS+GU16+GU32+'''
typedef void (*DNSServiceGetAddrInfoReply)(DNSServiceOp* sdRef, unsigned int flags, unsigned int interfaceIndex, int errorCode, const char* hostname,
    const void* address, unsigned int ttl, void* context);

// 0x00000001413B2580
void handle_addrinfo_response(DNSServiceOp* const sdr, const CallbackHeader* const cbh, const char* data, const char* const end)
{
    char hostname[1009];
    unsigned short rrtype, rrclass, rdlen;
    const char* rdata;
    unsigned int ttl;

    get_string(&data, end, hostname, 1009);
    rrtype  = get_uint16(&data, end);
    rrclass = get_uint16(&data, end);
    rdlen   = get_uint16(&data, end);
    rdata   = get_rdata(&data, end, rdlen);
    ttl     = get_uint32(&data, end);

    // We only generate client callbacks for A and AAAA results (including NXDOMAIN results for those types, if the client has requested those)
    if (!data) syslog(LOG_WARNING, "dnssd_clientstub handle_addrinfo_response: error reading result from daemon");
    else if (rrtype == 1 || rrtype == 28)
    {
        sockaddr_in  sa4;
        sockaddr_in6 sa6;
        const void* const sa = (rrtype == 1) ? (void*)&sa4 : (void*)&sa6;
        if (rrtype == 1)
        {
            memset(&sa4, 0, sizeof(sa4));
            sa4.sin_family = 2;
            if (!cbh->cb_err) memcpy(&sa4.sin_addr, rdata, rdlen);
        }
        else
        {
            memset(&sa6, 0, sizeof(sa6));
            sa6.sin6_family = 23;
            if (!cbh->cb_err)
            {
                memcpy(&sa6.sin6_addr, rdata, rdlen);
                if (sa6.sin6_addr.Byte[0] == 0xfe && (sa6.sin6_addr.Byte[1] & 0xc0) == 0x80) sa6.sin6_scope_id = cbh->cb_interface;
            }
        }
        ((DNSServiceGetAddrInfoReply)sdr->AppCallback)(sdr, cbh->cb_flags, cbh->cb_interface, cbh->cb_err, hostname, sa, ttl, sdr->AppContext);
    }
}
''')
PUT='''extern "C" void* memset(void*, int, size_t);   // 0x0000000141571240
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
'''
F['1413B2170']=('asks the daemon to resolve a service to its host and port.',LOG+OP+HDR+MEM+PUT+CH+'''
int ConnectToServer(DNSServiceOp** ref, unsigned int flags, unsigned int op, ProcessReplyFn ProcessReply, void* AppCallback, void* AppContext);   // 0x00000001413B1140
int deliver_request(ipc_msg_hdr* hdr, DNSServiceOp* sdr);   // 0x00000001413B1610
void DNSServiceRefDeallocate(DNSServiceOp* sdRef);   // 0x00000001413B1E00
void handle_resolve_response(DNSServiceOp* const sdr, const CallbackHeader* const cbh, const char* data, const char* const end);   // 0x00000001413B1FB0
void sub_00000001413903B0();   // 0x00000001413903B0

// The one caller always passes the same flags and the same function, so both are written here.
#define kDNSServiceFlagsForceMulticast 0x400
// 0x00000001413B2170
int DNSServiceResolve(DNSServiceOp** sdRef, unsigned int, unsigned int interfaceIndex, const char* name, const char* regtype, const char* domain, void*, void* context)
{
    const unsigned int flags = kDNSServiceFlagsForceMulticast;
    char* ptr;
    size_t len;
    ipc_msg_hdr* hdr;
    int err;

    if (!name || !regtype || !domain) return -65540;

    err = ConnectToServer(sdRef, flags, 7, handle_resolve_response, (void*)sub_00000001413903B0, context);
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
''')
exec(open('/root/mdns/gen2.py').read())
for v in (sys.argv[1:] or F):
    d,s=F[v]; open(R%v,'w').write(HEAD%(d.strip(),s))
