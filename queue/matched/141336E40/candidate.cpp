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
// Message_141339AE0::default_instance_, file-local here: the link knew that nobody takes its address
namespace Instance_141D214A8
{
static void* default_instance_;   // 0x0000000141D214A8
}
// Message_14133B330::default_instance_, file-local here: the link knew that nobody takes its address
struct IProvider;
namespace Instance_141D214B0
{
static IProvider* default_instance_;   // 0x0000000141D214B0
}
// Object_14133FD30::default_instance_, file-local here: the link knew that nobody takes its address
struct IProvider;
namespace Instance_141D21468
{
static IProvider* default_instance_;   // 0x0000000141D21468
}
// Message_141D21490::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1413427A0;
namespace Instance_141D21490
{
static Message_1413427A0* default_instance_;   // 0x0000000141D21490
}

struct ProtoString_14132B2C0;
struct Message_141336C90;
struct IProvider;
struct Message_13CB7D0;
struct D2Message1413CD780Strc;
struct Message_1413427A0;
struct Message_141339AE0;
struct Message_14133A360;
struct Message_14133B330;
struct Constructed_14133D380;
struct Constructed_14133EFB0;
struct Object_14133FD30;
struct Object_141340D00;
struct Object_141341760;
struct Object_141341CF0;
struct Object_1413426D0;
struct Message_141D21490;
struct Message_14133A360
{
    void SharedCtor();   // 0x000000014133A360
};
struct Constructed_14133D380
{
    Constructed_14133D380();   // 0x000000014133D380
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0xB8];
};
struct Constructed_14133EFB0
{
    Constructed_14133EFB0();   // 0x000000014133EFB0
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x48];
};
struct Object_141340D00
{
    Object_141340D00();   // 0x0000000141340D00
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x60];
};
struct Object_141341760
{
    Object_141341760();   // 0x0000000141341760
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x50];
};
struct Object_141341CF0
{
    Object_141341CF0();   // 0x0000000141341CF0
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x60];
};
struct Object_1413426D0
{
    Object_1413426D0();   // 0x00000001413426D0
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x58];
};
void protobuf_AddDesc_rpc_external_2fheader_2eproto();   // 0x000000014132E770
void protobuf_AddDesc_rpc_external_2fv1_2fgame_version_2eproto();   // 0x000000014136FC80
extern const char g_0000000141719900[];   // 0x0000000141719900
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// file-local here: the link knew that nobody takes the address of a default instance pointer
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
static Message_141336C90* g_0000000141D214D0;   // 0x0000000141D214D0
extern void* g_00000001417195A0[];   // 0x00000001417195A0
static Message_141336C90* g_0000000141D21488;   // 0x0000000141D21488
extern const char g_0000000141719960[];   // 0x0000000141719960
static Message_141336C90* g_0000000141D21498;   // 0x0000000141D21498
extern const char g_0000000141719600[];   // 0x0000000141719600
extern const char g_00000001417197E0[];   // 0x00000001417197E0
extern const char g_0000000141719420[];   // 0x0000000141719420
static Message_141336C90* g_0000000141D214D8;   // 0x0000000141D214D8
extern const char g_0000000141719A20[];   // 0x0000000141719A20
static Message_141336C90* g_0000000141D21478;   // 0x0000000141D21478
extern const char g_00000001417193C0[];   // 0x00000001417193C0
static Message_141336C90* g_0000000141D214B8;   // 0x0000000141D214B8
static IProvider* AuthSessionResponse_default_instance_;   // 0x0000000141D214A0
static IProvider* SessionUpdateRequest_default_instance_;   // 0x0000000141D21460
extern const char g_0000000141719780[];   // 0x0000000141719780
extern const char g_0000000141719660[];   // 0x0000000141719660
static IProvider* g_0000000141D214C0;   // 0x0000000141D214C0
extern const char g_00000001417194E0[];   // 0x00000001417194E0
static IProvider* g_0000000141D214F0;   // 0x0000000141D214F0
extern const char g_0000000141719480[];   // 0x0000000141719480
static IProvider* g_0000000141D21470;   // 0x0000000141D21470
extern const char g_00000001417199C0[];   // 0x00000001417199C0
static IProvider* g_0000000141D21480;   // 0x0000000141D21480
static IProvider* g_0000000141D214E8;   // 0x0000000141D214E8
static IProvider* g_0000000141D214C8;   // 0x0000000141D214C8
static Message_141336C90* g_0000000141D214E0;   // 0x0000000141D214E0
static IProvider* g_0000000141D21688;   // 0x0000000141D21688
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_0000000141336C90();   // 0x0000000141336C90
void protobuf_AddDesc_rpc_external_2fv1_2fd2r_connection_2eproto();   // 0x0000000141336E40

// A string with a 16-byte inline buffer.
struct LiteString_141336E40
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_141336E40()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full)
    {
        *pData = 0;
    }
};

struct Object1_141336E40
{
    const void* pVtbl;
    LiteString_141336E40 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    void* p48;
    int n50;
    char pad54[0x4];
    Object1_141336E40()
        : pVtbl(g_0000000141719900)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        p40 = (void*)pEmpty;
        p48 = (void*)pEmpty;
        n50 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_141336E40
{
    const void* pVtbl;
    LiteString_141336E40 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    int n48;
    char pad4C[0x4];
    Object2_141336E40()
        : pVtbl(g_00000001417195A0)
    {
        
        p38 = nullptr;
        p40 = nullptr;
        n48 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_141336E40
{
    const void* pVtbl;
    LiteString_141336E40 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    void* p48;
    void* p50;
    Object3_141336E40()
        : pVtbl(g_0000000141719960)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        p50 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_141336E40
{
    const void* pVtbl;
    LiteString_141336E40 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    void* p48;
    void* p50;
    void* p58;
    int n60;
    char pad64[0x4];
    Object4_141336E40()
        : pVtbl(g_0000000141719600)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        p48 = (void*)pEmpty;
        p40 = nullptr;
        p50 = nullptr;
        p58 = nullptr;
        n60 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_141336E40
{
    const void* pVtbl;
    LiteString_141336E40 tText08;
    char pad30[0x38];
    void* p68;
    void* p70;
    int n78;
    char pad7C[0x24];
    Object5_141336E40()
        : pVtbl(g_00000001417197E0)
    {
        
        p68 = nullptr;
        p70 = nullptr;
        n78 = 0;
        ((Message_14133A360*)this)->SharedCtor();
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_141336E40
{
    const void* pVtbl;
    LiteString_141336E40 tText08;
    unsigned aHasBits[1];
    int n34;
    int n38;
    int n3C;
    void* p40;
    Object6_141336E40()
        : pVtbl(g_0000000141719420)
    {
        
        n34 = 0;
        n38 = 0;
        n3C = 0;
        p40 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_141336E40
{
    const void* pVtbl;
    LiteString_141336E40 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    int n40;
    char pad44[0x4];
    Object7_141336E40()
        : pVtbl(g_0000000141719A20)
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

struct Object8_141336E40
{
    const void* pVtbl;
    LiteString_141336E40 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    Object8_141336E40()
        : pVtbl(g_00000001417193C0)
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

struct Object11_141336E40
{
    const void* pVtbl;
    LiteString_141336E40 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object11_141336E40()
        : pVtbl(g_0000000141719780)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object12_141336E40
{
    const void* pVtbl;
    LiteString_141336E40 tText08;
    unsigned aHasBits[1];
    int n34;
    int n38;
    char pad3C[0x4];
    Object12_141336E40()
        : pVtbl(g_0000000141719660)
    {
        
        n34 = 0;
        n38 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object13_141336E40
{
    const void* pVtbl;
    LiteString_141336E40 tText08;
    unsigned aHasBits[1];
    int n34;
    int n38;
    char pad3C[0x4];
    Object13_141336E40()
        : pVtbl(g_00000001417194E0)
    {
        
        n34 = 0;
        n38 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object14_141336E40
{
    const void* pVtbl;
    LiteString_141336E40 tText08;
    unsigned aHasBits[1];
    int n34;
    int n38;
    char pad3C[0x4];
    Object14_141336E40()
        : pVtbl(g_0000000141719480)
    {
        
        n34 = 0;
        n38 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object15_141336E40
{
    const void* pVtbl;
    LiteString_141336E40 tText08;
    unsigned aHasBits[1];
    int n34;
    int n38;
    char pad3C[0x4];
    Object15_141336E40()
        : pVtbl(g_00000001417199C0)
    {
        
        n34 = 0;
        n38 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_141336E40
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D21498 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fd2r_connection_2eproto();
        *(void**)((char*)this + 0x58) = (void*)g_0000000141D21498;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_141336E40
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141D214A8::default_instance_ == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fd2r_connection_2eproto();
        *(void**)((char*)this + 0x40) = (void*)Instance_141D214A8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_141336E40
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D214D8 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fd2r_connection_2eproto();
        *(void**)((char*)this + 0x70) = (void*)g_0000000141D214D8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_141336E40
{
    __forceinline void InitAsDefaultInstance()
    {
        if (AuthSessionResponse_default_instance_ == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fd2r_connection_2eproto();
        *(void**)((char*)this + 0x40) = (void*)AuthSessionResponse_default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_141336E40
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D214D0 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fd2r_connection_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141D214D0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_141336E40
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D21688 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fgame_version_2eproto();
        *(void**)((char*)this + 0x48) = (void*)g_0000000141D21688;
    }
};

// 0x0000000141336E40
void protobuf_AddDesc_rpc_external_2fv1_2fd2r_connection_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 53 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\d2r_connection.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 54
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_rpc_external_2fheader_2eproto();
    protobuf_AddDesc_rpc_external_2fv1_2fgame_version_2eproto();
    g_0000000141D214D0 = (Message_141336C90*)new Object1_141336E40;
    g_0000000141D21488 = (Message_141336C90*)new Object2_141336E40;
    g_0000000141D21498 = (Message_141336C90*)new Object3_141336E40;
    Instance_141D214A8::default_instance_ = (void*)new Object4_141336E40;
    Instance_141D214B0::default_instance_ = (IProvider*)new Object5_141336E40;
    g_0000000141D214D8 = (Message_141336C90*)new Object6_141336E40;
    g_0000000141D21478 = (Message_141336C90*)new Object7_141336E40;
    g_0000000141D214B8 = (Message_141336C90*)new Object8_141336E40;
    AuthSessionResponse_default_instance_ = (IProvider*)new Constructed_14133D380;
    SessionUpdateRequest_default_instance_ = (IProvider*)new Constructed_14133EFB0;
    Instance_141D21468::default_instance_ = (IProvider*)new Object11_141336E40;
    g_0000000141D214C0 = (IProvider*)new Object12_141336E40;
    g_0000000141D214F0 = (IProvider*)new Object13_141336E40;
    g_0000000141D21470 = (IProvider*)new Object14_141336E40;
    g_0000000141D21480 = (IProvider*)new Object15_141336E40;
    g_0000000141D214E8 = (IProvider*)new Object_141340D00;
    g_0000000141D214C8 = (IProvider*)new Object_141341760;
    g_0000000141D214E0 = (Message_141336C90*)new Object_141341CF0;
    Instance_141D21490::default_instance_ = (Message_1413427A0*)new Object_1413426D0;
    ((Links1_141336E40*)Instance_141D214A8::default_instance_)->InitAsDefaultInstance();
    ((Links2_141336E40*)Instance_141D214B0::default_instance_)->InitAsDefaultInstance();
    ((Links3_141336E40*)AuthSessionResponse_default_instance_)->InitAsDefaultInstance();
    ((Links4_141336E40*)SessionUpdateRequest_default_instance_)->InitAsDefaultInstance();
    ((Links5_141336E40*)Instance_141D21468::default_instance_)->InitAsDefaultInstance();
    ((Links6_141336E40*)Instance_141D21490::default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570(&sub_0000000141336C90);
}
