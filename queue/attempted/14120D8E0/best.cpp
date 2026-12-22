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
void sub_000000014005F130(void* pOwner, void* pData, __int64 nCount);   // 0x000000014005F130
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
        sub_000000014005F130((void*)&message_, (void*)szText, (__int64)(N - 1));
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
void sub_0000000141173F50();   // 0x0000000141173F50
void sub_00000001411C52E0();   // 0x00000001411C52E0
void protobuf_AddDesc_14126A2D0();   // 0x000000014126A2D0
void sub_000000014120CE00();   // 0x000000014120CE00
// file-local: the link knew that no pointer reaches it
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct Object1_14120D8E0
{
    virtual void* sub_000000014120E9A0(unsigned int nFlags);   // 0x000000014120E9A0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    bool b20;                                // 0x20
    char unk0x21[7];

    Object1_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        b20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object2_14120D8E0
{
    virtual void* sub_000000014120F140(unsigned int nFlags);   // 0x000000014120F140
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object2_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object3_14120D8E0
{
    virtual void* sub_000000014120F6D0(unsigned int nFlags);   // 0x000000014120F6D0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    bool b28;                                // 0x28
    char unk0x29[7];

    Object3_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        b28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object4_14120D8E0
{
    virtual void* sub_000000014120FE00(unsigned int nFlags);   // 0x000000014120FE00
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    char unk0x2c[4];

    Object4_14120D8E0()
    {
        p08 = 0;
        p18 = 0;
        n20 = 0;
        n24 = 0;
        n28 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object5_14120D8E0
{
    virtual void* sub_0000000141210380(unsigned int nFlags);   // 0x0000000141210380
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    char unk0x2c[4];

    Object5_14120D8E0()
    {
        p08 = 0;
        p18 = 0;
        n20 = 0;
        n24 = 0;
        n28 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object6_14120D8E0
{
    virtual void* sub_0000000141210770(unsigned int nFlags);   // 0x0000000141210770
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30

    Object6_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        p30 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object7_14120D8E0
{
    virtual void* sub_0000000141211400(unsigned int nFlags);   // 0x0000000141211400
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object7_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object8_14120D8E0
{
    virtual void* sub_0000000141211A10(unsigned int nFlags);   // 0x0000000141211A10
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object8_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object9_14120D8E0
{
    virtual void* sub_0000000141211F20(unsigned int nFlags);   // 0x0000000141211F20
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object9_14120D8E0()
    {
        p08 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p18 = g_0000000141DEAF58;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object10_14120D8E0
{
    virtual void* sub_0000000141212210(unsigned int nFlags);   // 0x0000000141212210
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30

    Object10_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        p30 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object11_14120D8E0
{
    virtual void* sub_0000000141212BE0(unsigned int nFlags);   // 0x0000000141212BE0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object11_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object12_14120D8E0
{
    virtual void* sub_0000000141213190(unsigned int nFlags);   // 0x0000000141213190
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object12_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object13_14120D8E0
{
    virtual void* sub_0000000141213B10(unsigned int nFlags);   // 0x0000000141213B10
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    char unk0x2c[4];

    Object13_14120D8E0()
    {
        p08 = 0;
        p18 = 0;
        n20 = 0;
        n24 = 0;
        n28 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object14_14120D8E0
{
    virtual void* sub_0000000141213F60(unsigned int nFlags);   // 0x0000000141213F60
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object14_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object15_14120D8E0
{
    virtual void* sub_0000000141214470(unsigned int nFlags);   // 0x0000000141214470
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object15_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object16_14120D8E0
{
    virtual void* sub_0000000141214C00(unsigned int nFlags);   // 0x0000000141214C00
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object16_14120D8E0()
    {
        p08 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p28 = g_0000000141DEAF58;
        p18 = 0;
        p20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object17_14120D8E0
{
    virtual void* sub_0000000141215550(unsigned int nFlags);   // 0x0000000141215550
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object17_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object18_14120D8E0
{
    virtual void* sub_0000000141215CD0(unsigned int nFlags);   // 0x0000000141215CD0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object18_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object19_14120D8E0
{
    virtual void* sub_0000000141216110(unsigned int nFlags);   // 0x0000000141216110
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object19_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object20_14120D8E0
{
    virtual void* sub_00000001412165E0(unsigned int nFlags);   // 0x00000001412165E0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char unk0x34[4];
    bool b38;                                // 0x38
    char unk0x39[7];

    Object20_14120D8E0()
    {
        p08 = 0;
        p20 = 0;
        n28 = 0;
        n2C = 0;
        n30 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p18 = 0;
        b38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object21_14120D8E0
{
    virtual void* sub_0000000141216E40(unsigned int nFlags);   // 0x0000000141216E40
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    char unk0x2c[4];

    Object21_14120D8E0()
    {
        p08 = 0;
        p18 = 0;
        n20 = 0;
        n24 = 0;
        n28 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object22_14120D8E0
{
    virtual void* sub_0000000141217540(unsigned int nFlags);   // 0x0000000141217540
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object22_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object23_14120D8E0
{
    virtual void* sub_0000000141217980(unsigned int nFlags);   // 0x0000000141217980
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object23_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object24_14120D8E0
{
    virtual void* sub_0000000141218030(unsigned int nFlags);   // 0x0000000141218030
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object24_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object25_14120D8E0
{
    virtual void* sub_0000000141218470(unsigned int nFlags);   // 0x0000000141218470
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object25_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object26_14120D8E0
{
    virtual void* sub_0000000141218B90(unsigned int nFlags);   // 0x0000000141218B90
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    bool b30;                                // 0x30
    char unk0x31[7];

    Object26_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        b30 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object27_14120D8E0
{
    virtual void* sub_00000001412194D0(unsigned int nFlags);   // 0x00000001412194D0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    bool b30;                                // 0x30
    char unk0x31[7];

    Object27_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        b30 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object28_14120D8E0
{
    virtual void* sub_0000000141219DB0(unsigned int nFlags);   // 0x0000000141219DB0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    char unk0x2c[4];
    void* p30;                                // 0x30
    void* p38;                                // 0x38

    Object28_14120D8E0()
    {
        p08 = 0;
        p18 = 0;
        n20 = 0;
        n24 = 0;
        n28 = 0;
        nCachedSize = 0;
        p30 = 0;
        p38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object29_14120D8E0
{
    virtual void* sub_000000014121A5F0(unsigned int nFlags);   // 0x000000014121A5F0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object29_14120D8E0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
void sub_000000014120D3D0();   // 0x000000014120D3D0

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001417DD150[];   // 0x00000001417DD150
static struct Message* default_instance_;   // 0x0000000141E0FE60
static struct Message* g_0000000141E0FEC0;   // 0x0000000141E0FEC0
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FF18;   // 0x0000000141E0FF18
// iblis: differs the unit has several default instances
static void* g_0000000141E0FED0;   // 0x0000000141E0FED0
static void* g_0000000141E0FEE0;   // 0x0000000141E0FEE0
static struct Message* g_0000000141E0FEE8;   // 0x0000000141E0FEE8
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FF40;   // 0x0000000141E0FF40
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FE68;   // 0x0000000141E0FE68
// iblis: differs the unit has several default instances
static void* g_0000000141E0FF00;   // 0x0000000141E0FF00
static struct Message_141212210* g_0000000141E0FEB8;   // 0x0000000141E0FEB8
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FE70;   // 0x0000000141E0FE70
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FF20;   // 0x0000000141E0FF20
// iblis: differs the unit has several default instances
static void* g_0000000141E0FE98;   // 0x0000000141E0FE98
static struct Message* g_0000000141E0FE90;   // 0x0000000141E0FE90
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FF10;   // 0x0000000141E0FF10
// iblis: differs the unit has several default instances
static void* g_0000000141E0FEF8;   // 0x0000000141E0FEF8
// iblis: differs the unit has several default instances
static struct IProvider* g_0000000141E0FE80;   // 0x0000000141E0FE80
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FF08;   // 0x0000000141E0FF08
// iblis: differs the unit has several default instances
static struct IProvider* g_0000000141E0FE88;   // 0x0000000141E0FE88
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FEA0;   // 0x0000000141E0FEA0
// iblis: differs the unit has several default instances
static void* g_0000000141E0FEC8;   // 0x0000000141E0FEC8
static struct Message* g_0000000141E0FE78;   // 0x0000000141E0FE78
// iblis: differs the unit has several default instances
static struct IProvider* g_0000000141E0FF30;   // 0x0000000141E0FF30
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FED8;   // 0x0000000141E0FED8
// iblis: differs the unit has several default instances
static struct IProvider* g_0000000141E0FEA8;   // 0x0000000141E0FEA8
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FF28;   // 0x0000000141E0FF28
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FEB0;   // 0x0000000141E0FEB0
// iblis: differs the unit has several default instances
static struct Message_141219DB0* g_0000000141E0FEF0;   // 0x0000000141E0FEF0
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FF38;   // 0x0000000141E0FF38
// iblis: differs the unit has several default instances
static struct Settings_141177410* g_0000000141E0F918;   // 0x0000000141E0F918
// iblis: differs the unit has several default instances
static void* g_0000000141E0F8C8;   // 0x0000000141E0F8C8
static void* g_0000000141E0F8E0;   // 0x0000000141E0F8E0
static struct Deletable_00000001411C5270* g_0000000141E0FB80;   // 0x0000000141E0FB80
static void* g_0000000141E0F868;   // 0x0000000141E0F868
static void* g_0000000141E0F8F0;   // 0x0000000141E0F8F0
static struct Message_141185B40* g_0000000141E0F940;   // 0x0000000141E0F940
// iblis: differs the unit has several default instances
static void* g_0000000141E0F850;   // 0x0000000141E0F850
static void* g_0000000141E0F8B8;   // 0x0000000141E0F8B8
static struct Message* g_0000000141E0F930;   // 0x0000000141E0F930
// iblis: differs the unit has several default instances
static struct Message_1411831D0* g_0000000141E0F880;   // 0x0000000141E0F880
// iblis: differs the unit has several default instances
static void* g_0000000141E0F8C0;   // 0x0000000141E0F8C0
static void* g_0000000141E0F8D8;   // 0x0000000141E0F8D8
static struct IProvider* g_0000000141E0F820;   // 0x0000000141E0F820
// iblis: differs the unit has several default instances
static struct IProvider* g_0000000141E0F8F8;   // 0x0000000141E0F8F8
// iblis: differs the unit has several default instances
static struct Message_1411841A0* g_0000000141E0F8B0;   // 0x0000000141E0F8B0
// iblis: differs the unit has several default instances
void sub_000000014120D8E0();   // 0x000000014120D8E0

// Points the default instance at the default instances of its message fields.
struct Links1_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F918 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F918;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            sub_00000001411C52E0();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
        if (g_0000000141E0F868 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F868;
        if (g_0000000141E0F8F0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141E0F8F0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F940 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F940;
        if (g_0000000141E0F8F0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8F0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links7_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            sub_00000001411C52E0();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
        if (g_0000000141E0FB80 == nullptr)
            sub_00000001411C52E0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0FB80;
        if (g_0000000141E0F850 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F850;
        if (g_0000000141E0F8B8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141E0F8B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links8_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F930 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F930;
        if (g_0000000141E0F8B8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links9_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            sub_00000001411C52E0();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links10_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            sub_00000001411C52E0();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links11_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F880 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F880;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links12_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            sub_00000001411C52E0();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
        if (g_0000000141E0FB80 == nullptr)
            sub_00000001411C52E0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links13_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links14_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            sub_00000001411C52E0();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links15_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8D8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8D8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links16_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            sub_00000001411C52E0();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links17_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            sub_00000001411C52E0();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links18_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F820 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F820;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links19_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            sub_00000001411C52E0();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links20_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8F8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8F8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links21_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F940 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F940;
        if (g_0000000141E0F8F0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F8F0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links22_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F930 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F930;
        if (g_0000000141E0F8B8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F8B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links23_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8F0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141E0F8F0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links24_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8B0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8B0;
    }
};
extern bool g_0000000141F71A6D;   // 0x0000000141F71A6D

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x000000014120D8E0
void sub_000000014120D8E0()
{
    if (g_0000000141F71A6D)
        return;
    g_0000000141F71A6D = true;
#line 733 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\account_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 734
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    sub_0000000141173F50();
    sub_00000001411C52E0();
    protobuf_AddDesc_14126A2D0();
    sub_0000000140A808C0(g_00000001417DD150, 6221);
    InternalRegisterGeneratedFile("bgs/low/pb/client/account_service.proto", (void (*)(void*, void*))&sub_000000014120CE00);
    default_instance_ = (Message*)new Object1_14120D8E0;
    g_0000000141E0FEC0 = (Message*)new Object2_14120D8E0;
    g_0000000141E0FF18 = (Message*)new Object3_14120D8E0;
    g_0000000141E0FED0 = (void*)new Object4_14120D8E0;
    g_0000000141E0FEE0 = (void*)new Object5_14120D8E0;
    g_0000000141E0FEE8 = (Message*)new Object6_14120D8E0;
    g_0000000141E0FF40 = (Message*)new Object7_14120D8E0;
    g_0000000141E0FE68 = (Message*)new Object8_14120D8E0;
    g_0000000141E0FF00 = (void*)new Object9_14120D8E0;
    g_0000000141E0FEB8 = (Message_141212210*)new Object10_14120D8E0;
    g_0000000141E0FE70 = (Message*)new Object11_14120D8E0;
    g_0000000141E0FF20 = (Message*)new Object12_14120D8E0;
    g_0000000141E0FE98 = (void*)new Object13_14120D8E0;
    g_0000000141E0FE90 = (Message*)new Object14_14120D8E0;
    g_0000000141E0FF10 = (Message*)new Object15_14120D8E0;
    g_0000000141E0FEF8 = (void*)new Object16_14120D8E0;
    g_0000000141E0FE80 = (IProvider*)new Object17_14120D8E0;
    g_0000000141E0FF08 = (Message*)new Object18_14120D8E0;
    g_0000000141E0FE88 = (IProvider*)new Object19_14120D8E0;
    g_0000000141E0FEA0 = (Message*)new Object20_14120D8E0;
    g_0000000141E0FEC8 = (void*)new Object21_14120D8E0;
    g_0000000141E0FE78 = (Message*)new Object22_14120D8E0;
    g_0000000141E0FF30 = (IProvider*)new Object23_14120D8E0;
    g_0000000141E0FED8 = (Message*)new Object24_14120D8E0;
    g_0000000141E0FEA8 = (IProvider*)new Object25_14120D8E0;
    g_0000000141E0FF28 = (Message*)new Object26_14120D8E0;
    g_0000000141E0FEB0 = (Message*)new Object27_14120D8E0;
    g_0000000141E0FEF0 = (Message_141219DB0*)new Object28_14120D8E0;
    g_0000000141E0FF38 = (Message*)new Object29_14120D8E0;
    ((Links1_14120D8E0*)default_instance_)->InitAsDefaultInstance();
    ((Links2_14120D8E0*)g_0000000141E0FEC0)->InitAsDefaultInstance();
    ((Links3_14120D8E0*)g_0000000141E0FF18)->InitAsDefaultInstance();
    ((Links4_14120D8E0*)g_0000000141E0FEE8)->InitAsDefaultInstance();
    ((Links5_14120D8E0*)g_0000000141E0FF40)->InitAsDefaultInstance();
    ((Links6_14120D8E0*)g_0000000141E0FE68)->InitAsDefaultInstance();
    ((Links7_14120D8E0*)g_0000000141E0FEB8)->InitAsDefaultInstance();
    ((Links8_14120D8E0*)g_0000000141E0FE70)->InitAsDefaultInstance();
    ((Links9_14120D8E0*)g_0000000141E0FF20)->InitAsDefaultInstance();
    ((Links10_14120D8E0*)g_0000000141E0FE90)->InitAsDefaultInstance();
    ((Links11_14120D8E0*)g_0000000141E0FF10)->InitAsDefaultInstance();
    ((Links12_14120D8E0*)g_0000000141E0FEF8)->InitAsDefaultInstance();
    ((Links13_14120D8E0*)g_0000000141E0FE80)->InitAsDefaultInstance();
    ((Links14_14120D8E0*)g_0000000141E0FF08)->InitAsDefaultInstance();
    ((Links15_14120D8E0*)g_0000000141E0FE88)->InitAsDefaultInstance();
    ((Links16_14120D8E0*)g_0000000141E0FEA0)->InitAsDefaultInstance();
    ((Links17_14120D8E0*)g_0000000141E0FE78)->InitAsDefaultInstance();
    ((Links18_14120D8E0*)g_0000000141E0FF30)->InitAsDefaultInstance();
    ((Links19_14120D8E0*)g_0000000141E0FED8)->InitAsDefaultInstance();
    ((Links20_14120D8E0*)g_0000000141E0FEA8)->InitAsDefaultInstance();
    ((Links21_14120D8E0*)g_0000000141E0FF28)->InitAsDefaultInstance();
    ((Links22_14120D8E0*)g_0000000141E0FEB0)->InitAsDefaultInstance();
    ((Links23_14120D8E0*)g_0000000141E0FEF0)->InitAsDefaultInstance();
    ((Links24_14120D8E0*)g_0000000141E0FF38)->InitAsDefaultInstance();
    sub_0000000140A6C280((void (*)())&sub_000000014120D3D0);
}
