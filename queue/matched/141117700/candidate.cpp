struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(noreturn) void __cdecl abort();

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
struct String_1400357E0
{
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
void sub_00000001409F2240();   // 0x00000001409F2240

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

extern void* g_0000000141E36928;   // 0x0000000141E36928
extern int g_0000000141CFBD50;   // 0x0000000141CFBD50

struct ProtobufMutex_ProtoMerge
{
    CRITICAL_SECTION* pInternal;

    void Lock()
    {
        EnterCriticalSection(pInternal);
    }

    void Unlock()
    {
        LeaveCriticalSection(pInternal);
    }
};

struct ProtobufMutexLock_ProtoMerge
{
    ProtobufMutex_ProtoMerge* pMutex;

    explicit ProtobufMutexLock_ProtoMerge(ProtobufMutex_ProtoMerge* pMutex_)
        : pMutex(pMutex_)
    {
        pMutex->Lock();
    }

    ~ProtobufMutexLock_ProtoMerge()
    {
        pMutex->Unlock();
    }
};

struct ProtoString_ProtoMerge
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    ProtoString_ProtoMerge()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }

    ~ProtoString_ProtoMerge()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pDataCopy = pData;
            sub_0000000140B3AC60()->Free(pDataCopy);
        }
    }
};

struct LogMessage_ProtoMerge
{
    int level_;
    const char* filename_;
    int line_;
    ProtoString_ProtoMerge message_;

    LogMessage_ProtoMerge(int nLevel, const char* szFile, int nLine)
        : level_(nLevel), filename_(szFile), line_(nLine)
    {
    }

    ~LogMessage_ProtoMerge()
    {
    }

    template <unsigned int N>
    LogMessage_ProtoMerge& operator<<(const char (&szText)[N])
    {
        ((String_1400357E0*)&message_)->append(szText, N - 1);
        return *this;
    }

    void Finish();
};

struct LogFinisher_ProtoMerge
{
    void operator=(LogMessage_ProtoMerge& tMessage)
    {
        tMessage.Finish();
    }
};

typedef void ProtobufLogHandler_ProtoMerge(int nLevel, const char* szFile, int nLine,
                                           const ProtoString_ProtoMerge& tMessage);
extern ProtobufLogHandler_ProtoMerge* g_0000000141C1E0A8;   // 0x0000000141C1E0A8

inline void LogMessage_ProtoMerge::Finish()
{
    bool suppress = false;

    if (level_ != 3)
    {
        sub_00000001409F2240();
        ProtobufMutexLock_ProtoMerge lock(reinterpret_cast<ProtobufMutex_ProtoMerge*>(g_0000000141E36928));
        suppress = g_0000000141CFBD50 > 0;
    }

    if (!suppress)
    {
        g_0000000141C1E0A8(level_, filename_, line_, message_);
    }

    if (level_ == 3)
    {
        abort();
    }
}

#include <cstddef>
#include <cstring>

struct ProtoString_14132B2C0;
#define GOOGLE_CHECK(EXPRESSION) \
    (EXPRESSION) ? (void)0 : LogFinisher_ProtoMerge() = LogMessage_ProtoMerge(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

// Whether the protobuf library has started, and whether its start-up has finished.
extern bool g_0000000141CFAF16;   // 0x0000000141CFAF16
extern bool g_0000000141CFAF15;   // 0x0000000141CFAF15
namespace google { namespace protobuf { namespace internal {
inline bool IsStartupProtobufLibraryStarted() { return g_0000000141CFAF16; }
inline bool IsStartupProtobufLibraryComplete() { return g_0000000141CFAF15; }
} } }

void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_0000000140A06B30(const void* pEncoded, int nSize);   // 0x0000000140A06B30
void* sub_00000001409F0070();   // 0x00000001409F0070
void sub_00000001409F0110(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x00000001409F0110
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_00000001409F0070();
    sub_00000001409F0110(pFactory, szFile, pfnRegister);
}
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fattribute_types_2eproto();   // 0x00000001411422D0
void sub_000000014121AA10();   // 0x000000014121AA10
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x00000001410EFAA0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_role_set_2eproto();   // 0x00000001411B1F70
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x00000001411E5930
void* sub_0000000141116E30(void* p1, void* p2);   // 0x0000000141116E30
// file-local: the link knew that no pointer reaches it
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct Object1_141117700
{
    virtual void* sub_00000001411185D0(unsigned int nFlags);   // 0x00000001411185D0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object1_141117700()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct Object2_141117700
{
    virtual void* sub_0000000141118E80(unsigned int nFlags);   // 0x0000000141118E80
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    char unk0x24[4];

    Object2_141117700()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p18 = g_0000000141CFBD30;
        n20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object3_141117700
{
    virtual void* sub_0000000141119620(unsigned int nFlags);   // 0x0000000141119620
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    char unk0x30[8];

    Object3_141117700()
    {
        p08 = 0;
        p20 = 0;
        n28 = 0;
        n2C = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object4_141117700
{
    virtual void* sub_0000000141119F40(unsigned int nFlags);   // 0x0000000141119F40
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char unk0x34[4];

    Object4_141117700()
    {
        p08 = 0;
        p20 = 0;
        n28 = 0;
        n2C = 0;
        n30 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object5_141117700
{
    virtual void* sub_000000014111A680(unsigned int nFlags);   // 0x000000014111A680
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char unk0x34[4];

    Object5_141117700()
    {
        p08 = 0;
        p20 = 0;
        n28 = 0;
        n2C = 0;
        n30 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object6_141117700
{
    virtual void* sub_000000014111AEC0(unsigned int nFlags);   // 0x000000014111AEC0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    char unk0x40[8];
    void* p48;                                // 0x48
    int n50;                                // 0x50
    int n54;                                // 0x54
    int n58;                                // 0x58
    char unk0x5c[4];
    void* p60;                                // 0x60

    Object6_141117700()
    {
        p08 = 0;
        p30 = 0;
        n38 = 0;
        n3C = 0;
        p48 = 0;
        n50 = 0;
        n54 = 0;
        n58 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p20 = g_0000000141CFBD30;
        p28 = g_0000000141CFBD30;
        p18 = 0;
        p60 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object_14111BFB0
{
    char aData[0x50];

    Object_14111BFB0();   // 0x000000014111BFB0
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
};
struct Object7_141117700
{
    virtual void* sub_000000014111CE00(unsigned int nFlags);   // 0x000000014111CE00
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object7_141117700()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p20 = g_0000000141CFBD30;
        p28 = g_0000000141CFBD30;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object8_141117700
{
    virtual void* sub_000000014111D770(unsigned int nFlags);   // 0x000000014111D770
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object8_141117700()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object9_141117700
{
    virtual void* sub_000000014111DE30(unsigned int nFlags);   // 0x000000014111DE30
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    int n30;                                // 0x30
    int n34;                                // 0x34
    int n38;                                // 0x38
    char unk0x3c[4];
    void* p40;                                // 0x40
    int n48;                                // 0x48
    int n4C;                                // 0x4C
    int n50;                                // 0x50
    char unk0x54[4];
    int n58;                                // 0x58
    char unk0x5c[4];

    Object9_141117700()
    {
        p08 = 0;
        p28 = 0;
        n30 = 0;
        n34 = 0;
        n38 = 0;
        p40 = 0;
        n48 = 0;
        n4C = 0;
        n50 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p20 = g_0000000141CFBD30;
        p18 = 0;
        n58 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object10_141117700
{
    virtual void* sub_000000014111EB90(unsigned int nFlags);   // 0x000000014111EB90
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char unk0x34[4];

    Object10_141117700()
    {
        p08 = 0;
        p20 = 0;
        n28 = 0;
        n2C = 0;
        n30 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p18 = g_0000000141CFBD30;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object11_141117700
{
    virtual void* sub_000000014111F4E0(unsigned int nFlags);   // 0x000000014111F4E0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    int n30;                                // 0x30
    int n34;                                // 0x34
    int n38;                                // 0x38
    char unk0x3c[4];
    void* p40;                                // 0x40

    Object11_141117700()
    {
        p08 = 0;
        p28 = 0;
        n30 = 0;
        n34 = 0;
        n38 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p20 = g_0000000141CFBD30;
        p18 = 0;
        p40 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object_14111FF30
{
    char aData[0x58];

    Object_14111FF30();   // 0x000000014111FF30
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
};
struct Object_141120BB0
{
    char aData[0x98];

    Object_141120BB0();   // 0x0000000141120BB0
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
};
// a message's oneof defaults: value-initialised
struct Object12_141117700
{
    void* p00;                              // 0x00

    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
};
struct Object_141122210
{
    char aData[0x60];

    Object_141122210();   // 0x0000000141122210
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
};
// a message's oneof defaults: value-initialised
struct Object13_141117700
{
    void* p00;                              // 0x00

    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
};
struct Object14_141117700
{
    virtual void* sub_0000000141123470(unsigned int nFlags);   // 0x0000000141123470
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    char unk0x2c[4];
    void* p30;                                // 0x30
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    char unk0x44[4];

    Object14_141117700()
    {
        p08 = 0;
        p18 = 0;
        n20 = 0;
        n24 = 0;
        n28 = 0;
        p30 = 0;
        n38 = 0;
        n3C = 0;
        n40 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object15_141117700
{
    virtual void* sub_0000000141123D40(unsigned int nFlags);   // 0x0000000141123D40
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    bool b18;                                // 0x18
    bool b19;                                // 0x19
    char unk0x1a[6];

    Object15_141117700()
    {
        p08 = 0;
        nCachedSize = 0;
        b18 = 0;
        b19 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object16_141117700
{
    virtual void* sub_0000000141124460(unsigned int nFlags);   // 0x0000000141124460
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object16_141117700()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object17_141117700
{
    virtual void* sub_0000000141124EC0(unsigned int nFlags);   // 0x0000000141124EC0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object17_141117700()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p20 = g_0000000141CFBD30;
        p18 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object18_141117700
{
    virtual void* sub_0000000141125990(unsigned int nFlags);   // 0x0000000141125990
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    void* p38;                                // 0x38
    void* p40;                                // 0x40
    void* p48;                                // 0x48

    Object18_141117700()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        p30 = 0;
        p38 = 0;
        p40 = 0;
        p48 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object19_141117700
{
    virtual void* sub_0000000141126970(unsigned int nFlags);   // 0x0000000141126970
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object19_141117700()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object20_141117700
{
    virtual void* sub_0000000141127210(unsigned int nFlags);   // 0x0000000141127210
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30

    Object20_141117700()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        p30 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
void sub_00000001411172A0();   // 0x00000001411172A0

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001416DFA90[];   // 0x00000001416DFA90
static struct Message* default_instance_;   // 0x0000000141D207F0
static void* UniqueChannelType_default_instance_;   // 0x0000000141D20790
static struct Message* g_0000000141D20818;   // 0x0000000141D20818
// iblis: differs the unit has several default instances
static struct Message* g_0000000141D20808;   // 0x0000000141D20808
// iblis: differs the unit has several default instances
static struct Message* g_0000000141D207B8;   // 0x0000000141D207B8
// iblis: differs the unit has several default instances
static struct Message* g_0000000141D207F8;   // 0x0000000141D207F8
// iblis: differs the unit has several default instances
static struct Settings_14111CD90* g_0000000141D207C0;   // 0x0000000141D207C0
// iblis: differs the unit has several default instances
static struct Message_14111CE00* g_0000000141D207D8;   // 0x0000000141D207D8
// iblis: differs the unit has several default instances
static struct Message_14111DA90* g_0000000141D207A8;   // 0x0000000141D207A8
// iblis: differs the unit has several default instances
static struct Message* g_0000000141D20780;   // 0x0000000141D20780
// iblis: differs the unit has several default instances
static void* SendMessageOptions_default_instance_;   // 0x0000000141D207B0
static struct Message* g_0000000141D20810;   // 0x0000000141D20810
// iblis: differs the unit has several default instances
static void* g_0000000141D207A0;   // 0x0000000141D207A0
// iblis: differs the unit has several default instances
static struct Object_141122120* g_0000000141D20770;   // 0x0000000141D20770
// iblis: differs the unit has several default instances
static struct IProvider* g_0000000141E773C8;   // 0x0000000141E773C8
static struct D2Object140BE5870Strc* g_0000000141D20800;   // 0x0000000141D20800
// iblis: differs the unit has several default instances
static struct IProvider* g_0000000141E77418;   // 0x0000000141E77418
static void* g_0000000141D20798;   // 0x0000000141D20798
static void* g_0000000141D20788;   // 0x0000000141D20788
static struct Message_141124460* g_0000000141D207D0;   // 0x0000000141D207D0
// iblis: differs the unit has several default instances
static struct Message* g_0000000141D207E0;   // 0x0000000141D207E0
// iblis: differs the unit has several default instances
static struct D2Object140BE5890Strc* g_0000000141D207E8;   // 0x0000000141D207E8
// iblis: differs the unit has several default instances
static struct Message1411AB810* g_0000000141D207C8;   // 0x0000000141D207C8
// iblis: differs the unit has several default instances
static struct Message1411AC380* g_0000000141D20778;   // 0x0000000141D20778
// iblis: differs the unit has several default instances
static struct Deletable_00000001411E57C0* g_0000000141D21030;   // 0x0000000141D21030
static void* g_0000000141D206E8;   // 0x0000000141D206E8
static struct Deletable_00000001411B1ED0* g_0000000141D20DF8;   // 0x0000000141D20DF8
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();   // 0x0000000141117700

__declspec(noinline) void* Id0(void* v);
__forceinline void* Id(void* v) { void* r = v; if (!r) r = nullptr; return r; }
// Points the default instance at the default instances of its message fields.
struct Links1_141117700
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D21030 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D21030;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_141117700
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_141117700
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_141117700
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_141117700
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_141117700
{
    __forceinline void InitAsDefaultInstance()
    {
        if (UniqueChannelType_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)UniqueChannelType_default_instance_;
        if (g_0000000141D207B8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x40) = (void*)g_0000000141D207B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links7_141117700
{
    __forceinline void InitAsDefaultInstance()
    {
        if (UniqueChannelType_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)UniqueChannelType_default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links8_141117700
{
    __forceinline void InitAsDefaultInstance()
    {
        if (UniqueChannelType_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)UniqueChannelType_default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links9_141117700
{
    __forceinline void InitAsDefaultInstance()
    {
        if (UniqueChannelType_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)UniqueChannelType_default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links10_141117700
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links11_141117700
{
    __forceinline void InitAsDefaultInstance()
    {
        if (default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)default_instance_;
        if (UniqueChannelType_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)UniqueChannelType_default_instance_;
        if (g_0000000141D20DF8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_role_set_2eproto();
        *(void**)((char*)this + 0x78) = (void*)g_0000000141D20DF8;
    }
};

// Points the message's oneof defaults at the default instances of its fields.
struct Links12_141117700
{
    __forceinline static void InitAsDefaultInstance()
    {
        if (g_0000000141D207A0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)g_0000000141E773C8 = Id((void*)g_0000000141D207A0);
    }
};

// Points the default instance at the default instances of its message fields.
struct Links13_141117700
{
    __forceinline void InitAsDefaultInstance()
    {
        if (default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)default_instance_;
        if (UniqueChannelType_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)UniqueChannelType_default_instance_;
    }
};

// Points the message's oneof defaults at the default instances of its fields.
struct Links14_141117700
{
    __forceinline static void InitAsDefaultInstance()
    {
        if (g_0000000141D207A0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)g_0000000141E77418 = Id((void*)g_0000000141D207A0);
    }
};

// Points the default instance at the default instances of its message fields.
struct Links15_141117700
{
    __forceinline void InitAsDefaultInstance()
    {
        if (default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)default_instance_;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
        if (g_0000000141D20788 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141D20788;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links16_141117700
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links17_141117700
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D207E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D207E0;
        if (g_0000000141D207E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141D207E0;
        if (g_0000000141D20800 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141D20800;
        if (g_0000000141D20788 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141D20788;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links18_141117700
{
    __forceinline void InitAsDefaultInstance()
    {
        if (default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)default_instance_;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links19_141117700
{
    __forceinline void InitAsDefaultInstance()
    {
        if (default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)default_instance_;
        if (g_0000000141D207E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D207E0;
        if (g_0000000141D207E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141D207E0;
    }
};
extern bool g_0000000141E827F2;   // 0x0000000141E827F2

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x0000000141117700
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto()
{
    if (g_0000000141E827F2)
        return;
    g_0000000141E827F2 = true;
#line 622 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\channel_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 623
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fattribute_types_2eproto();
    sub_000000014121AA10();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_role_set_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A06B30(g_00000001416DFA90, 4336);
    InternalRegisterGeneratedFile("bgs/low/pb/client/api/client/v2/channel_types.proto", (void (*)(void*, void*))&sub_0000000141116E30);
    default_instance_ = (Message*)new Object1_141117700;
    UniqueChannelType_default_instance_ = (void*)new Object2_141117700;
    g_0000000141D20818 = (Message*)new Object3_141117700;
    g_0000000141D20808 = (Message*)new Object4_141117700;
    g_0000000141D207B8 = (Message*)new Object5_141117700;
    g_0000000141D207F8 = (Message*)new Object6_141117700;
    g_0000000141D207C0 = (Settings_14111CD90*)new Object_14111BFB0;
    g_0000000141D207D8 = (Message_14111CE00*)new Object7_141117700;
    g_0000000141D207A8 = (Message_14111DA90*)new Object8_141117700;
    g_0000000141D20780 = (Message*)new Object9_141117700;
    SendMessageOptions_default_instance_ = (void*)new Object10_141117700;
    g_0000000141D20810 = (Message*)new Object11_141117700;
    g_0000000141D207A0 = (void*)new Object_14111FF30;
    g_0000000141D20770 = (Object_141122120*)new Object_141120BB0;
    g_0000000141E773C8 = (IProvider*)new Object12_141117700();
    g_0000000141D20800 = (D2Object140BE5870Strc*)new Object_141122210;
    g_0000000141E77418 = (IProvider*)new Object13_141117700();
    g_0000000141D20798 = (void*)new Object14_141117700;
    g_0000000141D20788 = (void*)new Object15_141117700;
    g_0000000141D207D0 = (Message_141124460*)new Object16_141117700;
    g_0000000141D207E0 = (Message*)new Object17_141117700;
    g_0000000141D207E8 = (D2Object140BE5890Strc*)new Object18_141117700;
    g_0000000141D207C8 = (Message1411AB810*)new Object19_141117700;
    g_0000000141D20778 = (Message1411AC380*)new Object20_141117700;
    ((Links1_141117700*)default_instance_)->InitAsDefaultInstance();
    ((Links2_141117700*)g_0000000141D20818)->InitAsDefaultInstance();
    ((Links3_141117700*)g_0000000141D20808)->InitAsDefaultInstance();
    ((Links4_141117700*)g_0000000141D207B8)->InitAsDefaultInstance();
    ((Links5_141117700*)g_0000000141D207F8)->InitAsDefaultInstance();
    ((Links6_141117700*)g_0000000141D207C0)->InitAsDefaultInstance();
    ((Links7_141117700*)g_0000000141D207D8)->InitAsDefaultInstance();
    ((Links8_141117700*)g_0000000141D207A8)->InitAsDefaultInstance();
    ((Links9_141117700*)g_0000000141D20780)->InitAsDefaultInstance();
    ((Links10_141117700*)g_0000000141D20810)->InitAsDefaultInstance();
    ((Links11_141117700*)g_0000000141D20770)->InitAsDefaultInstance();
    Links12_141117700::InitAsDefaultInstance();
    ((Links13_141117700*)g_0000000141D20800)->InitAsDefaultInstance();
    Links14_141117700::InitAsDefaultInstance();
    ((Links15_141117700*)g_0000000141D207D0)->InitAsDefaultInstance();
    ((Links16_141117700*)g_0000000141D207E0)->InitAsDefaultInstance();
    ((Links17_141117700*)g_0000000141D207E8)->InitAsDefaultInstance();
    ((Links18_141117700*)g_0000000141D207C8)->InitAsDefaultInstance();
    ((Links19_141117700*)g_0000000141D20778)->InitAsDefaultInstance();
    sub_00000001409F2570((void (*)())&sub_00000001411172A0);
}
