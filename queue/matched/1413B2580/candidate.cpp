// From mDNSResponder's client library (dnssd_clientstub.c, Copyright Apple Inc., Three-Clause BSD License):
// unpacks one address of a host for the caller.
void sub_00000001413B0D60(void* pUnused, const char* pFormat, ...);   // 0x00000001413B0D60
#define syslog(priority, ...) sub_00000001413B0D60((void*)(priority), __VA_ARGS__)
#define LOG_WARNING 0x1388
struct DNSServiceOp;
struct DNSServiceOp
{
    char p00[0x48];
    void* AppCallback;                      // 0x48
    void* AppContext;                       // 0x50
};
struct CallbackHeader
{
    char ipc_hdr[0x1C];                      // 0x00
    unsigned int cb_flags;                  // 0x1C
    unsigned int cb_interface;              // 0x20
    int cb_err;                             // 0x24
};
extern "C" void* memset(void*, int, size_t);   // 0x0000000141571240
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
// Copies one zero-terminated string out of the message; clears *ptr when it doesn't fit or the message ends first.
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
static __forceinline unsigned short get_uint16(const char** ptr, const char* end)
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
                if (((sa6.sin6_addr.Byte[0] == 0xfe) && ((sa6.sin6_addr.Byte[1] & 0xc0) == 0x80)) != 0) sa6.sin6_scope_id = cbh->cb_interface;
            }
        }
        ((DNSServiceGetAddrInfoReply)sdr->AppCallback)(sdr, cbh->cb_flags, cbh->cb_interface, cbh->cb_err, hostname, sa, ttl, sdr->AppContext);
    }
}
