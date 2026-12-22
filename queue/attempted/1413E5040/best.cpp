// The generated registration of one protobuf file: checks that the library is starting up, 
// builds the default instances and links them. Written by a generator from the disassembly.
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
// Object_1413EAB10::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1413EAA70;
namespace Instance_141E107F0
{
static Message_1413EAA70* default_instance_;   // 0x0000000141E107F0
}

struct IProvider;
struct D2Message14140D830Strc;
struct ProtoString_1413B9650;
struct Message_1413EAA70;
struct Constructed_1413E59F0;
struct Constructed_1413E7110;
struct Constructed_1413EA580;
struct Object_1413EAB10;
struct Constructed_1413E59F0
{
    Constructed_1413E59F0();   // 0x00000001413E59F0
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x50];
};
struct Constructed_1413E7110
{
    Constructed_1413E7110();   // 0x00000001413E7110
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x48];
};
struct Constructed_1413EA580
{
    Constructed_1413EA580();   // 0x00000001413EA580
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x48];
};
void sub_00000001413BCB00();   // 0x00000001413BCB00
// file-local here: the link knew that nobody takes the address of a default instance pointer
static IProvider* g_0000000141E107C8;   // 0x0000000141E107C8
extern const char g_00000001418087C8[];   // 0x00000001418087C8
static IProvider* g_0000000141E107F8;   // 0x0000000141E107F8
extern const char g_0000000141808768[];   // 0x0000000141808768
static IProvider* g_0000000141E107D8;   // 0x0000000141E107D8
extern const char g_0000000141808408[];   // 0x0000000141808408
static IProvider* g_0000000141E10810;   // 0x0000000141E10810
extern const char g_0000000141808948[];   // 0x0000000141808948
static IProvider* g_0000000141E107D0;   // 0x0000000141E107D0
extern const char g_0000000141808648[];   // 0x0000000141808648
static IProvider* g_0000000141E107A8;   // 0x0000000141E107A8
static IProvider* g_0000000141E10830;   // 0x0000000141E10830
extern const char g_0000000141808AC8[];   // 0x0000000141808AC8
static IProvider* g_0000000141E107E8;   // 0x0000000141E107E8
extern const char g_00000001418084C8[];   // 0x00000001418084C8
static IProvider* g_0000000141E10838;   // 0x0000000141E10838
extern const char g_00000001418086A8[];   // 0x00000001418086A8
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
static void* g_0000000141E107C0;   // 0x0000000141E107C0
extern const char g_0000000141808708[];   // 0x0000000141808708
static IProvider* g_0000000141E107E0;   // 0x0000000141E107E0
extern const char g_00000001418088E8[];   // 0x00000001418088E8
static IProvider* g_0000000141E10820;   // 0x0000000141E10820
extern const char g_0000000141808528[];   // 0x0000000141808528
static IProvider* g_0000000141E10808;   // 0x0000000141E10808
extern const char g_0000000141808A68[];   // 0x0000000141808A68
static IProvider* g_0000000141E107B8;   // 0x0000000141E107B8
extern const char g_0000000141808A08[];   // 0x0000000141808A08
static void* g_0000000141E10818;   // 0x0000000141E10818
extern const char g_00000001418089A8[];   // 0x00000001418089A8
static IProvider* g_0000000141E10828;   // 0x0000000141E10828
extern const char g_0000000141808588[];   // 0x0000000141808588
static IProvider* g_0000000141E10800;   // 0x0000000141E10800
extern const char g_0000000141808828[];   // 0x0000000141808828
static IProvider* g_0000000141E107B0;   // 0x0000000141E107B0
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_00000001413E4E90();   // 0x00000001413E4E90
void protobuf_AddDesc_1413E5040();   // 0x00000001413E5040

// A string with a 16-byte inline buffer.
struct LiteString_1413E5040
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1413E5040()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full)
    {
        *pData = 0;
    }
};

struct Object2_1413E5040
{
    const void* pVtbl;
    LiteString_1413E5040 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object2_1413E5040()
        : pVtbl(g_00000001418087C8)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_1413E5040
{
    const void* pVtbl;
    LiteString_1413E5040 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    int n40;
    char pad44[0x4];
    Object3_1413E5040()
        : pVtbl(g_0000000141808768)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        n40 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_1413E5040
{
    const void* pVtbl;
    LiteString_1413E5040 tText08;
    unsigned aHasBits[1];
    int n34;
    int n38;
    char pad3C[0x4];
    Object4_1413E5040()
        : pVtbl(g_0000000141808408)
    {
        
        n34 = 0;
        n38 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_1413E5040
{
    const void* pVtbl;
    LiteString_1413E5040 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object5_1413E5040()
        : pVtbl(g_0000000141808948)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_1413E5040
{
    const void* pVtbl;
    LiteString_1413E5040 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object6_1413E5040()
        : pVtbl(g_0000000141808648)
    {
        
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_1413E5040
{
    const void* pVtbl;
    LiteString_1413E5040 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object8_1413E5040()
        : pVtbl(g_0000000141808AC8)
    {
        
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_1413E5040
{
    const void* pVtbl;
    LiteString_1413E5040 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object9_1413E5040()
        : pVtbl(g_00000001418084C8)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_1413E5040
{
    const void* pVtbl;
    LiteString_1413E5040 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    void* p48;
    Object10_1413E5040()
        : pVtbl(g_00000001418086A8)
    {
        
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        p40 = (void*)pEmpty;
        p48 = (void*)pEmpty;
        p38 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object11_1413E5040
{
    const void* pVtbl;
    LiteString_1413E5040 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    int n48;
    char pad4C[0x4];
    int n50;
    char pad54[0x4];
    Object11_1413E5040()
        : pVtbl(g_0000000141808708)
    {
        
        p38 = nullptr;
        p40 = nullptr;
        n48 = 0;
        nCachedSize = 0;
        n50 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object12_1413E5040
{
    const void* pVtbl;
    LiteString_1413E5040 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object12_1413E5040()
        : pVtbl(g_00000001418088E8)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object13_1413E5040
{
    const void* pVtbl;
    LiteString_1413E5040 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object13_1413E5040()
        : pVtbl(g_0000000141808528)
    {
        
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object14_1413E5040
{
    const void* pVtbl;
    LiteString_1413E5040 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object14_1413E5040()
        : pVtbl(g_0000000141808A68)
    {
        
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object15_1413E5040
{
    const void* pVtbl;
    LiteString_1413E5040 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    void* p48;
    void* p50;
    int n58;
    char pad5C[0x4];
    int n60;
    char pad64[0x4];
    Object15_1413E5040()
        : pVtbl(g_0000000141808A08)
    {
        
        p48 = nullptr;
        p50 = nullptr;
        n58 = 0;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        p40 = (void*)pEmpty;
        n60 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object16_1413E5040
{
    const void* pVtbl;
    LiteString_1413E5040 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    int n48;
    char pad4C[0x4];
    Object16_1413E5040()
        : pVtbl(g_00000001418089A8)
    {
        
        p38 = nullptr;
        p40 = nullptr;
        n48 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object18_1413E5040
{
    const void* pVtbl;
    LiteString_1413E5040 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    int n48;
    char pad4C[0x4];
    Object18_1413E5040()
        : pVtbl(g_0000000141808588)
    {
        
        p38 = nullptr;
        p40 = nullptr;
        n48 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object19_1413E5040
{
    const void* pVtbl;
    LiteString_1413E5040 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object19_1413E5040()
        : pVtbl(g_0000000141808828)
    {
        
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1413E5040
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10818 == nullptr)
            protobuf_AddDesc_1413E5040();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141E10818;
    }
};

// 0x00000001413E5040
void protobuf_AddDesc_1413E5040()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 54 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\character.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 55
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    sub_00000001413BCB00();
    g_0000000141E107C8 = (IProvider*)new Constructed_1413E59F0;
    g_0000000141E107F8 = (IProvider*)new Object2_1413E5040;
    g_0000000141E107D8 = (IProvider*)new Object3_1413E5040;
    g_0000000141E10810 = (IProvider*)new Object4_1413E5040;
    g_0000000141E107D0 = (IProvider*)new Object5_1413E5040;
    g_0000000141E107A8 = (IProvider*)new Object6_1413E5040;
    g_0000000141E10830 = (IProvider*)new Constructed_1413E7110;
    g_0000000141E107E8 = (IProvider*)new Object8_1413E5040;
    g_0000000141E10838 = (IProvider*)new Object9_1413E5040;
    g_0000000141E107C0 = (void*)new Object10_1413E5040;
    g_0000000141E107E0 = (IProvider*)new Object11_1413E5040;
    g_0000000141E10820 = (IProvider*)new Object12_1413E5040;
    g_0000000141E10808 = (IProvider*)new Object13_1413E5040;
    g_0000000141E107B8 = (IProvider*)new Object14_1413E5040;
    g_0000000141E10818 = (void*)new Object15_1413E5040;
    g_0000000141E10828 = (IProvider*)new Object16_1413E5040;
    Instance_141E107F0::default_instance_ = (Message_1413EAA70*)new Constructed_1413EA580;
    g_0000000141E10800 = (IProvider*)new Object18_1413E5040;
    g_0000000141E107B0 = (IProvider*)new Object19_1413E5040;
    ((Links1_1413E5040*)Instance_141E107F0::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_00000001413E4E90);
}
