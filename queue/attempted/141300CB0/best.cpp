// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141311330() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141311330(const Text_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_141311330()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};

// The value that a setting starts with.
struct Value_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_141311330() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Value_141311330(const Value_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Value_141311330()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};
struct ConfigVar_141311330;
struct Registry_141311330
{
    void sub_000000014129ACC0(const Text_141311330& tName, const Text_141311330& tDescription, Value_141311330 tDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129ACC0
    void sub_000000014129A080(const Text_141311330& tName, const Text_141311330& tDescription, unsigned int nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129A080
    void sub_000000014129A7F0(const Text_141311330& tName, const Text_141311330& tDescription, double fDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129A7F0
    void sub_000000014129AA90(const Text_141311330& tName, const Text_141311330& tDescription, bool bDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129AA90
    void sub_0000000141299620(const Text_141311330& tName, const Text_141311330& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x0000000141299620
    void sub_000000014129AF00(const Text_141311330& tName, const Text_141311330& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129AF00
};
void* sub_00000001412959D0();   // 0x00000001412959D0
// iblis: differs the others pass a pointer that it does not read
struct State_141311330;
// A setting that is looked up by name.
struct ConfigVar_141311330
{
    State_141311330* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_141311330(const Text_141311330& tName, Value_141311330 tDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129ACC0(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const unsigned int& nDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129A080(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const double& fDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129A7F0(tName, tDescription, fDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const bool& bDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129AA90(tName, tDescription, bDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const unsigned long long& nDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_0000000141299620(tName, tDescription, nDefault, nFlags, this);
    }
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
template <class T>
struct Atomic
{
    T volatile tValue;
    __forceinline operator T() const { return tValue; }
};
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)
struct Sink_Log
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_Log
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_Log* pSink;                 // 0x28
};
extern char g_0000000141DCE1A0[];   // 0x0000000141DCE1A0
bool sub_00000001412A3530();   // 0x00000001412A3530
bool sub_00000001412A3480(int nLevel);   // 0x00000001412A3480

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct Writer_Log
{
    void* aData[0x11];

    Writer_Log();   // 0x0000000140C04AF0
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_Log
{
    Category_Log** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_1400357E0 tCategory;             // 0x10
    String_1400357E0 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_Log tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_Log(Category_Log*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_Log();   // 0x00000001412A4F20
    __forceinline sub_00000001402DD770_Stream* Stream() { return (sub_00000001402DD770_Stream*)&tWriter; }
};
__forceinline int MinLevel_Log()
{
    Category_Log* pCategory = (*(Category_Log**)g_0000000141DCE1A0);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && (*(Atomic<long long>*)&g_0000000141DCE268))
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
__forceinline bool IsLogged_Log(int nLevel)
{
    return sub_00000001412A3530() && MinLevel_Log() <= nLevel && sub_00000001412A3480(nLevel);
}

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const StringView& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const char (&szText)[N])
{
    return *sub_00000001402DD770(&tStream, szText, N - 1);
}
#define LOG_ERROR_Log if (IsLogged_Log(4)) *LogMessage_Log((*(Category_Log**)g_0000000141DCE1A0), 4, "", 0).Stream()

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const Text_141311330& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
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

struct OutStream_141063CE0;
OutStream_141063CE0* sub_0000000141063CE0(OutStream_141063CE0* pStream, unsigned long long nValue);   // 0x0000000141063CE0
inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, int nValue)
{
    return (sub_00000001402DD770_Stream&)*sub_0000000141063CE0((OutStream_141063CE0*)&tStream, nValue);
}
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
extern "C" void* __cdecl malloc(size_t nSize);   // 0x00000001414F7728
// iblis: differs the runtime's malloc, declared as its header does
extern "C" void* memset(void*, int, size_t);   // 0x00000001414E2C00
extern "C" char* strcpy(char*, const char*);
#pragma intrinsic(strcpy)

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
static __forceinline ipc_msg_hdr* create_hdr(unsigned int op, size_t* len, char** data_start, int SeparateReturnSocket, DNSServiceOp* const& ref)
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
    hdr->version        = VERSION;
    hdr->datalen        = datalen;
    *data_start = msg + sizeof(ipc_msg_hdr);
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

int ConnectToServer(DNSServiceOp** ref, unsigned int flags, unsigned int op, ProcessReplyFn ProcessReply, void* AppCallback, void* AppContext);   // 0x0000000141322DD0
int deliver_request(ipc_msg_hdr* hdr, DNSServiceOp* sdr);   // 0x00000001413232A0
void DNSServiceRefDeallocate(DNSServiceOp* sdRef);   // 0x0000000141323A90
// iblis: differs its definition takes the operation itself

static __forceinline void put_uint16(unsigned short s, char** ptr)
{
    (*ptr)[0] = (char)((s >> 8) & 0xFF);
    (*ptr)[1] = (char)((s     ) & 0xFF);
    *ptr += 2;
}
void handle_addrinfo_response(DNSServiceOp* const sdr, const CallbackHeader* const cbh, const char* data, const char* const end);   // 0x0000000141324210
static __forceinline int DNSServiceGetAddrInfo(DNSServiceOp** sdRef, unsigned int flags, unsigned int interfaceIndex, unsigned int protocol, const char* hostname, void* callBack, void* context)
{
    char* ptr;
    size_t len;
    ipc_msg_hdr* hdr;
    // non-original: the library writes *sdRef alone; the link saw that no other call changes it and kept it in a register.
    // This copy, the only one whose address is passed on, lets our compiler do the same.
    DNSServiceOp* pNew = 0;
    if (!hostname) return -65540;
    int err = ConnectToServer(&pNew, flags, 15, handle_addrinfo_response, callBack, context);
    if (err) return err;    // On error ConnectToServer leaves *sdRef set to NULL
    *sdRef = pNew;

    // Calculate total message length
    len = sizeof(flags);
    len += sizeof(interfaceIndex);
    len += sizeof(protocol);
    len += strlen(hostname) + 1;

    hdr = create_hdr(15, &len, &ptr, (*sdRef)->primary ? 1 : 0, *sdRef);
    if (!hdr)
    {
        DNSServiceRefDeallocate(*sdRef);
        *sdRef = 0;
        return -65539;
    }

    put_uint32(flags, &ptr);
    put_uint32(interfaceIndex, &ptr);
    put_uint32(protocol, &ptr);
    put_string(hostname, &ptr);

    err = deliver_request(hdr, *sdRef);     // Will free hdr for us
    if (err)
    {
        DNSServiceRefDeallocate(*sdRef);
        *sdRef = 0;
        pNew = 0;
    }
    return err;
}
// An answer that the name service is still working on.
struct Operation
{
    char aUnk00[0xD0];

    Operation(DNSServiceOp* pService);   // 0x00000001412FF610
};
extern const char g_000000014162C020[];   // 0x000000014162C020
struct OperationCounts : Counts
{
    __forceinline OperationCounts() { pVtbl = g_000000014162C020; }
};
struct OperationHolder : OperationCounts
{
    union { Operation tObject; };           // 0x10

    __forceinline OperationHolder(DNSServiceOp* pService) : tObject(pService) {}
    ~OperationHolder();
};
struct SharedOperation
{
    Operation* pObject;                     // 0x00
    Counts* pCounts;                        // 0x08

    __forceinline SharedOperation() : pObject(nullptr), pCounts(nullptr) {}
    __forceinline void Make(DNSServiceOp* const& pService)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(OperationHolder), 16);
        OperationHolder* const pHolder = pMemory ? new (pMemory) OperationHolder(pService) : nullptr;
        Counts* const pOld = pCounts;
        pObject = &pHolder->tObject;
        pCounts = pHolder;
        if (pOld)
            pOld->Release();
    }
};
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
ProtoString_14132B2C0* sub_00000001406A3620();   // 0x00000001406A3620
extern void* g_0000000141723F00[];   // 0x0000000141723F00
// The protobuf messages a service's text record holds (rpc_local/v1/upnp.proto).
struct UPNPAttribute
{
    char a00[0x38];
    ProtoString_14132B2C0* key_;            // 0x38
    ProtoString_14132B2C0* value_;          // 0x40
};
struct RepeatedPtrField
{
    UPNPAttribute** elements_;              // 0x00
    int current_size_;                      // 0x08
    int allocated_size_;                    // 0x0C
    int total_size_;                        // 0x10

    __forceinline RepeatedPtrField() : elements_(nullptr), current_size_(0), allocated_size_(0), total_size_(0) {}
    __forceinline UPNPAttribute** begin() const { return elements_; }
    __forceinline UPNPAttribute** end() const { return elements_ + current_size_; }
};
struct Object_141398470
{
    ~Object_141398470();   // 0x00000001413984D0
    // iblis: differs called on an object whose class is known, so not through its table
};
struct UPNPService
{
    void** pVtbl;                           // 0x00
    union { Text_141311330 _unknown_fields_; };   // 0x08  freed by the destructor below
    unsigned int _has_bits_[1];             // 0x30
    int _cached_size_;                      // 0x34
    ProtoString_14132B2C0* name_;           // 0x38
    RepeatedPtrField attributes_;           // 0x40
    int type_;                              // 0x58

    __forceinline UPNPService() : pVtbl(g_0000000141723F00), _unknown_fields_()
    {
        sub_00000001406A3620();
        _has_bits_[0] = 0;
        _cached_size_ = 0;
        name_ = g_0000000141CFBD30;
        type_ = 0;
    }
    __forceinline ~UPNPService() { ((Object_141398470*)this)->~Object_141398470(); }
};
struct Map_1400844F0;
struct String_140C2E2D0;
struct String_1400844F0;
String_1400844F0* sub_00000001400844F0(Map_1400844F0* pMap, const String_140C2E2D0* pKey);   // 0x00000001400844F0
struct Table_1412B26C0;
void sub_00000001412B26C0(Table_1412B26C0* pThis);   // 0x00000001412B26C0
bool sub_0000000140A04120(void* pObject, int nIndex, void* pArg);   // 0x0000000140A04120
struct Event_141300B90;
struct Owner_141300B90;
void sub_0000000141300B90(void* p1, void* p2, void* p3, int nArg, void* p5, const Event_141300B90* pEvent, void* p7, Owner_141300B90* pOwner);   // 0x0000000141300B90

// A service that was found and is being looked into.
struct FoundService
{
    int nType;                              // 0x00
    String_1400357E0 tName;                 // 0x08
    char a30[0x58 - 0x30];
    char aAttributes[0xA0 - 0x58];          // 0x58
    const char* szHost;                     // 0xA0
    char aA8[0xE0 - 0xA8];
    SharedOperation tQuery;                 // 0xE0

    void sub_0000000141300CB0(unsigned short nLength, void* pData);
    __forceinline void Parse(unsigned short nLength, void* pData)
    {
        UPNPService tService;
        if (sub_0000000140A04120(pData, nLength, &tService))
        {
            sub_00000001412B26C0((Table_1412B26C0*)aAttributes);
            tName.assign(((Text_141311330*)tService.name_)->pData, ((Text_141311330*)tService.name_)->nSize);
            nType = tService.type_;
            for (UPNPAttribute* pAttribute : tService.attributes_)
            {
                const Text_141311330& tValue = *(const Text_141311330*)pAttribute->value_;
                ((String_1400357E0*)sub_00000001400844F0((Map_1400844F0*)aAttributes, (const String_140C2E2D0*)pAttribute->key_))->assign(tValue.pData, tValue.nSize);
            }
        }
    }
};

// The service's text record came in: reads its type, name and attributes from it, then asks for the host's address.
// 0x0000000141300CB0
void FoundService::sub_0000000141300CB0(unsigned short nLength, void* pData)
{
    Parse(nLength, pData);
    DNSServiceOp* pService = nullptr;
    const int nError = DNSServiceGetAddrInfo(&pService, 0, 0, 1, szHost, (void*)sub_0000000141300B90, this);
    if (nError)
    {
        LOG_ERROR_Log << "DNSServiceGetAddrInfo failed: " << nError;
        return;
    }
    tQuery.Make(pService);
}
