// From mDNSResponder's client library (dnssd_clientstub.c, Copyright Apple Inc., Three-Clause BSD License):
// unpacks a resolved service (full name, host, port and text record) for the caller.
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
