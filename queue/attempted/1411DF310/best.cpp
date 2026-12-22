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
void sub_000000014119BDC0();   // 0x000000014119BDC0
void protobuf_AddDesc_14126A2D0();   // 0x000000014126A2D0
void protobuf_AddDesc_1412A63B0();   // 0x00000001412A63B0
void sub_00000001412A44F0();   // 0x00000001412A44F0
void protobuf_AddDesc_1412A6DD0();   // 0x00000001412A6DD0
void* sub_00000001411DE4E0(void* p1, void* p2);   // 0x00000001411DE4E0
// file-local: the link knew that no pointer reaches it
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct Object1_1411DF310
{
    virtual void* sub_00000001411E0E30(unsigned int nFlags);   // 0x00000001411E0E30
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object1_1411DF310()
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
struct Object2_1411DF310
{
    virtual void* sub_00000001411E1910(unsigned int nFlags);   // 0x00000001411E1910
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object2_1411DF310()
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
struct Object3_1411DF310
{
    virtual void* sub_00000001411E2040(unsigned int nFlags);   // 0x00000001411E2040
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    char unk0x2c[4];

    Object3_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        n28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object4_1411DF310
{
    virtual void* sub_00000001411E2AC0(unsigned int nFlags);   // 0x00000001411E2AC0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object4_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object5_1411DF310
{
    virtual void* sub_00000001411E3120(unsigned int nFlags);   // 0x00000001411E3120
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object5_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object6_1411DF310
{
    virtual void* sub_00000001411E3C10(unsigned int nFlags);   // 0x00000001411E3C10
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    char unk0x2c[4];
    void* p30;                                // 0x30

    Object6_1411DF310()
    {
        p08 = 0;
        p18 = 0;
        n20 = 0;
        n24 = 0;
        n28 = 0;
        nCachedSize = 0;
        p30 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object7_1411DF310
{
    virtual void* sub_00000001411E4380(unsigned int nFlags);   // 0x00000001411E4380
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object7_1411DF310()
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
struct Object8_1411DF310
{
    virtual void* sub_00000001411E4E30(unsigned int nFlags);   // 0x00000001411E4E30
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object8_1411DF310()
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
struct Object9_1411DF310
{
    virtual void* sub_00000001411E5550(unsigned int nFlags);   // 0x00000001411E5550
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object9_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object10_1411DF310
{
    virtual void* sub_00000001411E59F0(unsigned int nFlags);   // 0x00000001411E59F0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object10_1411DF310()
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
struct Object11_1411DF310
{
    virtual void* sub_00000001411E5F70(unsigned int nFlags);   // 0x00000001411E5F70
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

    Object11_1411DF310()
    {
        p08 = 0;
        p28 = 0;
        n30 = 0;
        n34 = 0;
        n38 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object12_1411DF310
{
    virtual void* sub_00000001411E6850(unsigned int nFlags);   // 0x00000001411E6850
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    char unk0x2c[4];

    Object12_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        n28 = 1;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object13_1411DF310
{
    virtual void* sub_00000001411E7150(unsigned int nFlags);   // 0x00000001411E7150
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object13_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object14_1411DF310
{
    virtual void* sub_00000001411E7ED0(unsigned int nFlags);   // 0x00000001411E7ED0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    char unk0x2c[4];

    Object14_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        n28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object15_1411DF310
{
    virtual void* sub_00000001411E87C0(unsigned int nFlags);   // 0x00000001411E87C0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object15_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object16_1411DF310
{
    virtual void* sub_00000001411E9250(unsigned int nFlags);   // 0x00000001411E9250
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object16_1411DF310()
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
struct Object17_1411DF310
{
    virtual void* sub_00000001411E9970(unsigned int nFlags);   // 0x00000001411E9970
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object17_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object18_1411DF310
{
    virtual void* sub_00000001411EA400(unsigned int nFlags);   // 0x00000001411EA400
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object18_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object19_1411DF310
{
    virtual void* sub_00000001411EAC00(unsigned int nFlags);   // 0x00000001411EAC00
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object19_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object20_1411DF310
{
    virtual void* sub_00000001411EB690(unsigned int nFlags);   // 0x00000001411EB690
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object20_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object21_1411DF310
{
    virtual void* sub_00000001411EBD30(unsigned int nFlags);   // 0x00000001411EBD30
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object21_1411DF310()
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
struct Object22_1411DF310
{
    virtual void* sub_00000001411EC840(unsigned int nFlags);   // 0x00000001411EC840
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object22_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object23_1411DF310
{
    virtual void* sub_00000001411ED1E0(unsigned int nFlags);   // 0x00000001411ED1E0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object23_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object24_1411DF310
{
    virtual void* sub_00000001411ED980(unsigned int nFlags);   // 0x00000001411ED980
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object24_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object25_1411DF310
{
    virtual void* sub_00000001411EDF60(unsigned int nFlags);   // 0x00000001411EDF60
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object25_1411DF310()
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
struct Object26_1411DF310
{
    virtual void* sub_00000001411EE8D0(unsigned int nFlags);   // 0x00000001411EE8D0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    char unk0x2c[4];

    Object26_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        n28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object27_1411DF310
{
    virtual void* sub_00000001411EF040(unsigned int nFlags);   // 0x00000001411EF040
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object27_1411DF310()
    {
        p08 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p18 = g_0000000141DEAF58;
        p20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object28_1411DF310
{
    virtual void* sub_00000001411EF9E0(unsigned int nFlags);   // 0x00000001411EF9E0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30

    Object28_1411DF310()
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
struct Object29_1411DF310
{
    virtual void* sub_00000001411F0540(unsigned int nFlags);   // 0x00000001411F0540
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    void* p38;                                // 0x38
    int n40;                                // 0x40
    char unk0x44[4];

    Object29_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        p30 = 0;
        n40 = 0;
        p38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object30_1411DF310
{
    virtual void* sub_00000001411F1140(unsigned int nFlags);   // 0x00000001411F1140
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30

    Object30_1411DF310()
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
struct Object31_1411DF310
{
    virtual void* sub_00000001411F1B80(unsigned int nFlags);   // 0x00000001411F1B80
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    char unk0x44[4];

    Object31_1411DF310()
    {
        p08 = 0;
        p30 = 0;
        n38 = 0;
        n3C = 0;
        n40 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object32_1411DF310
{
    virtual void* sub_00000001411F2600(unsigned int nFlags);   // 0x00000001411F2600
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    char unk0x44[4];

    Object32_1411DF310()
    {
        p08 = 0;
        p30 = 0;
        n38 = 0;
        n3C = 0;
        n40 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object33_1411DF310
{
    virtual void* sub_00000001411F2F80(unsigned int nFlags);   // 0x00000001411F2F80
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    int n30;                                // 0x30
    char unk0x34[4];

    Object33_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        n30 = 1;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object34_1411DF310
{
    virtual void* sub_00000001411F39F0(unsigned int nFlags);   // 0x00000001411F39F0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30

    Object34_1411DF310()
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
struct Object35_1411DF310
{
    virtual void* sub_00000001411F46C0(unsigned int nFlags);   // 0x00000001411F46C0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    void* p38;                                // 0x38
    int n40;                                // 0x40
    char unk0x44[4];

    Object35_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        p30 = 0;
        p38 = 0;
        n40 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object36_1411DF310
{
    virtual void* sub_00000001411F52D0(unsigned int nFlags);   // 0x00000001411F52D0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30

    Object36_1411DF310()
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
struct Object37_1411DF310
{
    virtual void* sub_00000001411F5D70(unsigned int nFlags);   // 0x00000001411F5D70
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    int n38;                                // 0x38
    char unk0x3c[4];

    Object37_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        p30 = 0;
        n38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object38_1411DF310
{
    virtual void* sub_00000001411F6890(unsigned int nFlags);   // 0x00000001411F6890
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object38_1411DF310()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
void sub_0000000141173F50();   // 0x0000000141173F50
void sub_00000001411DEC70();   // 0x00000001411DEC70

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001417D5D70[];   // 0x00000001417D5D70
static void* default_instance_;   // 0x0000000141E0FCF0
static struct Message* g_0000000141E0FD68;   // 0x0000000141E0FD68
// iblis: differs the unit has several default instances
static struct Message1411E2A20* g_0000000141E0FD70;   // 0x0000000141E0FD70
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FD20;   // 0x0000000141E0FD20
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FD98;   // 0x0000000141E0FD98
// iblis: differs the unit has several default instances
static struct Message_1411DEC70* g_0000000141E0FD30;   // 0x0000000141E0FD30
static struct Message* g_0000000141E0FD48;   // 0x0000000141E0FD48
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FD08;   // 0x0000000141E0FD08
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FCD0;   // 0x0000000141E0FCD0
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FD78;   // 0x0000000141E0FD78
// iblis: differs the unit has several default instances
static struct Message1411E5FD0* g_0000000141E0FDB0;   // 0x0000000141E0FDB0
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FD60;   // 0x0000000141E0FD60
// iblis: differs the unit has several default instances
static struct Owner_1411E7E30* g_0000000141E0FD10;   // 0x0000000141E0FD10
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FD90;   // 0x0000000141E0FD90
// iblis: differs the unit has several default instances
static struct Message_1411E8820* g_0000000141E0FD88;   // 0x0000000141E0FD88
// iblis: differs the unit has several default instances
static struct Message_1411E92B0* g_0000000141E0FD28;   // 0x0000000141E0FD28
// iblis: differs the unit has several default instances
static struct Message_1411E99D0* g_0000000141E0FDA0;   // 0x0000000141E0FDA0
// iblis: differs the unit has several default instances
static struct Message_1411EA460* g_0000000141E0FD40;   // 0x0000000141E0FD40
// iblis: differs the unit has several default instances
static void* g_0000000141E0FD50;   // 0x0000000141E0FD50
// iblis: differs the unit has several default instances
static void* g_0000000141E0FCF8;   // 0x0000000141E0FCF8
// iblis: differs the unit has several default instances
static struct Message_1411EBD90* g_0000000141E0FD80;   // 0x0000000141E0FD80
// iblis: differs the unit has several default instances
static struct Message_1411EC8A0* g_0000000141E0FD38;   // 0x0000000141E0FD38
// iblis: differs the unit has several default instances
static struct Message_1411ED240* g_0000000141E0FDA8;   // 0x0000000141E0FDA8
// iblis: differs the unit has several default instances
static struct Message_1411ED9E0* g_0000000141E0FD58;   // 0x0000000141E0FD58
// iblis: differs the unit has several default instances
static struct Message_1411EDFC0* g_0000000141E0FD18;   // 0x0000000141E0FD18
// iblis: differs the unit has several default instances
static struct Message_1411EE930* g_0000000141E0FD00;   // 0x0000000141E0FD00
// iblis: differs the unit has several default instances
static struct Message_1411EF600* g_0000000141E0FCB0;   // 0x0000000141E0FCB0
// iblis: differs the unit has several default instances
static struct IProvider* g_0000000141E0FC98;   // 0x0000000141E0FC98
// iblis: differs the unit has several default instances
static struct IProvider* g_0000000141E0FCA0;   // 0x0000000141E0FCA0
// iblis: differs the unit has several default instances
static struct Message1411F1A90* g_0000000141E0FC88;   // 0x0000000141E0FC88
// iblis: differs the unit has several default instances
static struct Message_1411F1BE0* g_0000000141E0FCD8;   // 0x0000000141E0FCD8
// iblis: differs the unit has several default instances
static struct Message1411F2EC0* g_0000000141E0FCE8;   // 0x0000000141E0FCE8
// iblis: differs the unit has several default instances
static void* g_0000000141E0FCC8;   // 0x0000000141E0FCC8
// iblis: differs the unit has several default instances
static struct Message1411F45D0* g_0000000141E0FCE0;   // 0x0000000141E0FCE0
// iblis: differs the unit has several default instances
static struct Message1411F51E0* g_0000000141E0FCB8;   // 0x0000000141E0FCB8
// iblis: differs the unit has several default instances
static struct Message1411F5C80* g_0000000141E0FC90;   // 0x0000000141E0FC90
// iblis: differs the unit has several default instances
static struct Message_1411F5DD0* g_0000000141E0FCC0;   // 0x0000000141E0FCC0
// iblis: differs the unit has several default instances
static struct Message_1411F68F0* g_0000000141E0FCA8;   // 0x0000000141E0FCA8
// iblis: differs the unit has several default instances
static void* g_0000000141E0F8E0;   // 0x0000000141E0F8E0
static struct Settings_1411A1450* g_0000000141E0FA20;   // 0x0000000141E0FA20
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0F9B8;   // 0x0000000141E0F9B8
// iblis: differs the unit has several default instances
static struct Object_1411A67E0* g_0000000141E0F9E0;   // 0x0000000141E0F9E0
// iblis: differs the unit has several default instances
static struct Message_1411A2150* g_0000000141E0FA30;   // 0x0000000141E0FA30
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FA08;   // 0x0000000141E0FA08
// iblis: differs the unit has several default instances
static void* g_0000000141E0FA10;   // 0x0000000141E0FA10
static struct Message* g_0000000141E0FA38;   // 0x0000000141E0FA38
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0F9D8;   // 0x0000000141E0F9D8
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0F9C8;   // 0x0000000141E0F9C8
// iblis: differs the unit has several default instances
static struct Message_1411A8B20* g_0000000141E0FA40;   // 0x0000000141E0FA40
// iblis: differs the unit has several default instances
static struct Message1411AB810* g_0000000141E0FA18;   // 0x0000000141E0FA18
// iblis: differs the unit has several default instances
static void* g_0000000141DDCE70;   // 0x0000000141E10498
static struct Message* g_0000000141E0F9B0;   // 0x0000000141E0F9B0
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0F9D0;   // 0x0000000141E0F9D0
// iblis: differs the unit has several default instances
static struct D2Object140C60CA0Strc* g_0000000141E0F9A8;   // 0x0000000141E0F9A8
// iblis: differs the unit has several default instances
static struct Message1411AC380* g_0000000141E0F9E8;   // 0x0000000141E0F9E8
// iblis: differs the unit has several default instances
void sub_00000001411DF310();   // 0x00000001411DF310

// Points the default instance at the default instances of its message fields.
struct Links1_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0FA20 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0FA20;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F9B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F9B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F9E0 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F9E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0FA30 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0FA30;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0FA08 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0FA08;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links7_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F9B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links8_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F9E0 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F9E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links9_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F9B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links10_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F9B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links11_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F9B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links12_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F9B8;
        if (g_0000000141E0FA10 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0FA10;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links13_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F9B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links14_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F9B8;
        if (g_0000000141E0FA38 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0FA38;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links15_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F9B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links16_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F9B8;
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links17_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F9B8;
        if (g_0000000141E0F9D8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F9D8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links18_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F9B8;
        if (g_0000000141E0F9C8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F9C8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links19_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F9B8;
        if (g_0000000141E0F9C8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F9C8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links20_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0FA40 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0FA40;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links21_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F9B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links22_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F9B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links23_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F9B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links24_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0FA18 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0FA18;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links25_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F9B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links26_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141DDCE70 == nullptr)
            protobuf_AddDesc_1412A6DD0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141DDCE70;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links27_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F9B8;
        if (g_0000000141E0F9B0 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141E0F9B0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links28_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F9B8;
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links29_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F9B8;
        if (g_0000000141E0F9D8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141E0F9D8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links30_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F9B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links31_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F9B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links32_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F9B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links33_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F9B8;
        if (g_0000000141E0F9D0 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141E0F9D0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links34_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F9B8;
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links35_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F9B8;
        if (g_0000000141E0F9A8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141E0F9A8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links36_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9B8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F9B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links37_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F9E8 == nullptr)
            sub_000000014119BDC0();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F9E8;
    }
};
extern bool g_0000000141F71A67;   // 0x0000000141F71A67

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x00000001411DF310
void sub_00000001411DF310()
{
    if (g_0000000141F71A67)
        return;
    g_0000000141F71A67 = true;
#line 981 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\channel_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 982
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    sub_000000014119BDC0();
    protobuf_AddDesc_14126A2D0();
    protobuf_AddDesc_1412A63B0();
    sub_00000001412A44F0();
    protobuf_AddDesc_1412A6DD0();
    sub_0000000140A808C0(g_00000001417D5D70, 13203);
    InternalRegisterGeneratedFile("bgs/low/pb/client/api/client/v2/channel_service.proto", (void (*)(void*, void*))&sub_00000001411DE4E0);
    default_instance_ = (void*)new Object1_1411DF310;
    g_0000000141E0FD68 = (Message*)new Object2_1411DF310;
    g_0000000141E0FD70 = (Message1411E2A20*)new Object3_1411DF310;
    g_0000000141E0FD20 = (Message*)new Object4_1411DF310;
    g_0000000141E0FD98 = (Message*)new Object5_1411DF310;
    g_0000000141E0FD30 = (Message_1411DEC70*)new Object6_1411DF310;
    g_0000000141E0FD48 = (Message*)new Object7_1411DF310;
    g_0000000141E0FD08 = (Message*)new Object8_1411DF310;
    g_0000000141E0FCD0 = (Message*)new Object9_1411DF310;
    g_0000000141E0FD78 = (Message*)new Object10_1411DF310;
    g_0000000141E0FDB0 = (Message1411E5FD0*)new Object11_1411DF310;
    g_0000000141E0FD60 = (Message*)new Object12_1411DF310;
    g_0000000141E0FD10 = (Owner_1411E7E30*)new Object13_1411DF310;
    g_0000000141E0FD90 = (Message*)new Object14_1411DF310;
    g_0000000141E0FD88 = (Message_1411E8820*)new Object15_1411DF310;
    g_0000000141E0FD28 = (Message_1411E92B0*)new Object16_1411DF310;
    g_0000000141E0FDA0 = (Message_1411E99D0*)new Object17_1411DF310;
    g_0000000141E0FD40 = (Message_1411EA460*)new Object18_1411DF310;
    g_0000000141E0FD50 = (void*)new Object19_1411DF310;
    g_0000000141E0FCF8 = (void*)new Object20_1411DF310;
    g_0000000141E0FD80 = (Message_1411EBD90*)new Object21_1411DF310;
    g_0000000141E0FD38 = (Message_1411EC8A0*)new Object22_1411DF310;
    g_0000000141E0FDA8 = (Message_1411ED240*)new Object23_1411DF310;
    g_0000000141E0FD58 = (Message_1411ED9E0*)new Object24_1411DF310;
    g_0000000141E0FD18 = (Message_1411EDFC0*)new Object25_1411DF310;
    g_0000000141E0FD00 = (Message_1411EE930*)new Object26_1411DF310;
    g_0000000141E0FCB0 = (Message_1411EF600*)new Object27_1411DF310;
    g_0000000141E0FC98 = (IProvider*)new Object28_1411DF310;
    g_0000000141E0FCA0 = (IProvider*)new Object29_1411DF310;
    g_0000000141E0FC88 = (Message1411F1A90*)new Object30_1411DF310;
    g_0000000141E0FCD8 = (Message_1411F1BE0*)new Object31_1411DF310;
    g_0000000141E0FCE8 = (Message1411F2EC0*)new Object32_1411DF310;
    g_0000000141E0FCC8 = (void*)new Object33_1411DF310;
    g_0000000141E0FCE0 = (Message1411F45D0*)new Object34_1411DF310;
    g_0000000141E0FCB8 = (Message1411F51E0*)new Object35_1411DF310;
    g_0000000141E0FC90 = (Message1411F5C80*)new Object36_1411DF310;
    g_0000000141E0FCC0 = (Message_1411F5DD0*)new Object37_1411DF310;
    g_0000000141E0FCA8 = (Message_1411F68F0*)new Object38_1411DF310;
    ((Links1_1411DF310*)default_instance_)->InitAsDefaultInstance();
    ((Links2_1411DF310*)g_0000000141E0FD68)->InitAsDefaultInstance();
    ((Links3_1411DF310*)g_0000000141E0FD70)->InitAsDefaultInstance();
    ((Links4_1411DF310*)g_0000000141E0FD20)->InitAsDefaultInstance();
    ((Links5_1411DF310*)g_0000000141E0FD98)->InitAsDefaultInstance();
    ((Links6_1411DF310*)g_0000000141E0FD48)->InitAsDefaultInstance();
    ((Links7_1411DF310*)g_0000000141E0FD08)->InitAsDefaultInstance();
    ((Links8_1411DF310*)g_0000000141E0FCD0)->InitAsDefaultInstance();
    ((Links9_1411DF310*)g_0000000141E0FD78)->InitAsDefaultInstance();
    ((Links10_1411DF310*)g_0000000141E0FDB0)->InitAsDefaultInstance();
    ((Links11_1411DF310*)g_0000000141E0FD60)->InitAsDefaultInstance();
    ((Links12_1411DF310*)g_0000000141E0FD10)->InitAsDefaultInstance();
    ((Links13_1411DF310*)g_0000000141E0FD90)->InitAsDefaultInstance();
    ((Links14_1411DF310*)g_0000000141E0FD88)->InitAsDefaultInstance();
    ((Links15_1411DF310*)g_0000000141E0FD28)->InitAsDefaultInstance();
    ((Links16_1411DF310*)g_0000000141E0FDA0)->InitAsDefaultInstance();
    ((Links17_1411DF310*)g_0000000141E0FD40)->InitAsDefaultInstance();
    ((Links18_1411DF310*)g_0000000141E0FD50)->InitAsDefaultInstance();
    ((Links19_1411DF310*)g_0000000141E0FCF8)->InitAsDefaultInstance();
    ((Links20_1411DF310*)g_0000000141E0FD80)->InitAsDefaultInstance();
    ((Links21_1411DF310*)g_0000000141E0FD38)->InitAsDefaultInstance();
    ((Links22_1411DF310*)g_0000000141E0FDA8)->InitAsDefaultInstance();
    ((Links23_1411DF310*)g_0000000141E0FD58)->InitAsDefaultInstance();
    ((Links24_1411DF310*)g_0000000141E0FD18)->InitAsDefaultInstance();
    ((Links25_1411DF310*)g_0000000141E0FD00)->InitAsDefaultInstance();
    ((Links26_1411DF310*)g_0000000141E0FCB0)->InitAsDefaultInstance();
    ((Links27_1411DF310*)g_0000000141E0FC98)->InitAsDefaultInstance();
    ((Links28_1411DF310*)g_0000000141E0FCA0)->InitAsDefaultInstance();
    ((Links29_1411DF310*)g_0000000141E0FC88)->InitAsDefaultInstance();
    ((Links30_1411DF310*)g_0000000141E0FCD8)->InitAsDefaultInstance();
    ((Links31_1411DF310*)g_0000000141E0FCE8)->InitAsDefaultInstance();
    ((Links32_1411DF310*)g_0000000141E0FCC8)->InitAsDefaultInstance();
    ((Links33_1411DF310*)g_0000000141E0FCE0)->InitAsDefaultInstance();
    ((Links34_1411DF310*)g_0000000141E0FCB8)->InitAsDefaultInstance();
    ((Links35_1411DF310*)g_0000000141E0FC90)->InitAsDefaultInstance();
    ((Links36_1411DF310*)g_0000000141E0FCC0)->InitAsDefaultInstance();
    ((Links37_1411DF310*)g_0000000141E0FCA8)->InitAsDefaultInstance();
    sub_0000000140A6C280((void (*)())&sub_00000001411DEC70);
}
