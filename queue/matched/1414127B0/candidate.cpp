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
// Message_141415130::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_00000001414126F0;
namespace Instance_141E10968
{
static Deletable_00000001414126F0* default_instance_;   // 0x0000000141E10968
}

struct Deletable_00000001414126F0;
struct Message_1414146F0;
struct D2Message141415760Strc;
struct ProtoString_1413B9650;
struct Constructed_1414146F0;
struct Message_141415130;
struct Constructed_141415760;
struct Constructed_1414146F0
{
    Constructed_1414146F0();   // 0x00000001414146F0
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x68];
};
struct Constructed_141415760
{
    Constructed_141415760();   // 0x0000000141415760
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x48];
};
void protobuf_AddDesc_rpc_external_2fheader_2eproto();   // 0x00000001413BCB00
extern const char g_000000014180C7A8[];   // 0x000000014180C7A8
// file-local here: the link knew that nobody takes the address of a default instance pointer
static Deletable_00000001414126F0* g_0000000141E10970;   // 0x0000000141E10970
extern void* g_000000014180C8C8[];   // 0x000000014180C8C8
static Deletable_00000001414126F0* g_0000000141E10978;   // 0x0000000141E10978
extern const char g_000000014180C688[];   // 0x000000014180C688
static Deletable_00000001414126F0* g_0000000141E10980;   // 0x0000000141E10980
static Deletable_00000001414126F0* g_0000000141E109A0;   // 0x0000000141E109A0
extern const char g_000000014180C628[];   // 0x000000014180C628
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
static Deletable_00000001414126F0* g_0000000141E10998;   // 0x0000000141E10998
extern const char g_000000014180C868[];   // 0x000000014180C868
static Deletable_00000001414126F0* g_0000000141E10988;   // 0x0000000141E10988
extern const char g_000000014180C6E8[];   // 0x000000014180C6E8
static Deletable_00000001414126F0* g_0000000141E10990;   // 0x0000000141E10990
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_00000001414126F0();   // 0x00000001414126F0
void protobuf_AddDesc_rpc_external_2fv1_2fgame_proxy_2eproto();   // 0x00000001414127B0

// A string with a 16-byte inline buffer.
struct LiteString_1414127B0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1414127B0()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full)
    {
        *pData = 0;
    }
};

struct Object1_1414127B0
{
    const void* pVtbl;
    LiteString_1414127B0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    void* p48;
    Object1_1414127B0()
        : pVtbl(g_000000014180C7A8)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_1414127B0
{
    const void* pVtbl;
    LiteString_1414127B0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    void* p48;
    Object2_1414127B0()
        : pVtbl(g_000000014180C8C8)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_1414127B0
{
    const void* pVtbl;
    LiteString_1414127B0 tText08;
    unsigned aHasBits[1];
    int n34;
    int n38;
    int n3C;
    int n40;
    int n44;
    bool n48;
    char pad49[0x3];
    int n4C;
    int n50;
    char pad54[0x4];
    Object3_1414127B0()
        : pVtbl(g_000000014180C688)
    {
        
        n34 = 0;
        n38 = 0;
        n3C = 0;
        n40 = 0;
        n44 = 0;
        n48 = 0;
        n4C = 0;
        n50 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_1414127B0
{
    const void* pVtbl;
    LiteString_1414127B0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object6_1414127B0()
        : pVtbl(g_000000014180C628)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_1414127B0
{
    const void* pVtbl;
    LiteString_1414127B0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object7_1414127B0()
        : pVtbl(g_000000014180C868)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_1414127B0
{
    const void* pVtbl;
    LiteString_1414127B0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object8_1414127B0()
        : pVtbl(g_000000014180C6E8)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1414127B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10980 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fgame_proxy_2eproto();
        *(void**)((char*)this + 0x60) = (void*)g_0000000141E10980;
    }
};

// 0x00000001414127B0
void protobuf_AddDesc_rpc_external_2fv1_2fgame_proxy_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 42 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\game_proxy.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 43
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_rpc_external_2fheader_2eproto();
    g_0000000141E10970 = (Deletable_00000001414126F0*)new Object1_1414127B0;
    g_0000000141E10978 = (Deletable_00000001414126F0*)new Object2_1414127B0;
    g_0000000141E10980 = (Deletable_00000001414126F0*)new Object3_1414127B0;
    Instance_141E10968::default_instance_ = (Deletable_00000001414126F0*)new Constructed_1414146F0;
    g_0000000141E109A0 = (Deletable_00000001414126F0*)new Constructed_141415760;
    g_0000000141E10998 = (Deletable_00000001414126F0*)new Object6_1414127B0;
    g_0000000141E10988 = (Deletable_00000001414126F0*)new Object7_1414127B0;
    g_0000000141E10990 = (Deletable_00000001414126F0*)new Object8_1414127B0;
    ((Links1_1414127B0*)Instance_141E10968::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_00000001414126F0);
}
