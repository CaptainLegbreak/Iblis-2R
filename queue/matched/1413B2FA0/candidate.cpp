// dnssd_clientstub.c handle_port_mapping_response: unpacks the NAT port mapping reply (external address, protocol,
// internal and external ports, TTL) and hands it to the client's callback.
#include <stdint.h>

void sub_00000001413B0D60(void* pUnused, const char* pFormat, ...);   // 0x00000001413B0D60
#define syslog sub_00000001413B0D60
#define LOG_WARNING ((void*)0x1388)

typedef uint32_t DNSServiceFlags;
typedef int32_t DNSServiceErrorType;
typedef struct _DNSServiceRef_t* DNSServiceRef;

typedef void (*DNSServiceNATPortMappingReply)(DNSServiceRef sdRef, DNSServiceFlags flags, uint32_t interfaceIndex,
    DNSServiceErrorType errorCode, uint32_t externalAddress, uint32_t protocol, uint16_t internalPort,
    uint16_t externalPort, uint32_t ttl, void* context);

struct CallbackHeader
{
    char ipc_hdr[0x1C];
    DNSServiceFlags cb_flags;               // 0x1C
    uint32_t cb_interface;                  // 0x20
    DNSServiceErrorType cb_err;             // 0x24
};

struct _DNSServiceOp_t
{
    char unk0x00[0x48];
    void* AppCallback;                      // 0x48
    void* AppContext;                       // 0x50
};
typedef struct _DNSServiceOp_t DNSServiceOp;

static __forceinline uint32_t get_uint32(const char** ptr, const char* end)
{
    if (!*ptr || *ptr + sizeof(uint32_t) > end)
    {
        *ptr = NULL;
        return(0);
    }
    else
    {
        uint8_t* p = (uint8_t*)*ptr;
        *ptr += sizeof(uint32_t);
        return((uint32_t)((uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]));
    }
}

// 0x00000001413B2FA0
void handle_port_mapping_response(DNSServiceOp* const sdr, const CallbackHeader* const cbh, const char* data, const char* const end)
{
    union { uint32_t l; uint8_t b[4]; } addr;
    uint8_t protocol;
    union { uint16_t s; uint8_t b[2]; } internalPort;
    union { uint16_t s; uint8_t b[2]; } externalPort;
    uint32_t ttl;

    if (!data || data + 13 > end) goto fail;

    addr.b[0] = *data++;
    addr.b[1] = *data++;
    addr.b[2] = *data++;
    addr.b[3] = *data++;
    protocol          = *data++;
    internalPort.b[0] = *data++;
    internalPort.b[1] = *data++;
    externalPort.b[0] = *data++;
    externalPort.b[1] = *data++;
    ttl               = get_uint32(&data, end);
    if (!data) goto fail;

    ((DNSServiceNATPortMappingReply)sdr->AppCallback)((DNSServiceRef)sdr, cbh->cb_flags, cbh->cb_interface, cbh->cb_err, addr.l, protocol, internalPort.s, externalPort.s, ttl, sdr->AppContext);
    return;

fail:
    syslog(LOG_WARNING, "dnssd_clientstub handle_port_mapping_response: error reading result from daemon");
}
