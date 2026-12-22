// The generated registration of one protobuf file: checks that the library is starting up, registers the encoded
// file and its messages, builds the default instances and links them. Written by a generator from the disassembly.
#include "D2R/Allocator.h"
#include <cstring>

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

#define GOOGLE_CHECK_NE(A, B) GOOGLE_CHECK((A) != (B))
#define GOOGLE_CHECK(EXPRESSION) \
    (EXPRESSION) ? (void)0 : LogFinisher_ProtoMerge() = LogMessage_ProtoMerge(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

namespace google { namespace protobuf { namespace internal {
extern bool g_0000000141DEAADA;   // 0x0000000141DEAADA
extern bool g_0000000141DEAADB;   // 0x0000000141DEAADB
inline bool IsStartupProtobufLibraryStarted() { return g_0000000141DEAADA; }
inline bool IsStartupProtobufLibraryComplete() { return g_0000000141DEAADB; }
} } }

struct sub_00000001411B75D0_Msg;
struct Message;
struct ProtoString_1413B9650;
struct Default_1411BB4E0;
struct Message_141E0FAA8;
struct Object_141177760;
struct Msg_00000001412A2150;
struct Defaults_1412A38D0;
struct Constructed_1411B75D0;
struct Message_141E0FAD0;
struct Message_141E0FAB8;
struct Message_141E0FAE8;
struct Message_141E0FAC8;
struct Message_141E0FB18;
struct Message_141E0FB28;
struct Message_141E0FB40;
struct Message_141E0FAF8;
struct Message_141E0FB50;
struct Message_141E0FB48;
struct Message_141E0FB38;
struct Message_141E0FAC0;
struct Message_141E0FB10;
struct Message_141E0FAE0;
struct Object_1412A18B0;
struct Object_1412A3050;
struct Constructed_1411B75D0
{
    Constructed_1411B75D0();   // 0x00000001411B75D0
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x60];
};
struct Message_141E0FAD0
{
    static Message* default_instance_;   // 0x0000000141E0FAD0
};
struct Message_141E0FAB8
{
    static Message* default_instance_;   // 0x0000000141E0FAB8
};
struct Message_141E0FAE8
{
    static Message* default_instance_;   // 0x0000000141E0FAE8
};
struct Message_141E0FAC8
{
    static Message* default_instance_;   // 0x0000000141E0FAC8
};
struct Default_1411BB4E0
{
    static Default_1411BB4E0* default_instance_;   // 0x0000000141E0FB20
};
struct Message_141E0FB18
{
    static Message* default_instance_;   // 0x0000000141E0FB18
};
struct Message_141E0FAA8
{
    static Message_141E0FAA8* default_instance_;   // 0x0000000141E0FAA8
};
struct Message_141E0FB28
{
    static Message* default_instance_;   // 0x0000000141E0FB28
};
struct Message_141E0FB40
{
    static Message* default_instance_;   // 0x0000000141E0FB40
};
struct Message_141E0FAF8
{
    static Message* default_instance_;   // 0x0000000141E0FAF8
};
struct Message_141E0FB50
{
    static Message* default_instance_;   // 0x0000000141E0FB50
};
struct Message_141E0FB48
{
    static Message* default_instance_;   // 0x0000000141E0FB48
};
struct Message_141E0FB38
{
    static Message* default_instance_;   // 0x0000000141E0FB38
};
struct Message_141E0FAC0
{
    static Message* default_instance_;   // 0x0000000141E0FAC0
};
struct Message_141E0FB10
{
    static Message* default_instance_;   // 0x0000000141E0FB10
};
struct Message_141E0FAE0
{
    static Message* default_instance_;   // 0x0000000141E0FAE0
};
struct Object_141177760
{
    static Object_141177760* default_instance_;   // 0x0000000141E0F938
};
struct Object_1412A18B0
{
    static Msg_00000001412A2150* default_instance_;   // 0x0000000141E10460
};
struct Object_1412A3050
{
    static Defaults_1412A38D0* default_instance_;   // 0x0000000141E10450
};
void sub_0000000141173F50();   // 0x0000000141173F50
void sub_000000014126A2D0();   // 0x000000014126A2D0
void sub_00000001412A0470();   // 0x00000001412A0470
extern const char g_00000001417D0150[];   // 0x00000001417D0150
void sub_00000001411B6060(void* p1, void* p2);   // 0x00000001411B6060
extern const char g_00000001417D2428[];   // 0x00000001417D2428
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
// file-local here: the link knew that nobody takes the address of a default instance pointer
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_0000000141E0FAB0;   // 0x0000000141E0FAB0
extern void* g_00000001417D1FE8[];   // 0x00000001417D1FE8
extern void* g_00000001417D1C58[];   // 0x00000001417D1C58
extern const char g_00000001417D21B0[];   // 0x00000001417D21B0
extern const char g_00000001417D1B28[];   // 0x00000001417D1B28
extern const char g_00000001417D1EB8[];   // 0x00000001417D1EB8
extern void* g_0000000141E0FAD8;   // 0x0000000141E0FAD8
extern const char g_00000001417D2080[];   // 0x00000001417D2080
extern void* g_0000000141E0FB30;   // 0x0000000141E0FB30
extern const char g_00000001417D1A90[];   // 0x00000001417D1A90
extern void* g_00000001417D22E0[];   // 0x00000001417D22E0
extern const char g_00000001417D1888[];   // 0x00000001417D1888
extern const char g_00000001417D1920[];   // 0x00000001417D1920
extern void* g_0000000141E0FB08;   // 0x0000000141E0FB08
extern const char g_00000001417D1E20[];   // 0x00000001417D1E20
extern void* g_0000000141E0FB00;   // 0x0000000141E0FB00
extern const char g_00000001417D1758[];   // 0x00000001417D1758
extern void* g_0000000141E0FAF0;   // 0x0000000141E0FAF0
extern const char g_00000001417D1CF0[];   // 0x00000001417D1CF0
extern const char g_00000001417D2248[];   // 0x00000001417D2248
extern const char g_00000001417D2378[];   // 0x00000001417D2378
extern const char g_00000001417D19B8[];   // 0x00000001417D19B8
extern const char g_00000001417D2118[];   // 0x00000001417D2118
extern const char g_00000001417D1F50[];   // 0x00000001417D1F50
extern const char g_00000001417D1D88[];   // 0x00000001417D1D88
extern const char g_00000001417D17F0[];   // 0x00000001417D17F0
extern void* g_141E10470;   // 0x0000000141E10470
extern void* g_0000000141E0F8E0;   // 0x0000000141E0F8E0
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_00000001411B64D0();   // 0x00000001411B64D0

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object2_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    int n20;
    char pad24[0x4];
    Object2_1411B68B0()
    {
        pVtbl = g_00000001417D2428;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        n20 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object3_1411B68B0()
    {
        pVtbl = g_00000001417D1FE8;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p28 = (void*)pEmpty;
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object4_1411B68B0()
    {
        pVtbl = g_00000001417D1C58;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    bool n28;
    char pad29[0x7];
    Object5_1411B68B0()
    {
        pVtbl = g_00000001417D21B0;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p18 = nullptr;
        n28 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    int n30;
    char pad34[0x4];
    int n38;
    char pad3C[0x4];
    Object6_1411B68B0()
    {
        pVtbl = g_00000001417D1B28;
        p08 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        n38 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object7_1411B68B0()
    {
        pVtbl = g_00000001417D1EB8;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object8_1411B68B0()
    {
        pVtbl = g_00000001417D2080;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    bool n20;
    char pad21[0x7];
    Object9_1411B68B0()
    {
        pVtbl = g_00000001417D1A90;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        n20 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object10_1411B68B0()
    {
        pVtbl = g_00000001417D22E0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object11_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object11_1411B68B0()
    {
        pVtbl = g_00000001417D1888;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object12_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object12_1411B68B0()
    {
        pVtbl = g_00000001417D1920;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object13_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object13_1411B68B0()
    {
        pVtbl = g_00000001417D1E20;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object14_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object14_1411B68B0()
    {
        pVtbl = g_00000001417D1758;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object15_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object15_1411B68B0()
    {
        pVtbl = g_00000001417D1CF0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object16_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object16_1411B68B0()
    {
        pVtbl = g_00000001417D2248;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object17_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    int n38;
    char pad3C[0x4];
    Object17_1411B68B0()
    {
        pVtbl = g_00000001417D2378;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p28 = (void*)pEmpty;
        p30 = (void*)pEmpty;
        p18 = nullptr;
        n38 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object18_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object18_1411B68B0()
    {
        pVtbl = g_00000001417D19B8;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p18 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object19_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object19_1411B68B0()
    {
        pVtbl = g_00000001417D2118;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p18 = nullptr;
        n28 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object20_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object20_1411B68B0()
    {
        pVtbl = g_00000001417D1F50;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p18 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object21_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    int n38;
    char pad3C[0x4];
    Object21_1411B68B0()
    {
        pVtbl = g_00000001417D1D88;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p18 = nullptr;
        n38 = 0;
        p28 = nullptr;
        p30 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object22_1411B68B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object22_1411B68B0()
    {
        pVtbl = g_00000001417D17F0;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p18 = nullptr;
        n28 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Object_141177760::default_instance_ == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)Object_141177760::default_instance_;
        if (g_141E10470 == nullptr)
            sub_00000001412A0470();
        *(void**)((char*)this + 0x48) = (void*)g_141E10470;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Object_141177760::default_instance_ == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)Object_141177760::default_instance_;
        if (g_141E10470 == nullptr)
            sub_00000001412A0470();
        *(void**)((char*)this + 0x20) = (void*)g_141E10470;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Object_141177760::default_instance_ == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)Object_141177760::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links7_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Object_1412A18B0::default_instance_ == nullptr)
            sub_00000001412A0470();
        *(void**)((char*)this + 0x20) = (void*)Object_1412A18B0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links8_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links9_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links10_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Object_1412A3050::default_instance_ == nullptr)
            sub_00000001412A0470();
        *(void**)((char*)this + 0x18) = (void*)Object_1412A3050::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links11_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Object_141177760::default_instance_ == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)Object_141177760::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links12_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Object_141177760::default_instance_ == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)Object_141177760::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links13_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Object_141177760::default_instance_ == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)Object_141177760::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links14_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Object_141177760::default_instance_ == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)Object_141177760::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links15_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Object_141177760::default_instance_ == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)Object_141177760::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links16_1411B68B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Object_141177760::default_instance_ == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)Object_141177760::default_instance_;
    }
};

// 0x00000001411B68B0
void protobuf_AddDesc_1411B68B0()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 588 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\session_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 589
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    sub_0000000141173F50();
    sub_000000014126A2D0();
    sub_00000001412A0470();
    sub_0000000140A808C0(g_00000001417D0150, 5475);
    InternalRegisterGeneratedFile("bgs/low/pb/client/session_service.proto", (void (*)(void*, void*))&sub_00000001411B6060);
    Message_141E0FAD0::default_instance_ = (Message*)new Constructed_1411B75D0;
    g_0000000141E0FAB0 = (void*)new Object2_1411B68B0;
    Message_141E0FAB8::default_instance_ = (Message*)new Object3_1411B68B0;
    Message_141E0FAE8::default_instance_ = (Message*)new Object4_1411B68B0;
    Message_141E0FAC8::default_instance_ = (Message*)new Object5_1411B68B0;
    Default_1411BB4E0::default_instance_ = (Default_1411BB4E0*)new Object6_1411B68B0;
    g_0000000141E0FAD8 = (void*)new Object7_1411B68B0;
    g_0000000141E0FB30 = (void*)new Object8_1411B68B0;
    Message_141E0FB18::default_instance_ = (Message*)new Object9_1411B68B0;
    Message_141E0FAA8::default_instance_ = (Message_141E0FAA8*)new Object10_1411B68B0;
    Message_141E0FB28::default_instance_ = (Message*)new Object11_1411B68B0;
    g_0000000141E0FB08 = (void*)new Object12_1411B68B0;
    g_0000000141E0FB00 = (void*)new Object13_1411B68B0;
    g_0000000141E0FAF0 = (void*)new Object14_1411B68B0;
    Message_141E0FB40::default_instance_ = (Message*)new Object15_1411B68B0;
    Message_141E0FAF8::default_instance_ = (Message*)new Object16_1411B68B0;
    Message_141E0FB50::default_instance_ = (Message*)new Object17_1411B68B0;
    Message_141E0FB48::default_instance_ = (Message*)new Object18_1411B68B0;
    Message_141E0FB38::default_instance_ = (Message*)new Object19_1411B68B0;
    Message_141E0FAC0::default_instance_ = (Message*)new Object20_1411B68B0;
    Message_141E0FB10::default_instance_ = (Message*)new Object21_1411B68B0;
    Message_141E0FAE0::default_instance_ = (Message*)new Object22_1411B68B0;
    ((Links1_1411B68B0*)Message_141E0FAD0::default_instance_)->InitAsDefaultInstance();
    ((Links2_1411B68B0*)Message_141E0FAB8::default_instance_)->InitAsDefaultInstance();
    ((Links3_1411B68B0*)Message_141E0FAE8::default_instance_)->InitAsDefaultInstance();
    ((Links4_1411B68B0*)Message_141E0FAC8::default_instance_)->InitAsDefaultInstance();
    ((Links5_1411B68B0*)Default_1411BB4E0::default_instance_)->InitAsDefaultInstance();
    ((Links6_1411B68B0*)Message_141E0FB18::default_instance_)->InitAsDefaultInstance();
    ((Links7_1411B68B0*)Message_141E0FAA8::default_instance_)->InitAsDefaultInstance();
    ((Links8_1411B68B0*)Message_141E0FB28::default_instance_)->InitAsDefaultInstance();
    ((Links9_1411B68B0*)Message_141E0FB40::default_instance_)->InitAsDefaultInstance();
    ((Links10_1411B68B0*)Message_141E0FAF8::default_instance_)->InitAsDefaultInstance();
    ((Links11_1411B68B0*)Message_141E0FB50::default_instance_)->InitAsDefaultInstance();
    ((Links12_1411B68B0*)Message_141E0FB48::default_instance_)->InitAsDefaultInstance();
    ((Links13_1411B68B0*)Message_141E0FB38::default_instance_)->InitAsDefaultInstance();
    ((Links14_1411B68B0*)Message_141E0FAC0::default_instance_)->InitAsDefaultInstance();
    ((Links15_1411B68B0*)Message_141E0FB10::default_instance_)->InitAsDefaultInstance();
    ((Links16_1411B68B0*)Message_141E0FAE0::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_00000001411B64D0);
}
