#include <atomic>
#include <new>
void sub_00000001413229F0(void* pUnused, const char* pFormat, ...);   // 0x00000001413229F0
#define syslog(priority, ...) sub_00000001413229F0((void*)(priority), __VA_ARGS__)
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
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct CountsVirtual
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
};
// Counts the owners of a shared object.
struct Counts
{
    const void* pVtbl;                      // 0x00
    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C

    __forceinline Counts() : nUses(1), nWeaks(1) {}
    __forceinline void Release()
    {
        if (nUses.fetch_add(-1) == 1)
        {
            ((CountsVirtual*)this)->Destroy();
            if (nWeaks.fetch_add(-1) + -1 == 0)
                ((CountsVirtual*)this)->DeleteThis();
        }
    }
};
extern const char g_0000000141715620[];   // 0x0000000141715620
extern const char g_00000001416684A0[];   // 0x00000001416684A0
extern const char g_0000000141645AF8[];   // 0x0000000141645AF8

// The socket that an operation's answers come in on.
static __forceinline int DNSServiceRefSockFD(DNSServiceOp* sdRef)
{
    if (!sdRef) { syslog(LOG_WARNING, "dnssd_clientstub DNSServiceRefSockFD called with NULL DNSServiceRef"); return (int)dnssd_InvalidSocket; }

    if (!DNSServiceRefValid(sdRef))
    {
        syslog(LOG_WARNING, "dnssd_clientstub DNSServiceRefSockFD called with invalid DNSServiceRef %p %08X %08X",
            sdRef, sdRef->sockfd, sdRef->validator);
        return (int)dnssd_InvalidSocket;
    }

    if (sdRef->primary)
    {
        syslog(LOG_WARNING, "dnssd_clientstub DNSServiceRefSockFD undefined for kDNSServiceFlagsShareConnection subordinate DNSServiceRef %p", sdRef);
        return (int)dnssd_InvalidSocket;
    }

    return (int)sdRef->sockfd;
}

class OwnerBase_1412B9930
{
public:
    OwnerBase_1412B9930();   // 0x00000001412BAB50

    char aUnknown00[0xA0];
};
struct Shared_1412B9930
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    int nRefs;                              // 0x18
    bool b1C;                               // 0x1C

    __forceinline Shared_1412B9930() : p08(nullptr) { pVtbl = g_00000001416684A0; p10 = nullptr; nRefs = 0; b1C = false; }
};
struct SharedRef
{
    Shared_1412B9930* p;

    __forceinline SharedRef() : p(nullptr) {}
};
struct Owner_1412B9930 : OwnerBase_1412B9930
{
    Shared_1412B9930* pShared;              // 0xA0

    __forceinline Owner_1412B9930()
    {
        IAllocator* pAllocator = g_pAllocator;
        pShared = nullptr;
        if (!pAllocator)
        {
            pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
            g_DefaultAllocator.pVtbl = g_000000014169B820;
            g_pAllocator = pAllocator;
        }
        void* pMemory = pAllocator->Allocate(sizeof(Shared_1412B9930), 16);
        pShared = pMemory ? new (pMemory) Shared_1412B9930() : nullptr;
        ++pShared->nRefs;
    }
};
struct Connection_1407AC370
{
    char aUnk00[0x300];

    Connection_1407AC370(unsigned long long hNewSocket, void* pFirst, void* pSecond);   // 0x00000001407AC370
};
struct ConnectionCounts : Counts
{
    __forceinline ConnectionCounts() { pVtbl = g_0000000141645AF8; }
};
struct ConnectionHolder : ConnectionCounts
{
    union { Connection_1407AC370 tObject; };   // 0x10

    __forceinline ConnectionHolder(unsigned long long nSocket, void* pFirst, void* pSecond) : tObject(nSocket, pFirst, pSecond) {}
    ~ConnectionHolder();
};
struct SharedConnection
{
    Connection_1407AC370* pObject;          // 0x00
    Counts* pCounts;                        // 0x08

    __forceinline SharedConnection() : pObject(nullptr), pCounts(nullptr) {}
    __forceinline void Make(unsigned long long nSocket, void* pFirst, void* pSecond)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(ConnectionHolder), 16);
        ConnectionHolder* const pHolder = pMemory ? new (pMemory) ConnectionHolder(nSocket, pFirst, pSecond) : nullptr;
        Counts* const pOld = pCounts;
        pObject = &pHolder->tObject;
        pCounts = pHolder;
        if (pOld)
            pOld->Release();
    }
};
// An answer that the name service is still working on.
struct Operation
{
    const void* pVtbl;                      // 0x00
    DNSServiceOp* pService;                 // 0x08
    Owner_1412B9930 tLoop;                  // 0x10
    char aB8[0x08];                         // 0xB8
    SharedConnection tConnection;           // 0xC0

    Operation(DNSServiceOp* pTheService);
};

// 0x00000001412FF610
Operation::Operation(DNSServiceOp* pTheService)
    : pVtbl(g_0000000141715620), pService(pTheService)
{
    Shared_1412B9930* const pLoop = tLoop.pShared;
    const unsigned long long nSocket = DNSServiceRefSockFD(pTheService);
    tConnection.Make(nSocket, this, pLoop);
}
