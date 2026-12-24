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

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
struct String_140035890
{
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
};
void sub_0000000140A6BF50();   // 0x0000000140A6BF50

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

extern void* g_0000000141F25B98;   // 0x0000000141F25B98
extern int g_0000000141DEAF70;   // 0x0000000141DEAF70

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
            sub_0000000140BB4BD0()->Free(pDataCopy);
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
        ((String_140035890*)&message_)->append(szText, N - 1);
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
extern ProtobufLogHandler_ProtoMerge* g_0000000141D0CF58;   // 0x0000000141D0CF58

inline void LogMessage_ProtoMerge::Finish()
{
    bool suppress = false;

    if (level_ != 3)
    {
        sub_0000000140A6BF50();
        ProtobufMutexLock_ProtoMerge lock(reinterpret_cast<ProtobufMutex_ProtoMerge*>(g_0000000141F25B98));
        suppress = g_0000000141DEAF70 > 0;
    }

    if (!suppress)
    {
        g_0000000141D0CF58(level_, filename_, line_, message_);
    }

    if (level_ == 3)
    {
        abort();
    }
}

#include <cstddef>
#include <cstring>

struct ProtoString_1413B9650;
#define GOOGLE_CHECK(EXPRESSION) \
    (EXPRESSION) ? (void)0 : LogFinisher_ProtoMerge() = LogMessage_ProtoMerge(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

// Whether the protobuf library has started, and whether its start-up has finished.
extern bool g_0000000141DEAADA;   // 0x0000000141DEAADA
extern bool g_0000000141DEAADB;   // 0x0000000141DEAADB
namespace google { namespace protobuf { namespace internal {
inline bool IsStartupProtobufLibraryStarted() { return g_0000000141DEAADA; }
inline bool IsStartupProtobufLibraryComplete() { return g_0000000141DEAADB; }
} } }

void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fattribute_types_2eproto();   // 0x00000001411C6A30
void sub_000000014129F560();   // 0x000000014129F560
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x0000000141173F50
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_role_set_2eproto();   // 0x00000001412367E0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x000000014126A2D0
void* sub_000000014119B4F0(void* p1, void* p2);   // 0x000000014119B4F0
// file-local: the link knew that no pointer reaches it
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct Object1_14119BDC0
{
    virtual void* sub_000000014119CC90(unsigned int nFlags);   // 0x000000014119CC90
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object1_14119BDC0()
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
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object2_14119BDC0
{
    virtual void* sub_000000014119D540(unsigned int nFlags);   // 0x000000014119D540
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    char unk0x24[4];

    Object2_14119BDC0()
    {
        p08 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p18 = g_0000000141DEAF58;
        n20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object3_14119BDC0
{
    virtual void* sub_000000014119DCE0(unsigned int nFlags);   // 0x000000014119DCE0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    char unk0x30[8];

    Object3_14119BDC0()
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
struct Object4_14119BDC0
{
    virtual void* sub_000000014119E600(unsigned int nFlags);   // 0x000000014119E600
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char unk0x34[4];

    Object4_14119BDC0()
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
struct Object5_14119BDC0
{
    virtual void* sub_000000014119ED40(unsigned int nFlags);   // 0x000000014119ED40
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char unk0x34[4];

    Object5_14119BDC0()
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
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object6_14119BDC0
{
    virtual void* sub_000000014119F580(unsigned int nFlags);   // 0x000000014119F580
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

    Object6_14119BDC0()
    {
        p08 = 0;
        p30 = 0;
        n38 = 0;
        n3C = 0;
        p48 = 0;
        n50 = 0;
        n54 = 0;
        n58 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p20 = g_0000000141DEAF58;
        p28 = g_0000000141DEAF58;
        p18 = 0;
        p60 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object_1411A0670
{
    char aData[0x50];

    Object_1411A0670();   // 0x00000001411A0670
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object7_14119BDC0
{
    virtual void* sub_00000001411A14C0(unsigned int nFlags);   // 0x00000001411A14C0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object7_14119BDC0()
    {
        p08 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p20 = g_0000000141DEAF58;
        p28 = g_0000000141DEAF58;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object8_14119BDC0
{
    virtual void* sub_00000001411A1E30(unsigned int nFlags);   // 0x00000001411A1E30
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object8_14119BDC0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object9_14119BDC0
{
    virtual void* sub_00000001411A24F0(unsigned int nFlags);   // 0x00000001411A24F0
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

    Object9_14119BDC0()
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
        sub_0000000140713320();
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p20 = g_0000000141DEAF58;
        p18 = 0;
        n58 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object10_14119BDC0
{
    virtual void* sub_00000001411A3250(unsigned int nFlags);   // 0x00000001411A3250
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char unk0x34[4];

    Object10_14119BDC0()
    {
        p08 = 0;
        p20 = 0;
        n28 = 0;
        n2C = 0;
        n30 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p18 = g_0000000141DEAF58;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object11_14119BDC0
{
    virtual void* sub_00000001411A3BA0(unsigned int nFlags);   // 0x00000001411A3BA0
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

    Object11_14119BDC0()
    {
        p08 = 0;
        p28 = 0;
        n30 = 0;
        n34 = 0;
        n38 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p20 = g_0000000141DEAF58;
        p18 = 0;
        p40 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object_1411A45F0
{
    char aData[0x58];

    Object_1411A45F0();   // 0x00000001411A45F0
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
};
struct Object_1411A5270
{
    char aData[0x98];

    Object_1411A5270();   // 0x00000001411A5270
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
};
// a message's oneof defaults: value-initialised
struct Object12_14119BDC0
{
    void* p00;                              // 0x00

    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
};
struct Object_1411A68D0
{
    char aData[0x60];

    Object_1411A68D0();   // 0x00000001411A68D0
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
};
// a message's oneof defaults: value-initialised
struct Object13_14119BDC0
{
    void* p00;                              // 0x00

    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
};
struct Object14_14119BDC0
{
    virtual void* sub_00000001411A7B30(unsigned int nFlags);   // 0x00000001411A7B30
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

    Object14_14119BDC0()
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
struct Object15_14119BDC0
{
    virtual void* sub_00000001411A8400(unsigned int nFlags);   // 0x00000001411A8400
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    bool b18;                                // 0x18
    bool b19;                                // 0x19
    char unk0x1a[6];

    Object15_14119BDC0()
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
struct Object16_14119BDC0
{
    virtual void* sub_00000001411A8B20(unsigned int nFlags);   // 0x00000001411A8B20
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object16_14119BDC0()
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
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object17_14119BDC0
{
    virtual void* sub_00000001411A9580(unsigned int nFlags);   // 0x00000001411A9580
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object17_14119BDC0()
    {
        p08 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p20 = g_0000000141DEAF58;
        p18 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { void* pNew = pMemory; if (!pNew) return nullptr; return pNew; }
};
struct Object18_14119BDC0
{
    virtual void* sub_00000001411AA050(unsigned int nFlags);   // 0x00000001411AA050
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

    Object18_14119BDC0()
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
struct Object19_14119BDC0
{
    virtual void* sub_00000001411AB030(unsigned int nFlags);   // 0x00000001411AB030
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object19_14119BDC0()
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
struct Object20_14119BDC0
{
    virtual void* sub_00000001411AB8D0(unsigned int nFlags);   // 0x00000001411AB8D0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30

    Object20_14119BDC0()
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
void sub_000000014119B960();   // 0x000000014119B960

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001417CD080[];   // 0x00000001417CD080
static struct Message* default_instance_;   // 0x0000000141E0F9B8
static void* UniqueChannelType_default_instance_;   // 0x0000000141E0FA00
static struct Message* g_0000000141E0F9C8;   // 0x0000000141E0F9C8
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0F9D8;   // 0x0000000141E0F9D8
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FA38;   // 0x0000000141E0FA38
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0F9B0;   // 0x0000000141E0F9B0
// iblis: differs the unit has several default instances
static struct Settings_1411A1450* g_0000000141E0FA20;   // 0x0000000141E0FA20
// iblis: differs the unit has several default instances
static struct Message_1411A14C0* g_0000000141E0F998;   // 0x0000000141E0F998
// iblis: differs the unit has several default instances
static struct Message_1411A2150* g_0000000141E0FA30;   // 0x0000000141E0FA30
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FA08;   // 0x0000000141E0FA08
// iblis: differs the unit has several default instances
static void* SendMessageOptions_default_instance_;   // 0x0000000141E0FA10
static struct Message* g_0000000141E0F9D0;   // 0x0000000141E0F9D0
// iblis: differs the unit has several default instances
static void* g_0000000141E0FA28;   // 0x0000000141E0FA28
// iblis: differs the unit has several default instances
static struct Object_1411A67E0* g_0000000141E0F9E0;   // 0x0000000141E0F9E0
// iblis: differs the unit has several default instances
static struct IProvider* g_0000000141F66638;   // 0x0000000141F66638
static struct D2Object140C60C80Strc* g_0000000141E0F9C0;   // 0x0000000141E0F9C0
// iblis: differs the unit has several default instances
static struct IProvider* g_0000000141F66688;   // 0x0000000141F66688
static void* g_0000000141E0F9F8;   // 0x0000000141E0F9F8
static void* g_0000000141E0F9F0;   // 0x0000000141E0F9F0
static struct Message_1411A8B20* g_0000000141E0FA40;   // 0x0000000141E0FA40
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0F9A0;   // 0x0000000141E0F9A0
// iblis: differs the unit has several default instances
static struct D2Object140C60CA0Strc* g_0000000141E0F9A8;   // 0x0000000141E0F9A8
// iblis: differs the unit has several default instances
static struct Message1411AB810* g_0000000141E0FA18;   // 0x0000000141E0FA18
// iblis: differs the unit has several default instances
static struct Message1411AC380* g_0000000141E0F9E8;   // 0x0000000141E0F9E8
// iblis: differs the unit has several default instances
static struct Deletable_000000014126A160* g_0000000141E10248;   // 0x0000000141E10248
static void* g_0000000141E0F8E0;   // 0x0000000141E0F8E0
static struct Deletable_0000000141236740* g_0000000141E10020;   // 0x0000000141E10020
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();   // 0x000000014119BDC0

__declspec(noinline) void* Id0(void* v);
__forceinline void* Id(void* v) { void* r = v; if (!r) r = nullptr; return r; }
// Points the default instance at the default instances of its message fields.
struct Links1_14119BDC0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10248 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E10248;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_14119BDC0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_14119BDC0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_14119BDC0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_14119BDC0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_14119BDC0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (UniqueChannelType_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)UniqueChannelType_default_instance_;
        if (g_0000000141E0FA38 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x40) = (void*)g_0000000141E0FA38;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links7_14119BDC0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (UniqueChannelType_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)UniqueChannelType_default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links8_14119BDC0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (UniqueChannelType_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)UniqueChannelType_default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links9_14119BDC0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (UniqueChannelType_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)UniqueChannelType_default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links10_14119BDC0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links11_14119BDC0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)default_instance_;
        if (UniqueChannelType_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)UniqueChannelType_default_instance_;
        if (g_0000000141E10020 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_role_set_2eproto();
        *(void**)((char*)this + 0x78) = (void*)g_0000000141E10020;
    }
};

// Points the message's oneof defaults at the default instances of its fields.
struct Links12_14119BDC0
{
    __forceinline static void InitAsDefaultInstance()
    {
        if (g_0000000141E0FA28 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)g_0000000141F66638 = Id((void*)g_0000000141E0FA28);
    }
};

// Points the default instance at the default instances of its message fields.
struct Links13_14119BDC0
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
struct Links14_14119BDC0
{
    __forceinline static void InitAsDefaultInstance()
    {
        if (g_0000000141E0FA28 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)g_0000000141F66688 = Id((void*)g_0000000141E0FA28);
    }
};

// Points the default instance at the default instances of its message fields.
struct Links15_14119BDC0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)default_instance_;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9F0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F9F0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links16_14119BDC0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links17_14119BDC0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F9A0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F9A0;
        if (g_0000000141E0F9A0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F9A0;
        if (g_0000000141E0F9C0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141E0F9C0;
        if (g_0000000141E0F9F0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141E0F9F0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links18_14119BDC0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)default_instance_;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links19_14119BDC0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)default_instance_;
        if (g_0000000141E0F9A0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F9A0;
        if (g_0000000141E0F9A0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F9A0;
    }
};
extern bool g_0000000141F71A42;   // 0x0000000141F71A42

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x000000014119BDC0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto()
{
    if (g_0000000141F71A42)
        return;
    g_0000000141F71A42 = true;
#line 622 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\channel_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 623
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fattribute_types_2eproto();
    sub_000000014129F560();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_role_set_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A808C0(g_00000001417CD080, 4336);
    InternalRegisterGeneratedFile("bgs/low/pb/client/api/client/v2/channel_types.proto", (void (*)(void*, void*))&sub_000000014119B4F0);
    default_instance_ = (Message*)new Object1_14119BDC0;
    UniqueChannelType_default_instance_ = (void*)new Object2_14119BDC0;
    g_0000000141E0F9C8 = (Message*)new Object3_14119BDC0;
    g_0000000141E0F9D8 = (Message*)new Object4_14119BDC0;
    g_0000000141E0FA38 = (Message*)new Object5_14119BDC0;
    g_0000000141E0F9B0 = (Message*)new Object6_14119BDC0;
    g_0000000141E0FA20 = (Settings_1411A1450*)new Object_1411A0670;
    g_0000000141E0F998 = (Message_1411A14C0*)new Object7_14119BDC0;
    g_0000000141E0FA30 = (Message_1411A2150*)new Object8_14119BDC0;
    g_0000000141E0FA08 = (Message*)new Object9_14119BDC0;
    SendMessageOptions_default_instance_ = (void*)new Object10_14119BDC0;
    g_0000000141E0F9D0 = (Message*)new Object11_14119BDC0;
    g_0000000141E0FA28 = (void*)new Object_1411A45F0;
    g_0000000141E0F9E0 = (Object_1411A67E0*)new Object_1411A5270;
    g_0000000141F66638 = (IProvider*)new Object12_14119BDC0();
    g_0000000141E0F9C0 = (D2Object140C60C80Strc*)new Object_1411A68D0;
    g_0000000141F66688 = (IProvider*)new Object13_14119BDC0();
    g_0000000141E0F9F8 = (void*)new Object14_14119BDC0;
    g_0000000141E0F9F0 = (void*)new Object15_14119BDC0;
    g_0000000141E0FA40 = (Message_1411A8B20*)new Object16_14119BDC0;
    g_0000000141E0F9A0 = (Message*)new Object17_14119BDC0;
    g_0000000141E0F9A8 = (D2Object140C60CA0Strc*)new Object18_14119BDC0;
    g_0000000141E0FA18 = (Message1411AB810*)new Object19_14119BDC0;
    g_0000000141E0F9E8 = (Message1411AC380*)new Object20_14119BDC0;
    ((Links1_14119BDC0*)default_instance_)->InitAsDefaultInstance();
    ((Links2_14119BDC0*)g_0000000141E0F9C8)->InitAsDefaultInstance();
    ((Links3_14119BDC0*)g_0000000141E0F9D8)->InitAsDefaultInstance();
    ((Links4_14119BDC0*)g_0000000141E0FA38)->InitAsDefaultInstance();
    ((Links5_14119BDC0*)g_0000000141E0F9B0)->InitAsDefaultInstance();
    ((Links6_14119BDC0*)g_0000000141E0FA20)->InitAsDefaultInstance();
    ((Links7_14119BDC0*)g_0000000141E0F998)->InitAsDefaultInstance();
    ((Links8_14119BDC0*)g_0000000141E0FA30)->InitAsDefaultInstance();
    ((Links9_14119BDC0*)g_0000000141E0FA08)->InitAsDefaultInstance();
    ((Links10_14119BDC0*)g_0000000141E0F9D0)->InitAsDefaultInstance();
    ((Links11_14119BDC0*)g_0000000141E0F9E0)->InitAsDefaultInstance();
    Links12_14119BDC0::InitAsDefaultInstance();
    ((Links13_14119BDC0*)g_0000000141E0F9C0)->InitAsDefaultInstance();
    Links14_14119BDC0::InitAsDefaultInstance();
    ((Links15_14119BDC0*)g_0000000141E0FA40)->InitAsDefaultInstance();
    ((Links16_14119BDC0*)g_0000000141E0F9A0)->InitAsDefaultInstance();
    ((Links17_14119BDC0*)g_0000000141E0F9A8)->InitAsDefaultInstance();
    ((Links18_14119BDC0*)g_0000000141E0FA18)->InitAsDefaultInstance();
    ((Links19_14119BDC0*)g_0000000141E0F9E8)->InitAsDefaultInstance();
    sub_0000000140A6C280((void (*)())&sub_000000014119B960);
}
