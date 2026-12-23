// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1413A0190() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_1413A0190(const Text_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_1413A0190()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};

// The value that a setting starts with.
struct Value_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_1413A0190() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Value_1413A0190(const Value_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Value_1413A0190()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};
struct ConfigVar_1413A0190;
struct Registry_1413A0190
{
    void sub_0000000141321270(const Text_1413A0190& tName, const Text_1413A0190& tDescription, Value_1413A0190 tDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141321270
    void sub_0000000141320630(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned int nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141320630
    void sub_0000000141320DA0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, double fDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141320DA0
    void sub_0000000141321040(const Text_1413A0190& tName, const Text_1413A0190& tDescription, bool bDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141321040
    void sub_000000014131FBD0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x000000014131FBD0
    void sub_00000001413214B0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x00000001413214B0
};
void* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs the others pass a pointer that it does not read
struct State_1413A0190;
// A setting that is looked up by name.
struct ConfigVar_1413A0190
{
    State_1413A0190* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, Value_1413A0190 tDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141321270(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const unsigned int& nDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141320630(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const double& fDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141320DA0(tName, tDescription, fDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const bool& bDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141321040(tName, tDescription, bDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const unsigned long long& nDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_000000014131FBD0(tName, tDescription, nDefault, nFlags, this);
    }
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
template <class T>
struct Atomic
{
    T volatile tValue;
    __forceinline operator T() const { return tValue; }
};
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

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
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_Log
{
    void* aData[0x11];

    Writer_Log();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_Log
{
    Category_Log** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_Log tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_Log(Category_Log*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_Log();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
__forceinline int MinLevel_Log()
{
    Category_Log* pCategory = (*(Category_Log**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && (*(Atomic<long long>*)&g_0000000141EBD620))
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
__forceinline bool IsLogged_Log(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_Log() <= nLevel && sub_0000000141329A30(nLevel);
}

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_Log if (IsLogged_Log(4)) *LogMessage_Log((*(Category_Log**)g_0000000141EBD570), 4, "", 0).Stream()

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const Text_1413A0190& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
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

struct OutStream_1410E7FB0;
OutStream_1410E7FB0* sub_00000001410E7FB0(OutStream_1410E7FB0* pStream, unsigned long long nValue);   // 0x00000001410E7FB0
inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, int nValue)
{
    return (sub_0000000140326C60_Stream&)*sub_00000001410E7FB0((OutStream_1410E7FB0*)&tStream, nValue);
}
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

int ConnectToServer(DNSServiceOp** ref, unsigned int flags, unsigned int op, ProcessReplyFn ProcessReply, void* AppCallback, void* AppContext);   // 0x00000001413B1140
int deliver_request(ipc_msg_hdr* hdr, DNSServiceOp* sdr);   // 0x00000001413B1610
void DNSServiceRefDeallocate(DNSServiceOp* sdRef);   // 0x00000001413B1E00
// iblis: differs its definition takes the operation itself

static __forceinline void put_uint16(unsigned short s, char** ptr)
{
    (*ptr)[0] = (char)((s >> 8) & 0xFF);
    (*ptr)[1] = (char)((s     ) & 0xFF);
    *ptr += 2;
}
void handle_addrinfo_response(DNSServiceOp* const sdr, const CallbackHeader* const cbh, const char* data, const char* const end);   // 0x00000001413B2580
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

    Operation(DNSServiceOp* pService);   // 0x000000014138E510
};
extern const char g_00000001417187A8[];   // 0x00000001417187A8
struct OperationCounts : Counts
{
    __forceinline OperationCounts() { pVtbl = g_00000001417187A8; }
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
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
extern void* g_0000000141810DC0[];   // 0x0000000141810DC0
// The protobuf messages a service's text record holds (rpc_local/v1/upnp.proto).
struct UPNPAttribute
{
    char a00[0x38];
    ProtoString_1413B9650* key_;            // 0x38
    ProtoString_1413B9650* value_;          // 0x40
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
struct Object_1414272A0
{
    ~Object_1414272A0();   // 0x0000000141427300
    // iblis: differs called on an object whose class is known, so not through its table
};
struct UPNPService
{
    void** pVtbl;                           // 0x00
    union { Text_1413A0190 _unknown_fields_; };   // 0x08  freed by the destructor below
    unsigned int _has_bits_[1];             // 0x30
    int _cached_size_;                      // 0x34
    ProtoString_1413B9650* name_;           // 0x38
    RepeatedPtrField attributes_;           // 0x40
    int type_;                              // 0x58

    __forceinline UPNPService() : pVtbl(g_0000000141810DC0), _unknown_fields_()
    {
        sub_0000000140713320();
        _has_bits_[0] = 0;
        _cached_size_ = 0;
        name_ = g_0000000141DEAF58;
        type_ = 0;
    }
    __forceinline ~UPNPService() { ((Object_1414272A0*)this)->~Object_1414272A0(); }
};
struct Map_140095090;
struct String_140CA9E50;
struct String_140095090;
String_140095090* sub_0000000140095090(Map_140095090* pMap, const String_140CA9E50* pKey);   // 0x0000000140095090
struct Table_141339170;
void sub_0000000141339170(Table_141339170* pThis);   // 0x0000000141339170
bool sub_0000000140A7DEB0(void* pObject, int nIndex, void* pArg);   // 0x0000000140A7DEB0
struct Event_14138FA90;
struct Owner_14138FA90;
void sub_000000014138FA90(void* p1, void* p2, void* p3, int nArg, void* p5, const Event_14138FA90* pEvent, void* p7, Owner_14138FA90* pOwner);   // 0x000000014138FA90

// A service that was found and is being looked into.
struct FoundService
{
    int nType;                              // 0x00
    String_140035890 tName;                 // 0x08
    char a30[0x58 - 0x30];
    char aAttributes[0xA0 - 0x58];          // 0x58
    const char* szHost;                     // 0xA0
    char aA8[0xE0 - 0xA8];
    SharedOperation tQuery;                 // 0xE0

    void sub_000000014138FBB0(unsigned short nLength, void* pData);
    __forceinline void Parse(unsigned short nLength, void* pData)
    {
        UPNPService tService;
        if (sub_0000000140A7DEB0(pData, nLength, &tService))
        {
            sub_0000000141339170((Table_141339170*)aAttributes);
            tName.assign(((Text_1413A0190*)tService.name_)->pData, ((Text_1413A0190*)tService.name_)->nSize);
            nType = tService.type_;
            for (UPNPAttribute* pAttribute : tService.attributes_)
            {
                const Text_1413A0190& tValue = *(const Text_1413A0190*)pAttribute->value_;
                ((String_140035890*)sub_0000000140095090((Map_140095090*)aAttributes, (const String_140CA9E50*)pAttribute->key_))->assign(tValue.pData, tValue.nSize);
            }
        }
    }
};

// The service's text record came in: reads its type, name and attributes from it, then asks for the host's address.
// 0x000000014138FBB0
void FoundService::sub_000000014138FBB0(unsigned short nLength, void* pData)
{
    Parse(nLength, pData);
    DNSServiceOp* pService = nullptr;
    const int nError = DNSServiceGetAddrInfo(&pService, 0, 0, 1, szHost, (void*)sub_000000014138FA90, this);
    if (nError)
    {
        LOG_ERROR_Log << "DNSServiceGetAddrInfo failed: " << nError;
        return;
    }
    tQuery.Make(pService);
}
