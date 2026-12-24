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
// Object_1413DE8A0::default_instance_, file-local here: the link knew that nobody takes its address
struct IProvider;
namespace Instance_141E10708
{
static IProvider* default_instance_;   // 0x0000000141E10708
}

struct ProtoString_1413B9650;
struct Message_1413D3950;
struct IProvider;
struct sub_00000001413D5190_Message;
struct sub_00000001413D5A30_Msg;
struct D2Message1413D68D0Strc;
struct Message1413D9090;
struct D2Message1413DBCB0Strc;
struct D2Message1413DD530Strc;
struct Constructed_1413D3950;
struct Constructed_1413D5190;
struct Constructed_1413D5A30;
struct Constructed_1413D68D0;
struct Msg_1413D7E70;
struct Constructed_1413D9090;
struct Constructed_1413DBCB0;
struct Constructed_1413DD530;
struct Object_1413DE8A0;
struct Object_1413DF010;
struct Constructed_1413D3950
{
    Constructed_1413D3950();   // 0x00000001413D3950
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0xA8];
};
struct Constructed_1413D5190
{
    Constructed_1413D5190();   // 0x00000001413D5190
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x48];
};
struct Constructed_1413D5A30
{
    Constructed_1413D5A30();   // 0x00000001413D5A30
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x68];
};
struct Constructed_1413D68D0
{
    Constructed_1413D68D0();   // 0x00000001413D68D0
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x88];
};
struct Msg_1413D7E70
{
    Msg_1413D7E70();   // 0x00000001413D7E70
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x98];
};
struct Constructed_1413D9090
{
    Constructed_1413D9090();   // 0x00000001413D9090
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x88];
};
struct Constructed_1413DBCB0
{
    Constructed_1413DBCB0();   // 0x00000001413DBCB0
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x80];
};
struct Constructed_1413DD530
{
    Constructed_1413DD530();   // 0x00000001413DD530
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x80];
};
struct Object_1413DF010
{
    Object_1413DF010();   // 0x00000001413DF010
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x68];
};
void protobuf_AddDesc_rpc_external_2fheader_2eproto();   // 0x00000001413BCB00
extern const char g_00000001418074D0[];   // 0x00000001418074D0
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// file-local here: the link knew that nobody takes the address of a default instance pointer
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
static void* g_0000000141E10738;   // 0x0000000141E10738
extern const char g_0000000141807350[];   // 0x0000000141807350
static void* g_0000000141E10760;   // 0x0000000141E10760
static IProvider* g_0000000141E10748;   // 0x0000000141E10748
static IProvider* g_0000000141E10780;   // 0x0000000141E10780
static IProvider* g_0000000141E10768;   // 0x0000000141E10768
static IProvider* g_0000000141E10710;   // 0x0000000141E10710
static IProvider* g_0000000141E10740;   // 0x0000000141E10740
static void* g_0000000141E10728;   // 0x0000000141E10728
extern const char g_00000001418070B0[];   // 0x00000001418070B0
static IProvider* g_0000000141E10778;   // 0x0000000141E10778
extern const char g_0000000141807230[];   // 0x0000000141807230
static IProvider* g_0000000141E10788;   // 0x0000000141E10788
extern const char g_0000000141807110[];   // 0x0000000141807110
static void* g_0000000141E10758;   // 0x0000000141E10758
static IProvider* g_0000000141E10718;   // 0x0000000141E10718
extern void* g_0000000141806F90[];   // 0x0000000141806F90
static IProvider* g_0000000141E10770;   // 0x0000000141E10770
extern const char g_0000000141807050[];   // 0x0000000141807050
static IProvider* g_0000000141E10750;   // 0x0000000141E10750
static IProvider* g_0000000141E10720;   // 0x0000000141E10720
extern const char g_0000000141807290[];   // 0x0000000141807290
extern const char g_0000000141807470[];   // 0x0000000141807470
static void* g_0000000141E10790;   // 0x0000000141E10790
static IProvider* g_0000000141E10730;   // 0x0000000141E10730
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_00000001413D1F30();   // 0x00000001413D1F30
void protobuf_AddDesc_rpc_external_2fv1_2fgame_management_2eproto();   // 0x00000001413D20D0

// A string with a 16-byte inline buffer.
struct LiteString_1413D20D0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1413D20D0()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full)
    {
        *pData = 0;
    }
};

struct Object1_1413D20D0
{
    const void* pVtbl;
    LiteString_1413D20D0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    Object1_1413D20D0()
        : pVtbl(g_00000001418074D0)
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

struct Object2_1413D20D0
{
    const void* pVtbl;
    LiteString_1413D20D0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    int n40;
    char pad44[0x4];
    Object2_1413D20D0()
        : pVtbl(g_0000000141807350)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        n40 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_1413D20D0
{
    const void* pVtbl;
    LiteString_1413D20D0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    int n48;
    char pad4C[0x4];
    Object9_1413D20D0()
        : pVtbl(g_00000001418070B0)
    {
        
        p38 = nullptr;
        p40 = nullptr;
        n48 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_1413D20D0
{
    const void* pVtbl;
    LiteString_1413D20D0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object10_1413D20D0()
        : pVtbl(g_0000000141807230)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object11_1413D20D0
{
    const void* pVtbl;
    LiteString_1413D20D0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    void* p48;
    void* p50;
    int n58;
    char pad5C[0x4];
    Object11_1413D20D0()
        : pVtbl(g_0000000141807110)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        p40 = nullptr;
        p48 = nullptr;
        n58 = 0;
        p50 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object13_1413D20D0
{
    const void* pVtbl;
    LiteString_1413D20D0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object13_1413D20D0()
        : pVtbl((const char*)g_0000000141806F90)
    {
        
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object14_1413D20D0
{
    const void* pVtbl;
    LiteString_1413D20D0 tText08;
    unsigned aHasBits[1];
    int n34;
    int n38;
    char pad3C[0x4];
    Object14_1413D20D0()
        : pVtbl(g_0000000141807050)
    {
        
        n34 = 0;
        n38 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object16_1413D20D0
{
    const void* pVtbl;
    LiteString_1413D20D0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object16_1413D20D0()
        : pVtbl(g_0000000141807290)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object17_1413D20D0
{
    const void* pVtbl;
    LiteString_1413D20D0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    Object17_1413D20D0()
        : pVtbl(g_0000000141807470)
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

// Points the default instance at the default instances of its message fields.
struct Links1_1413D20D0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10728 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fgame_management_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141E10728;
    }
};

// 0x00000001413D20D0
void protobuf_AddDesc_rpc_external_2fv1_2fgame_management_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 53 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\game_management.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 54
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_rpc_external_2fheader_2eproto();
    g_0000000141E10738 = (void*)new Object1_1413D20D0;
    g_0000000141E10760 = (void*)new Object2_1413D20D0;
    g_0000000141E10748 = (IProvider*)new Constructed_1413D3950;
    g_0000000141E10780 = (IProvider*)new Constructed_1413D5190;
    g_0000000141E10768 = (IProvider*)new Constructed_1413D5A30;
    g_0000000141E10710 = (IProvider*)new Constructed_1413D68D0;
    g_0000000141E10740 = (IProvider*)new Msg_1413D7E70;
    g_0000000141E10728 = (void*)new Constructed_1413D9090;
    g_0000000141E10778 = (IProvider*)new Object9_1413D20D0;
    g_0000000141E10788 = (IProvider*)new Object10_1413D20D0;
    g_0000000141E10758 = (void*)new Object11_1413D20D0;
    g_0000000141E10718 = (IProvider*)new Constructed_1413DBCB0;
    g_0000000141E10770 = (IProvider*)new Object13_1413D20D0;
    g_0000000141E10750 = (IProvider*)new Object14_1413D20D0;
    g_0000000141E10720 = (IProvider*)new Constructed_1413DD530;
    Instance_141E10708::default_instance_ = (IProvider*)new Object16_1413D20D0;
    g_0000000141E10790 = (void*)new Object17_1413D20D0;
    g_0000000141E10730 = (IProvider*)new Object_1413DF010;
    ((Links1_1413D20D0*)Instance_141E10708::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_00000001413D1F30);
}
