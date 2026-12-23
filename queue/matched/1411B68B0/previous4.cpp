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
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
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
        sub_000000014005F130((String_140035890*)((void*)&message_), (const char*)((void*)szText), (__int64)(N - 1));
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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x0000000141173F50
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x000000014126A2D0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto();   // 0x00000001412A0470
void* sub_00000001411B6060(void* p1, void* p2);   // 0x00000001411B6060
// file-local: the link knew that no pointer reaches it
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct Object_1411B75D0
{
    char aData[0x60];

    Object_1411B75D0();   // 0x00000001411B75D0
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object1_1411B68B0
{
    virtual void* sub_00000001411B8E40(unsigned int nFlags);   // 0x00000001411B8E40
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    char unk0x24[4];

    Object1_1411B68B0()
    {
        p08 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p18 = g_0000000141DEAF58;
        n20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object2_1411B68B0
{
    virtual void* sub_00000001411B9140(unsigned int nFlags);   // 0x00000001411B9140
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object2_1411B68B0()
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
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object3_1411B68B0
{
    virtual void* sub_00000001411B9A60(unsigned int nFlags);   // 0x00000001411B9A60
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object3_1411B68B0()
    {
        p08 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p20 = g_0000000141DEAF58;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object4_1411B68B0
{
    virtual void* sub_00000001411BA3C0(unsigned int nFlags);   // 0x00000001411BA3C0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    bool b28;                                // 0x28
    char unk0x29[7];

    Object4_1411B68B0()
    {
        p08 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p20 = g_0000000141DEAF58;
        p18 = 0;
        b28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object5_1411B68B0
{
    virtual void* sub_00000001411BAC80(unsigned int nFlags);   // 0x00000001411BAC80
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char unk0x34[4];
    int n38;                                // 0x38
    char unk0x3c[4];

    Object5_1411B68B0()
    {
        p08 = 0;
        p20 = 0;
        n28 = 0;
        n2C = 0;
        n30 = 0;
        nCachedSize = 0;
        p18 = 0;
        n38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object6_1411B68B0
{
    virtual void* sub_00000001411BB590(unsigned int nFlags);   // 0x00000001411BB590
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    char unk0x2c[4];

    Object6_1411B68B0()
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
struct Object7_1411B68B0
{
    virtual void* sub_00000001411BB9E0(unsigned int nFlags);   // 0x00000001411BB9E0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    char unk0x2c[4];

    Object7_1411B68B0()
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
struct Object8_1411B68B0
{
    virtual void* sub_00000001411BBC40(unsigned int nFlags);   // 0x00000001411BBC40
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    bool b20;                                // 0x20
    char unk0x21[7];

    Object8_1411B68B0()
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
struct Object9_1411B68B0
{
    virtual void* sub_00000001411BC2A0(unsigned int nFlags);   // 0x00000001411BC2A0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object9_1411B68B0()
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
struct Object10_1411B68B0
{
    virtual void* sub_00000001411BCA30(unsigned int nFlags);   // 0x00000001411BCA30
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object10_1411B68B0()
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
struct Object11_1411B68B0
{
    virtual void* sub_00000001411BCFC0(unsigned int nFlags);   // 0x00000001411BCFC0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object11_1411B68B0()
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
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object12_1411B68B0
{
    virtual void* sub_00000001411BD2B0(unsigned int nFlags);   // 0x00000001411BD2B0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object12_1411B68B0()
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
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object13_1411B68B0
{
    virtual void* sub_00000001411BD9A0(unsigned int nFlags);   // 0x00000001411BD9A0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object13_1411B68B0()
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
struct Object14_1411B68B0
{
    virtual void* sub_00000001411BDC90(unsigned int nFlags);   // 0x00000001411BDC90
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object14_1411B68B0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object15_1411B68B0
{
    virtual void* sub_00000001411BE0D0(unsigned int nFlags);   // 0x00000001411BE0D0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object15_1411B68B0()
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
struct Object16_1411B68B0
{
    virtual void* sub_00000001411BE7C0(unsigned int nFlags);   // 0x00000001411BE7C0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    int n38;                                // 0x38
    char unk0x3c[4];

    Object16_1411B68B0()
    {
        p08 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p20 = g_0000000141DEAF58;
        p28 = g_0000000141DEAF58;
        p30 = g_0000000141DEAF58;
        p18 = 0;
        n38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object17_1411B68B0
{
    virtual void* sub_00000001411BF3F0(unsigned int nFlags);   // 0x00000001411BF3F0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object17_1411B68B0()
    {
        p08 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p20 = g_0000000141DEAF58;
        p18 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object18_1411B68B0
{
    virtual void* sub_00000001411BFD80(unsigned int nFlags);   // 0x00000001411BFD80
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    char unk0x2c[4];

    Object18_1411B68B0()
    {
        p08 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p20 = g_0000000141DEAF58;
        p18 = 0;
        n28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object19_1411B68B0
{
    virtual void* sub_00000001411C0640(unsigned int nFlags);   // 0x00000001411C0640
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object19_1411B68B0()
    {
        p08 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p20 = g_0000000141DEAF58;
        p18 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object20_1411B68B0
{
    virtual void* sub_00000001411C0FD0(unsigned int nFlags);   // 0x00000001411C0FD0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    int n38;                                // 0x38
    char unk0x3c[4];

    Object20_1411B68B0()
    {
        p08 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p20 = g_0000000141DEAF58;
        p18 = 0;
        n38 = 0;
        p28 = 0;
        p30 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object21_1411B68B0
{
    virtual void* sub_00000001411C1A10(unsigned int nFlags);   // 0x00000001411C1A10
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    char unk0x2c[4];

    Object21_1411B68B0()
    {
        p08 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p20 = g_0000000141DEAF58;
        p18 = 0;
        n28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
void sub_00000001411B64D0();   // 0x00000001411B64D0

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001417D0150[];   // 0x00000001417D0150
static struct Message* default_instance_;   // 0x0000000141E0FAD0
static void* g_0000000141E0FAB0;   // 0x0000000141E0FAB0
static struct Message* g_0000000141E0FAB8;   // 0x0000000141E0FAB8
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FAE8;   // 0x0000000141E0FAE8
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FAC8;   // 0x0000000141E0FAC8
// iblis: differs the unit has several default instances
static struct Default_1411BB4E0* g_0000000141E0FB20;   // 0x0000000141E0FB20
// iblis: differs the unit has several default instances
static void* g_0000000141E0FAD8;   // 0x0000000141E0FAD8
static void* g_0000000141E0FB30;   // 0x0000000141E0FB30
static struct Message* g_0000000141E0FB18;   // 0x0000000141E0FB18
// iblis: differs the unit has several default instances
static void* g_0000000141E0FAA8;   // 0x0000000141E0FAA8
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FB28;   // 0x0000000141E0FB28
// iblis: differs the unit has several default instances
static void* g_0000000141E0FB08;   // 0x0000000141E0FB08
static void* RefreshSessionKeyRequest_default_instance_;   // 0x0000000141E0FB00
static void* g_0000000141E0FAF0;   // 0x0000000141E0FAF0
static struct Message* g_0000000141E0FB40;   // 0x0000000141E0FB40
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FAF8;   // 0x0000000141E0FAF8
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FB50;   // 0x0000000141E0FB50
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FB48;   // 0x0000000141E0FB48
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FB38;   // 0x0000000141E0FB38
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FAC0;   // 0x0000000141E0FAC0
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FB10;   // 0x0000000141E0FB10
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E0FAE0;   // 0x0000000141E0FAE0
// iblis: differs the unit has several default instances
static void* g_0000000141E0F938;   // 0x0000000141E0F938
// iblis: differs the unit has several default instances
static void* g_141E10470;   // 0x0000000141E10470
static void* g_0000000141E0F8E0;   // 0x0000000141E0F8E0
static struct Msg_00000001412A2150* g_0000000141E10460;   // 0x0000000141E10460
// iblis: differs the unit has several default instances
static struct Defaults_1412A38D0* g_0000000141E10450;   // 0x0000000141E10450
// iblis: differs the unit has several default instances
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();   // 0x00000001411B68B0

// Points the default instance at the default instances of its message fields.
struct Links1_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F938 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F938;
        if (g_141E10470 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto();
        *(void**)((char*)this + 0x48) = (void*)g_141E10470;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F938 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F938;
        if (g_141E10470 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_141E10470;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F938 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F938;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links7_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E10460 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E10460;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links8_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links9_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links10_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10450 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E10450;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links11_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F938 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F938;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links12_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F938 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F938;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links13_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F938 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F938;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links14_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F938 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F938;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links15_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F938 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F938;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links16_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F938 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F938;
    }
};
extern bool g_0000000141F71A44;   // 0x0000000141F71A44

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x00000001411B68B0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto()
{
    if (g_0000000141F71A44)
        return;
    g_0000000141F71A44 = true;
#line 588 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\session_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 589
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto();
    sub_0000000140A808C0(g_00000001417D0150, 5475);
    InternalRegisterGeneratedFile("bgs/low/pb/client/session_service.proto", (void (*)(void*, void*))&sub_00000001411B6060);
    default_instance_ = (Message*)new Object_1411B75D0;
    g_0000000141E0FAB0 = (void*)new Object1_1411B68B0;
    g_0000000141E0FAB8 = (Message*)new Object2_1411B68B0;
    g_0000000141E0FAE8 = (Message*)new Object3_1411B68B0;
    g_0000000141E0FAC8 = (Message*)new Object4_1411B68B0;
    g_0000000141E0FB20 = (Default_1411BB4E0*)new Object5_1411B68B0;
    g_0000000141E0FAD8 = (void*)new Object6_1411B68B0;
    g_0000000141E0FB30 = (void*)new Object7_1411B68B0;
    g_0000000141E0FB18 = (Message*)new Object8_1411B68B0;
    g_0000000141E0FAA8 = (void*)new Object9_1411B68B0;
    g_0000000141E0FB28 = (Message*)new Object10_1411B68B0;
    g_0000000141E0FB08 = (void*)new Object11_1411B68B0;
    RefreshSessionKeyRequest_default_instance_ = (void*)new Object12_1411B68B0;
    g_0000000141E0FAF0 = (void*)new Object13_1411B68B0;
    g_0000000141E0FB40 = (Message*)new Object14_1411B68B0;
    g_0000000141E0FAF8 = (Message*)new Object15_1411B68B0;
    g_0000000141E0FB50 = (Message*)new Object16_1411B68B0;
    g_0000000141E0FB48 = (Message*)new Object17_1411B68B0;
    g_0000000141E0FB38 = (Message*)new Object18_1411B68B0;
    g_0000000141E0FAC0 = (Message*)new Object19_1411B68B0;
    g_0000000141E0FB10 = (Message*)new Object20_1411B68B0;
    g_0000000141E0FAE0 = (Message*)new Object21_1411B68B0;
    ((Links1_1411B68B0*)default_instance_)->InitAsDefaultInstance();
    ((Links2_1411B68B0*)g_0000000141E0FAB8)->InitAsDefaultInstance();
    ((Links3_1411B68B0*)g_0000000141E0FAE8)->InitAsDefaultInstance();
    ((Links4_1411B68B0*)g_0000000141E0FAC8)->InitAsDefaultInstance();
    ((Links5_1411B68B0*)g_0000000141E0FB20)->InitAsDefaultInstance();
    ((Links6_1411B68B0*)g_0000000141E0FB18)->InitAsDefaultInstance();
    ((Links7_1411B68B0*)g_0000000141E0FAA8)->InitAsDefaultInstance();
    ((Links8_1411B68B0*)g_0000000141E0FB28)->InitAsDefaultInstance();
    ((Links9_1411B68B0*)g_0000000141E0FB40)->InitAsDefaultInstance();
    ((Links10_1411B68B0*)g_0000000141E0FAF8)->InitAsDefaultInstance();
    ((Links11_1411B68B0*)g_0000000141E0FB50)->InitAsDefaultInstance();
    ((Links12_1411B68B0*)g_0000000141E0FB48)->InitAsDefaultInstance();
    ((Links13_1411B68B0*)g_0000000141E0FB38)->InitAsDefaultInstance();
    ((Links14_1411B68B0*)g_0000000141E0FAC0)->InitAsDefaultInstance();
    ((Links15_1411B68B0*)g_0000000141E0FB10)->InitAsDefaultInstance();
    ((Links16_1411B68B0*)g_0000000141E0FAE0)->InitAsDefaultInstance();
    sub_0000000140A6C280((void (*)())&sub_00000001411B64D0);
}
