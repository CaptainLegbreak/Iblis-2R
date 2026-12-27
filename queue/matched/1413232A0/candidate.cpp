// The Debug build's source for this function (Iblis-2R-Debug 0x14533A6F0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <winsock2.h>
#include <errno.h>
#include <stdlib.h>
#include <windows.h>
#include <ws2tcpip.h>
#include <stdio.h>
namespace dbg_14533D3E0 {
extern "C" __declspec(dllimport) int __stdcall htonl(int);
struct Object_14533D3E0;
struct Object_14533D3E0
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    int n08;                            // 0x08
    int n0C;                            // 0x0C
    char _unk0x10[0x8];
    int n18;                            // 0x18
};

static __forceinline void sub_000000014533D3E0(Object_14533D3E0* pArg1)
{
    pArg1->n00 = htonl(pArg1->n00);
    pArg1->n04 = htonl(pArg1->n04);
    pArg1->n08 = htonl(pArg1->n08);
    pArg1->n0C = htonl(pArg1->n0C);
    pArg1->n18 = htonl(pArg1->n18);
}

}
#define WIN32_LEAN_AND_MEAN 1
#define _WINSOCK_DEPRECATED_NO_WARNINGS 1
#define _CRT_SECURE_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS

typedef UINT16 uint16_t;
typedef UINT32 uint32_t;
typedef INT32 int32_t;
typedef struct _DNSServiceRef_t *DNSServiceRef;
typedef struct _DNSRecordRef_t *DNSRecordRef;
struct sockaddr;
enum
{
    kDNSServiceErr_NoError = 0,
    kDNSServiceErr_Unknown = -65537,
    kDNSServiceErr_NoSuchName = -65538,
    kDNSServiceErr_NoMemory = -65539,
    kDNSServiceErr_BadParam = -65540,
    kDNSServiceErr_BadReference = -65541,
    kDNSServiceErr_BadState = -65542,
    kDNSServiceErr_BadFlags = -65543,
    kDNSServiceErr_Unsupported = -65544,
    kDNSServiceErr_NotInitialized = -65545,
    kDNSServiceErr_AlreadyRegistered = -65547,
    kDNSServiceErr_NameConflict = -65548,
    kDNSServiceErr_Invalid = -65549,
    kDNSServiceErr_Firewall = -65550,
    kDNSServiceErr_Incompatible = -65551,
    kDNSServiceErr_BadInterfaceIndex = -65552,
    kDNSServiceErr_Refused = -65553,
    kDNSServiceErr_NoSuchRecord = -65554,
    kDNSServiceErr_NoAuth = -65555,
    kDNSServiceErr_NoSuchKey = -65556,
    kDNSServiceErr_NATTraversal = -65557,
    kDNSServiceErr_DoubleNAT = -65558,
    kDNSServiceErr_BadTime = -65559,
    kDNSServiceErr_BadSig = -65560,
    kDNSServiceErr_BadKey = -65561,
    kDNSServiceErr_Transient = -65562,
    kDNSServiceErr_ServiceNotRunning = -65563,
    kDNSServiceErr_NATPortMappingUnsupported = -65564,
    kDNSServiceErr_NATPortMappingDisabled = -65565,
    kDNSServiceErr_NoRouter = -65566,
    kDNSServiceErr_PollingMode = -65567,
    kDNSServiceErr_Timeout = -65568
};
typedef uint32_t DNSServiceFlags;
typedef int32_t DNSServiceErrorType;
typedef void (__stdcall *DNSServiceRegisterRecordReply)
(
    DNSServiceRef sdRef,
    DNSRecordRef RecordRef,
    DNSServiceFlags flags,
    DNSServiceErrorType errorCode,
    void *context
);
char *sub_0000000141324D40(int inErrorCode);   // 0x0000000141324D40
// iblis: differs the debug build's source gives it this prototype
typedef enum
{
    request_op_none = 0,
    connection_request = 1,
    reg_record_request,
    remove_record_request,
    enumeration_request,
    reg_service_request,
    browse_request,
    resolve_request,
    query_request,
    reconfirm_record_request,
    add_record_request,
    update_record_request,
    setdomain_request,
    getproperty_request,
    port_mapping_request,
    addrinfo_request,
    send_bpf,
    release_request,
    cancel_request = 63
} request_op_t;
#pragma pack(push,4)
typedef union
{
    void *context;
    uint32_t u32[2];
} client_context_t;
typedef struct
{
    uint32_t version;
    uint32_t datalen;
    uint32_t ipc_flags;
    uint32_t op;
    client_context_t client_context;
    uint32_t reg_index;
} ipc_msg_hdr;
#pragma pack(pop)
static __forceinline void ConvertHeaderBytes(ipc_msg_hdr * a0) { dbg_14533D3E0::sub_000000014533D3E0((dbg_14533D3E0::Object_14533D3E0*)a0); }
typedef UINT16 uint16_t;
typedef INT32 int32_t;
typedef UINT32 uint32_t;
void sub_00000001413229F0( int priority, const char * message, ...);   // 0x00000001413229F0
// iblis: differs the debug build's source gives it this prototype
typedef struct
{
    ipc_msg_hdr ipc_hdr;
    DNSServiceFlags cb_flags;
    uint32_t cb_interface;
    DNSServiceErrorType cb_err;
} CallbackHeader;
typedef struct _DNSServiceRef_t DNSServiceOp;
typedef struct _DNSRecordRef_t DNSRecord;
typedef void (*ProcessReplyFn)(DNSServiceOp *const sdr, const CallbackHeader *const cbh, const char *msg, const char *const end);
struct _DNSServiceRef_t
{
    DNSServiceOp *next;
    DNSServiceOp *primary;
    SOCKET sockfd;
    SOCKET validator;
    client_context_t uid;
    uint32_t op;
    uint32_t max_index;
    uint32_t logcounter;
    int *moreptr;
    ProcessReplyFn ProcessReply;
    void *AppCallback;
    void *AppContext;
    DNSRecord *rec;
    void *kacontext;
};
struct _DNSRecordRef_t
{
    DNSRecord *recnext;
    void *AppContext;
    DNSServiceRegisterRecordReply AppCallback;
    DNSRecordRef recref;
    uint32_t record_index;
    client_context_t uid;
    DNSServiceOp *sdr;
};
int sub_0000000141322AB0(SOCKET sd, char *buf, size_t len);   // 0x0000000141322AB0
// iblis: differs the debug build's source gives it this prototype
int sub_0000000141322B60(SOCKET sd, char *buf, int len);   // 0x0000000141322B60
// iblis: differs the debug build's source gives it this prototype
int sub_0000000141322C60(SOCKET sock);   // 0x0000000141322C60
// iblis: differs the debug build's source gives it this prototype
void free(void*);   // 0x00000001414E8158
// iblis: differs the debug build's source gives it this prototype

// 0x00000001413232A0
DNSServiceErrorType sub_00000001413232A0(ipc_msg_hdr *hdr, DNSServiceOp *sdr) {
    uint32_t datalen = hdr->datalen;
    char *const data = (char *)hdr + sizeof(ipc_msg_hdr);
    SOCKET listenfd = (SOCKET)(~0), errsd = (SOCKET)(~0);
    DNSServiceErrorType err = kDNSServiceErr_Unknown;
    int MakeSeparateReturnSocket = 0;
    if (sdr->primary ||
        hdr->op == reg_record_request || hdr->op == add_record_request || hdr->op == update_record_request || hdr->op == remove_record_request)
        MakeSeparateReturnSocket = 1;
    if (!((((sdr)->sockfd) != (SOCKET)(~0)) && (((sdr)->sockfd ^ (sdr)->validator) == 0x12345678)))
    {
        sub_00000001413229F0(5000, "dnssd_clientstub deliver_request: invalid DNSServiceRef %p %08X %08X", sdr, sdr->sockfd, sdr->validator);
        return kDNSServiceErr_BadReference;
    }
    if (!hdr) { sub_00000001413229F0(5000, "dnssd_clientstub deliver_request: !hdr"); return kDNSServiceErr_Unknown; }
    if (MakeSeparateReturnSocket)
    {
        {
            union { uint16_t s; u_char b[2]; } port;
            struct sockaddr_in caddr;
            int len = (int) sizeof(caddr);
            listenfd = socket(2, 1, 0);
            if (!((listenfd) != (SOCKET)(~0))) do { sub_00000001413229F0(5000, "dnssd_clientstub deliver_request: %s failed %d (%s)", ("TCP socket"), WSAGetLastError(), sub_0000000141324D40(WSAGetLastError())); goto cleanup; } while(0);
            caddr.sin_family = 2;
            caddr.sin_port = 0;
            caddr.sin_addr.S_un.S_addr = inet_addr("127.0.0.1");
            if (bind(listenfd, (struct sockaddr*) &caddr, sizeof(caddr)) < 0) do { sub_00000001413229F0(5000, "dnssd_clientstub deliver_request: %s failed %d (%s)", ("TCP bind"), WSAGetLastError(), sub_0000000141324D40(WSAGetLastError())); goto cleanup; } while(0);
            if (getsockname(listenfd, (struct sockaddr*) &caddr, &len) < 0) do { sub_00000001413229F0(5000, "dnssd_clientstub deliver_request: %s failed %d (%s)", ("TCP getsockname"), WSAGetLastError(), sub_0000000141324D40(WSAGetLastError())); goto cleanup; } while(0);
            if (listen(listenfd, 1) < 0) do { sub_00000001413229F0(5000, "dnssd_clientstub deliver_request: %s failed %d (%s)", ("TCP listen"), WSAGetLastError(), sub_0000000141324D40(WSAGetLastError())); goto cleanup; } while(0);
            port.s = caddr.sin_port;
            data[0] = port.b[0];
            data[1] = port.b[1];
        }
    }
    ConvertHeaderBytes(hdr);
    if (sub_0000000141322AB0(sdr->sockfd, (char *)hdr, datalen + sizeof(ipc_msg_hdr)) < 0)
    {
        sub_00000001413229F0(1000, "dnssd_clientstub deliver_request ERROR: write_all(%d, %lu bytes) failed",
               sdr->sockfd, (unsigned long)(datalen + sizeof(ipc_msg_hdr)));
        goto cleanup;
    }
    if (!MakeSeparateReturnSocket) errsd = sdr->sockfd;
    if (MakeSeparateReturnSocket || sdr->op == send_bpf)
    {
        struct sockaddr_in daddr;
        int len = sizeof(daddr);
        if ((err = sub_0000000141322C60(listenfd)) != kDNSServiceErr_NoError) goto cleanup;
        errsd = accept(listenfd, (struct sockaddr *)&daddr, &len);
        if (!((errsd) != (SOCKET)(~0))) do { sub_00000001413229F0(5000, "dnssd_clientstub deliver_request: %s failed %d (%s)", ("accept"), WSAGetLastError(), sub_0000000141324D40(WSAGetLastError())); goto cleanup; } while(0);
        closesocket(listenfd);
        listenfd = (SOCKET)(~0);
    }
    if (sdr->op == send_bpf)
        err = kDNSServiceErr_NoError;
    else if ((err = sub_0000000141322C60(errsd)) == kDNSServiceErr_NoError)
    {
        if (sub_0000000141322B60(errsd, (char*)&err, (int)sizeof(err)) < 0)
            err = kDNSServiceErr_ServiceNotRunning;
        else
            err = ntohl(err);
    }
cleanup:
    if (MakeSeparateReturnSocket)
    {
        if (((listenfd) != (SOCKET)(~0))) closesocket(listenfd);
        if (((errsd) != (SOCKET)(~0))) closesocket(errsd);
    }
    free(hdr);
    return err;
}
