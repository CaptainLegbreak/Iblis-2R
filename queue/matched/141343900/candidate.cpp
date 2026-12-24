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
// Object_14134FF20::default_instance_, file-local here: the link knew that nobody takes its address
struct IProvider;
namespace Instance_141D21580
{
static IProvider* default_instance_;   // 0x0000000141D21580
}

struct ProtoString_14132B2C0;
struct Message_141345180;
struct IProvider;
struct sub_00000001413469C0_Message;
struct sub_0000000141347260_Msg;
struct D2Message1413D68D0Strc;
struct Message1413D9090;
struct D2Message1413DBCB0Strc;
struct D2Message1413DD530Strc;
struct Constructed_141345180;
struct Constructed_1413469C0;
struct Constructed_141347260;
struct Constructed_141348100;
struct Msg_1413494F0;
struct Constructed_14134A710;
struct Constructed_14134D330;
struct Constructed_14134EBB0;
struct Object_14134FF20;
struct Object_141350690;
struct Constructed_141345180
{
    Constructed_141345180();   // 0x0000000141345180
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0xA8];
};
struct Constructed_1413469C0
{
    Constructed_1413469C0();   // 0x00000001413469C0
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x48];
};
struct Constructed_141347260
{
    Constructed_141347260();   // 0x0000000141347260
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x68];
};
struct Constructed_141348100
{
    Constructed_141348100();   // 0x0000000141348100
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x78];
};
struct Msg_1413494F0
{
    Msg_1413494F0();   // 0x00000001413494F0
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x98];
};
struct Constructed_14134A710
{
    Constructed_14134A710();   // 0x000000014134A710
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x88];
};
struct Constructed_14134D330
{
    Constructed_14134D330();   // 0x000000014134D330
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x80];
};
struct Constructed_14134EBB0
{
    Constructed_14134EBB0();   // 0x000000014134EBB0
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x80];
};
struct Object_141350690
{
    Object_141350690();   // 0x0000000141350690
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x68];
};
void protobuf_AddDesc_rpc_external_2fheader_2eproto();   // 0x000000014132E770
extern const char g_000000014171A3E8[];   // 0x000000014171A3E8
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// file-local here: the link knew that nobody takes the address of a default instance pointer
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
static void* g_0000000141D21530;   // 0x0000000141D21530
extern const char g_000000014171A1A8[];   // 0x000000014171A1A8
static void* g_0000000141D21528;   // 0x0000000141D21528
static IProvider* g_0000000141D21540;   // 0x0000000141D21540
static IProvider* g_0000000141D21568;   // 0x0000000141D21568
static IProvider* g_0000000141D21560;   // 0x0000000141D21560
static IProvider* g_0000000141D21550;   // 0x0000000141D21550
static IProvider* g_0000000141D21538;   // 0x0000000141D21538
static void* g_0000000141D21508;   // 0x0000000141D21508
extern const char g_000000014171A148[];   // 0x000000014171A148
static IProvider* g_0000000141D21570;   // 0x0000000141D21570
extern const char g_000000014171A208[];   // 0x000000014171A208
static IProvider* g_0000000141D21578;   // 0x0000000141D21578
extern const char g_0000000141719FC8[];   // 0x0000000141719FC8
static void* g_0000000141D21520;   // 0x0000000141D21520
static IProvider* g_0000000141D21500;   // 0x0000000141D21500
extern void* g_000000014171A568[];   // 0x000000014171A568
static IProvider* g_0000000141D21558;   // 0x0000000141D21558
extern const char g_000000014171A0E8[];   // 0x000000014171A0E8
static IProvider* g_0000000141D21518;   // 0x0000000141D21518
static IProvider* g_0000000141D214F8;   // 0x0000000141D214F8
extern const char g_000000014171A268[];   // 0x000000014171A268
extern const char g_000000014171A388[];   // 0x000000014171A388
static void* g_0000000141D21548;   // 0x0000000141D21548
static IProvider* g_0000000141D21510;   // 0x0000000141D21510
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_0000000141343760();   // 0x0000000141343760
void protobuf_AddDesc_rpc_external_2fv1_2fgame_management_2eproto();   // 0x0000000141343900

// A string with a 16-byte inline buffer.
struct LiteString_141343900
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_141343900()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full)
    {
        *pData = 0;
    }
};

struct Object1_141343900
{
    const void* pVtbl;
    LiteString_141343900 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    Object1_141343900()
        : pVtbl(g_000000014171A3E8)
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

struct Object2_141343900
{
    const void* pVtbl;
    LiteString_141343900 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    int n40;
    char pad44[0x4];
    Object2_141343900()
        : pVtbl(g_000000014171A1A8)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        n40 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_141343900
{
    const void* pVtbl;
    LiteString_141343900 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    int n48;
    char pad4C[0x4];
    Object9_141343900()
        : pVtbl(g_000000014171A148)
    {
        
        p38 = nullptr;
        p40 = nullptr;
        n48 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_141343900
{
    const void* pVtbl;
    LiteString_141343900 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object10_141343900()
        : pVtbl(g_000000014171A208)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object11_141343900
{
    const void* pVtbl;
    LiteString_141343900 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    void* p48;
    void* p50;
    int n58;
    char pad5C[0x4];
    Object11_141343900()
        : pVtbl(g_0000000141719FC8)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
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

struct Object13_141343900
{
    const void* pVtbl;
    LiteString_141343900 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object13_141343900()
        : pVtbl((const char*)g_000000014171A568)
    {
        
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object14_141343900
{
    const void* pVtbl;
    LiteString_141343900 tText08;
    unsigned aHasBits[1];
    int n34;
    int n38;
    char pad3C[0x4];
    Object14_141343900()
        : pVtbl(g_000000014171A0E8)
    {
        
        n34 = 0;
        n38 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object16_141343900
{
    const void* pVtbl;
    LiteString_141343900 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object16_141343900()
        : pVtbl(g_000000014171A268)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object17_141343900
{
    const void* pVtbl;
    LiteString_141343900 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    Object17_141343900()
        : pVtbl(g_000000014171A388)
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

// Points the default instance at the default instances of its message fields.
struct Links1_141343900
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D21508 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fgame_management_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141D21508;
    }
};

// 0x0000000141343900
void protobuf_AddDesc_rpc_external_2fv1_2fgame_management_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 53 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\game_management.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 54
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_rpc_external_2fheader_2eproto();
    g_0000000141D21530 = (void*)new Object1_141343900;
    g_0000000141D21528 = (void*)new Object2_141343900;
    g_0000000141D21540 = (IProvider*)new Constructed_141345180;
    g_0000000141D21568 = (IProvider*)new Constructed_1413469C0;
    g_0000000141D21560 = (IProvider*)new Constructed_141347260;
    g_0000000141D21550 = (IProvider*)new Constructed_141348100;
    g_0000000141D21538 = (IProvider*)new Msg_1413494F0;
    g_0000000141D21508 = (void*)new Constructed_14134A710;
    g_0000000141D21570 = (IProvider*)new Object9_141343900;
    g_0000000141D21578 = (IProvider*)new Object10_141343900;
    g_0000000141D21520 = (void*)new Object11_141343900;
    g_0000000141D21500 = (IProvider*)new Constructed_14134D330;
    g_0000000141D21558 = (IProvider*)new Object13_141343900;
    g_0000000141D21518 = (IProvider*)new Object14_141343900;
    g_0000000141D214F8 = (IProvider*)new Constructed_14134EBB0;
    Instance_141D21580::default_instance_ = (IProvider*)new Object16_141343900;
    g_0000000141D21548 = (void*)new Object17_141343900;
    g_0000000141D21510 = (IProvider*)new Object_141350690;
    ((Links1_141343900*)Instance_141D21580::default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570(&sub_0000000141343760);
}
