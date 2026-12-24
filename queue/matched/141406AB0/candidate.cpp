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
struct String_140035890;
struct String_140035890
{
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
};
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
        ((String_140035890*)((void*)&message_))->append((const char*)((void*)szText), (__int64)(N - 1));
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
// Object_14140AEC0::default_instance_, file-local here: the link knew that nobody takes its address
struct IProvider;
namespace Instance_141E108E8
{
static IProvider* default_instance_;   // 0x0000000141E108E8
}
// Object_14140C160::default_instance_, file-local here: the link knew that nobody takes its address
struct IProvider;
namespace Instance_141E108A8
{
static IProvider* default_instance_;   // 0x0000000141E108A8
}

struct ProtoString_1413B9650;
struct IProvider;
struct D2Message14140D830Strc;
struct D2Message14140B300Strc;
struct Object_14140DDB0;
struct Constructed_1414078A0;
struct Constructed_1414094D0;
struct Object_14140A7E0;
struct Object_14140AEC0;
struct Constructed_14140B300;
struct Object_14140C160;
struct Constructed_14140D830;
struct Constructed_14140DC50;
struct Constructed_1414078A0
{
    Constructed_1414078A0();   // 0x00000001414078A0
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x88];
};
struct Constructed_1414094D0
{
    Constructed_1414094D0();   // 0x00000001414094D0
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x48];
};
struct Object_14140A7E0
{
    Object_14140A7E0();   // 0x000000014140A7E0
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x58];
};
struct Constructed_14140B300
{
    Constructed_14140B300();   // 0x000000014140B300
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x50];
};
struct Constructed_14140D830
{
    Constructed_14140D830();   // 0x000000014140D830
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x48];
};
struct Constructed_14140DC50
{
    Constructed_14140DC50();   // 0x000000014140DC50
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x50];
};
void protobuf_AddDesc_rpc_external_2fheader_2eproto();   // 0x00000001413BCB00
extern const char g_000000014180BC98[];   // 0x000000014180BC98
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// file-local here: the link knew that nobody takes the address of a default instance pointer
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
static void* g_0000000141E108C8;   // 0x0000000141E108C8
static void* g_0000000141E10908;   // 0x0000000141E10908
extern const char g_00000001417FF2E0[];   // 0x00000001417FF2E0
static IProvider* g_0000000141E108B8;   // 0x0000000141E108B8
extern const char g_000000014180BBD8[];   // 0x000000014180BBD8
static IProvider* g_0000000141E108B0;   // 0x0000000141E108B0
extern const char g_00000001417FF078[];   // 0x00000001417FF078
static IProvider* g_0000000141E108F0;   // 0x0000000141E108F0
static IProvider* g_0000000141E10900;   // 0x0000000141E10900
extern const char g_000000014180BD58[];   // 0x000000014180BD58
static IProvider* g_0000000141E10930;   // 0x0000000141E10930
extern const char g_000000014180BB78[];   // 0x000000014180BB78
static IProvider* g_0000000141E108D0;   // 0x0000000141E108D0
extern const char g_000000014180BC38[];   // 0x000000014180BC38
static IProvider* g_0000000141E10910;   // 0x0000000141E10910
extern const char g_000000014180BE78[];   // 0x000000014180BE78
static void* g_0000000141E108D8;   // 0x0000000141E108D8
static IProvider* g_0000000141E10918;   // 0x0000000141E10918
extern void* g_000000014180BB18[];   // 0x000000014180BB18
extern const char g_000000014180AFF0[];   // 0x000000014180AFF0
static IProvider* g_0000000141E108F8;   // 0x0000000141E108F8
extern const char g_000000014180BDB8[];   // 0x000000014180BDB8
static IProvider* g_0000000141E10920;   // 0x0000000141E10920
extern const char g_000000014180BCF8[];   // 0x000000014180BCF8
static IProvider* g_0000000141E10928;   // 0x0000000141E10928
static IProvider* g_0000000141E108C0;   // 0x0000000141E108C0
static IProvider* g_0000000141E108E0;   // 0x0000000141E108E0
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_0000000141406910();   // 0x0000000141406910
void protobuf_AddDesc_rpc_external_2fv1_2flobby_2eproto();   // 0x0000000141406AB0

// A string with a 16-byte inline buffer.
struct LiteString_141406AB0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_141406AB0()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full)
    {
        *pData = 0;
    }
};

struct Object1_141406AB0
{
    const void* pVtbl;
    LiteString_141406AB0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    Object1_141406AB0()
        : pVtbl(g_000000014180BC98)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        p40 = (void*)pEmpty;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_141406AB0
{
    const void* pVtbl;
    LiteString_141406AB0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    int n48;
    char pad4C[0x4];
    int n50;
    char pad54[0x4];
    Object3_141406AB0()
        : pVtbl(g_00000001417FF2E0)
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

struct Object4_141406AB0
{
    const void* pVtbl;
    LiteString_141406AB0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object4_141406AB0()
        : pVtbl(g_000000014180BBD8)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_141406AB0
{
    const void* pVtbl;
    LiteString_141406AB0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object5_141406AB0()
        : pVtbl(g_00000001417FF078)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_141406AB0
{
    const void* pVtbl;
    LiteString_141406AB0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    Object7_141406AB0()
        : pVtbl(g_000000014180BD58)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        p40 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_141406AB0
{
    const void* pVtbl;
    LiteString_141406AB0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    Object8_141406AB0()
        : pVtbl(g_000000014180BB78)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        p40 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_141406AB0
{
    const void* pVtbl;
    LiteString_141406AB0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    Object9_141406AB0()
        : pVtbl(g_000000014180BC38)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        p40 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_141406AB0
{
    const void* pVtbl;
    LiteString_141406AB0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    Object10_141406AB0()
        : pVtbl(g_000000014180BE78)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        p40 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object13_141406AB0
{
    const void* pVtbl;
    LiteString_141406AB0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    int n48;
    char pad4C[0x4];
    Object13_141406AB0()
        : pVtbl(g_000000014180BB18)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        p40 = nullptr;
        n48 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object14_141406AB0
{
    const void* pVtbl;
    LiteString_141406AB0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    void* p48;
    int n50;
    char pad54[0x4];
    void* p58;
    void* p60;
    int n68;
    char pad6C[0x4];
    bool n70;
    char pad71[0x3];
    int n74;
    Object14_141406AB0()
        : pVtbl(g_000000014180AFF0)
    {
        
        p40 = nullptr;
        p48 = nullptr;
        n50 = 0;
        p58 = nullptr;
        p60 = nullptr;
        n68 = 0;
        nCachedSize = 0;
        p38 = nullptr;
        n70 = 0;
        n74 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object15_141406AB0
{
    const void* pVtbl;
    LiteString_141406AB0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    void* p48;
    int n50;
    char pad54[0x4];
    Object15_141406AB0()
        : pVtbl(g_000000014180BDB8)
    {
        
        p40 = nullptr;
        p48 = nullptr;
        n50 = 0;
        nCachedSize = 0;
        p38 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object16_141406AB0
{
    const void* pVtbl;
    LiteString_141406AB0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    void* p48;
    int n50;
    char pad54[0x4];
    Object16_141406AB0()
        : pVtbl(g_000000014180BCF8)
    {
        
        p40 = nullptr;
        p48 = nullptr;
        n50 = 0;
        nCachedSize = 0;
        p38 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_141406AB0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E108D8 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2flobby_2eproto();
        *(void**)((char*)this + 0x48) = (void*)g_0000000141E108D8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_141406AB0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E108F8 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2flobby_2eproto();
        *(void**)((char*)this + 0x40) = (void*)g_0000000141E108F8;
    }
};

// 0x0000000141406AB0
void protobuf_AddDesc_rpc_external_2fv1_2flobby_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 52 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\lobby.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 53
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_rpc_external_2fheader_2eproto();
    g_0000000141E108C8 = (void*)new Object1_141406AB0;
    g_0000000141E10908 = (void*)new Constructed_1414078A0;
    g_0000000141E108B8 = (IProvider*)new Object3_141406AB0;
    g_0000000141E108B0 = (IProvider*)new Object4_141406AB0;
    g_0000000141E108F0 = (IProvider*)new Object5_141406AB0;
    g_0000000141E10900 = (IProvider*)new Constructed_1414094D0;
    g_0000000141E10930 = (IProvider*)new Object7_141406AB0;
    g_0000000141E108D0 = (IProvider*)new Object8_141406AB0;
    g_0000000141E10910 = (IProvider*)new Object9_141406AB0;
    g_0000000141E108D8 = (void*)new Object10_141406AB0;
    Instance_141E108E8::default_instance_ = (IProvider*)new Object_14140A7E0;
    g_0000000141E10918 = (IProvider*)new Constructed_14140B300;
    Instance_141E108A8::default_instance_ = (IProvider*)new Object13_141406AB0;
    g_0000000141E108F8 = (IProvider*)new Object14_141406AB0;
    g_0000000141E10920 = (IProvider*)new Object15_141406AB0;
    g_0000000141E10928 = (IProvider*)new Object16_141406AB0;
    g_0000000141E108C0 = (IProvider*)new Constructed_14140D830;
    g_0000000141E108E0 = (IProvider*)new Constructed_14140DC50;
    ((Links1_141406AB0*)Instance_141E108E8::default_instance_)->InitAsDefaultInstance();
    ((Links2_141406AB0*)Instance_141E108A8::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_0000000141406910);
}
