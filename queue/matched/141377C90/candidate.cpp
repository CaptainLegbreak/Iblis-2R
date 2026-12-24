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

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
struct String_1400357E0
{
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
void sub_00000001409F2240();   // 0x00000001409F2240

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
        ((String_1400357E0*)((void*)&message_))->append((const char*)((void*)szText), (__int64)(N - 1));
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

#define GOOGLE_CHECK_NE(A, B) GOOGLE_CHECK((A) != (B))
#define GOOGLE_CHECK(EXPRESSION) \
    (EXPRESSION) ? (void)0 : LogFinisher_ProtoMerge() = LogMessage_ProtoMerge(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

namespace google { namespace protobuf { namespace internal {
extern bool g_0000000141CFAF16;   // 0x0000000141CFAF16
extern bool g_0000000141CFAF15;   // 0x0000000141CFAF15
inline bool IsStartupProtobufLibraryStarted() { return g_0000000141CFAF16; }
inline bool IsStartupProtobufLibraryComplete() { return g_0000000141CFAF15; }
} } }
// Object_14137C0A0::default_instance_, file-local here: the link knew that nobody takes its address
struct IProvider;
namespace Instance_141D216E0
{
static IProvider* default_instance_;   // 0x0000000141D216E0
}
// Object_14137D340::default_instance_, file-local here: the link knew that nobody takes its address
struct IProvider;
namespace Instance_141D21698
{
static IProvider* default_instance_;   // 0x0000000141D21698
}

struct ProtoString_14132B2C0;
struct IProvider;
struct D2Message14140D830Strc;
struct D2Message14140B300Strc;
struct Object_14137EF90;
struct Constructed_141378A80;
struct Constructed_14137A6B0;
struct Object_14137B9C0;
struct Object_14137C0A0;
struct Constructed_14137C4E0;
struct Object_14137D340;
struct Constructed_14137EA10;
struct Constructed_14137EE30;
struct Constructed_141378A80
{
    Constructed_141378A80();   // 0x0000000141378A80
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x88];
};
struct Constructed_14137A6B0
{
    Constructed_14137A6B0();   // 0x000000014137A6B0
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x48];
};
struct Object_14137B9C0
{
    Object_14137B9C0();   // 0x000000014137B9C0
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x58];
};
struct Constructed_14137C4E0
{
    Constructed_14137C4E0();   // 0x000000014137C4E0
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x50];
};
struct Constructed_14137EA10
{
    Constructed_14137EA10();   // 0x000000014137EA10
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x48];
};
struct Constructed_14137EE30
{
    Constructed_14137EE30();   // 0x000000014137EE30
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x50];
};
void protobuf_AddDesc_rpc_external_2fheader_2eproto();   // 0x000000014132E770
extern const char g_000000014171EE90[];   // 0x000000014171EE90
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// file-local here: the link knew that nobody takes the address of a default instance pointer
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
static void* g_0000000141D216F8;   // 0x0000000141D216F8
static void* g_0000000141D216B8;   // 0x0000000141D216B8
extern const char g_0000000141711EF8[];   // 0x0000000141711EF8
static IProvider* g_0000000141D21720;   // 0x0000000141D21720
extern const char g_000000014171EFB0[];   // 0x000000014171EFB0
static IProvider* g_0000000141D21718;   // 0x0000000141D21718
extern const char g_0000000141711E98[];   // 0x0000000141711E98
static IProvider* g_0000000141D216D8;   // 0x0000000141D216D8
static IProvider* g_0000000141D216E8;   // 0x0000000141D216E8
extern const char g_000000014171EE30[];   // 0x000000014171EE30
static IProvider* g_0000000141D216B0;   // 0x0000000141D216B0
extern const char g_000000014171EB30[];   // 0x000000014171EB30
static IProvider* g_0000000141D21708;   // 0x0000000141D21708
extern const char g_000000014171EF50[];   // 0x000000014171EF50
static IProvider* g_0000000141D216C8;   // 0x0000000141D216C8
extern const char g_000000014171ED10[];   // 0x000000014171ED10
static void* g_0000000141D21710;   // 0x0000000141D21710
static IProvider* g_0000000141D216C0;   // 0x0000000141D216C0
extern void* g_000000014171EBF0[];   // 0x000000014171EBF0
extern const char g_000000014171E280[];   // 0x000000014171E280
static IProvider* g_0000000141D216F0;   // 0x0000000141D216F0
extern const char g_000000014171EDD0[];   // 0x000000014171EDD0
static IProvider* g_0000000141D216A0;   // 0x0000000141D216A0
extern const char g_000000014171EEF0[];   // 0x000000014171EEF0
static IProvider* g_0000000141D216A8;   // 0x0000000141D216A8
static IProvider* g_0000000141D21700;   // 0x0000000141D21700
static IProvider* g_0000000141D216D0;   // 0x0000000141D216D0
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_0000000141377AF0();   // 0x0000000141377AF0
void protobuf_AddDesc_rpc_external_2fv1_2flobby_2eproto();   // 0x0000000141377C90

// A string with a 16-byte inline buffer.
struct LiteString_141377C90
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_141377C90()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full)
    {
        *pData = 0;
    }
};

struct Object1_141377C90
{
    const void* pVtbl;
    LiteString_141377C90 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    Object1_141377C90()
        : pVtbl(g_000000014171EE90)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        p40 = (void*)pEmpty;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_141377C90
{
    const void* pVtbl;
    LiteString_141377C90 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    int n48;
    char pad4C[0x4];
    int n50;
    char pad54[0x4];
    Object3_141377C90()
        : pVtbl(g_0000000141711EF8)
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

struct Object4_141377C90
{
    const void* pVtbl;
    LiteString_141377C90 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object4_141377C90()
        : pVtbl(g_000000014171EFB0)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_141377C90
{
    const void* pVtbl;
    LiteString_141377C90 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object5_141377C90()
        : pVtbl(g_0000000141711E98)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_141377C90
{
    const void* pVtbl;
    LiteString_141377C90 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    Object7_141377C90()
        : pVtbl(g_000000014171EE30)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        p40 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_141377C90
{
    const void* pVtbl;
    LiteString_141377C90 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    Object8_141377C90()
        : pVtbl(g_000000014171EB30)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        p40 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_141377C90
{
    const void* pVtbl;
    LiteString_141377C90 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    Object9_141377C90()
        : pVtbl(g_000000014171EF50)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        p40 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_141377C90
{
    const void* pVtbl;
    LiteString_141377C90 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    Object10_141377C90()
        : pVtbl(g_000000014171ED10)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        p40 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object13_141377C90
{
    const void* pVtbl;
    LiteString_141377C90 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    int n48;
    char pad4C[0x4];
    Object13_141377C90()
        : pVtbl(g_000000014171EBF0)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        p40 = nullptr;
        n48 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object14_141377C90
{
    const void* pVtbl;
    LiteString_141377C90 tText08;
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
    Object14_141377C90()
        : pVtbl(g_000000014171E280)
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

struct Object15_141377C90
{
    const void* pVtbl;
    LiteString_141377C90 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    void* p48;
    int n50;
    char pad54[0x4];
    Object15_141377C90()
        : pVtbl(g_000000014171EDD0)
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

struct Object16_141377C90
{
    const void* pVtbl;
    LiteString_141377C90 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    void* p48;
    int n50;
    char pad54[0x4];
    Object16_141377C90()
        : pVtbl(g_000000014171EEF0)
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
struct Links1_141377C90
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D21710 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2flobby_2eproto();
        *(void**)((char*)this + 0x48) = (void*)g_0000000141D21710;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_141377C90
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D216F0 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2flobby_2eproto();
        *(void**)((char*)this + 0x40) = (void*)g_0000000141D216F0;
    }
};

// 0x0000000141377C90
void protobuf_AddDesc_rpc_external_2fv1_2flobby_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 52 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\lobby.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 53
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_rpc_external_2fheader_2eproto();
    g_0000000141D216F8 = (void*)new Object1_141377C90;
    g_0000000141D216B8 = (void*)new Constructed_141378A80;
    g_0000000141D21720 = (IProvider*)new Object3_141377C90;
    g_0000000141D21718 = (IProvider*)new Object4_141377C90;
    g_0000000141D216D8 = (IProvider*)new Object5_141377C90;
    g_0000000141D216E8 = (IProvider*)new Constructed_14137A6B0;
    g_0000000141D216B0 = (IProvider*)new Object7_141377C90;
    g_0000000141D21708 = (IProvider*)new Object8_141377C90;
    g_0000000141D216C8 = (IProvider*)new Object9_141377C90;
    g_0000000141D21710 = (void*)new Object10_141377C90;
    Instance_141D216E0::default_instance_ = (IProvider*)new Object_14137B9C0;
    g_0000000141D216C0 = (IProvider*)new Constructed_14137C4E0;
    Instance_141D21698::default_instance_ = (IProvider*)new Object13_141377C90;
    g_0000000141D216F0 = (IProvider*)new Object14_141377C90;
    g_0000000141D216A0 = (IProvider*)new Object15_141377C90;
    g_0000000141D216A8 = (IProvider*)new Object16_141377C90;
    g_0000000141D21700 = (IProvider*)new Constructed_14137EA10;
    g_0000000141D216D0 = (IProvider*)new Constructed_14137EE30;
    ((Links1_141377C90*)Instance_141D216E0::default_instance_)->InitAsDefaultInstance();
    ((Links2_141377C90*)Instance_141D21698::default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570(&sub_0000000141377AF0);
}
