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
struct String_140035890;
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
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

#define GOOGLE_CHECK_NE(A, B) GOOGLE_CHECK((A) != (B))
#define GOOGLE_CHECK(EXPRESSION) \
    (EXPRESSION) ? (void)0 : LogFinisher_ProtoMerge() = LogMessage_ProtoMerge(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

namespace google { namespace protobuf { namespace internal {
extern bool g_0000000141DEAADA;   // 0x0000000141DEAADA
extern bool g_0000000141DEAADB;   // 0x0000000141DEAADB
inline bool IsStartupProtobufLibraryStarted() { return g_0000000141DEAADA; }
inline bool IsStartupProtobufLibraryComplete() { return g_0000000141DEAADB; }
} } }
// Message_141E10038::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_14123EB70;
namespace Instance_141E10038
{
static Message_14123EB70* default_instance_;   // 0x0000000141E10038
}
// Message_141240880::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141240880;
namespace Instance_141E10030
{
static Message_141240880* default_instance_;   // 0x0000000141E10030
}
// Message_141E100A8::default_instance_, file-local here: the link knew that nobody takes its address
namespace Instance_141E100A8
{
static void* default_instance_;   // 0x0000000141E100A8
}
// Message_141242E00::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141242E00;
namespace Instance_141E100A0
{
static Message_141242E00* default_instance_;   // 0x0000000141E100A0
}

struct Message_14123EB70;
struct Message_141240880;
struct Message_141242E00;
struct Message_141E10038;
struct Message_141E100A8;
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();   // 0x00000001411D0AE0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x000000014126A2D0
extern const char g_00000001417E2C30[];   // 0x00000001417E2C30
void sub_000000014123BF90(void* p1, void* p2);   // 0x000000014123BF90
extern void* g_00000001417E3F40[];   // 0x00000001417E3F40
// file-local here: the link knew that nobody takes the address of a default instance pointer
static void* g_0000000141E10098;   // 0x0000000141E10098
extern const char g_00000001417E42D0[];   // 0x00000001417E42D0
// iblis: differs the name the tree has for it is another address's
static void* g_0000000141E10040;   // 0x0000000141E10040
extern const char g_00000001417E4368[];   // 0x00000001417E4368
static void* g_0000000141E100B8;   // 0x0000000141E100B8
extern void* g_00000001417E3BB0[];   // 0x00000001417E3BB0
static void* g_0000000141E10068;   // 0x0000000141E10068
extern const char g_00000001417E4108[];   // 0x00000001417E4108
static void* g_0000000141E10090;   // 0x0000000141E10090
extern void* g_00000001417E4238[];   // 0x00000001417E4238
static void* g_0000000141E100C0;   // 0x0000000141E100C0
extern const char g_00000001417E3E10[];   // 0x00000001417E3E10
extern void* g_00000001417E4400[];   // 0x00000001417E4400
static void* g_0000000141E10050;   // 0x0000000141E10050
extern char g_00000001417E3D78[];   // 0x00000001417E3D78
static void* g_0000000141E10070;   // 0x0000000141E10070
extern const char g_00000001417E3B18[];   // 0x00000001417E3B18
static void* g_0000000141E10048;   // 0x0000000141E10048
extern char g_00000001417E3A80[];   // 0x00000001417E3A80
static void* g_0000000141E10060;   // 0x0000000141E10060
extern const char g_00000001417E3FD8[];   // 0x00000001417E3FD8
static void* g_0000000141E10078;   // 0x0000000141E10078
extern const char g_00000001417E4498[];   // 0x00000001417E4498
extern const char g_00000001417E3C48[];   // 0x00000001417E3C48
static void* g_0000000141E10058;   // 0x0000000141E10058
extern const char g_00000001417E41A0[];   // 0x00000001417E41A0
// iblis: differs the name the tree has for it is another address's
static void* g_0000000141E10088;   // 0x0000000141E10088
extern void* g_00000001417E4530[];   // 0x00000001417E4530
extern const char g_00000001417E3EA8[];   // 0x00000001417E3EA8
static void* g_0000000141E10080;   // 0x0000000141E10080
extern const char g_00000001417E4070[];   // 0x00000001417E4070
static void* g_0000000141E100B0;   // 0x0000000141E100B0
extern const char g_00000001417E3CE0[];   // 0x00000001417E3CE0
static void* g_0000000141E0FC48;   // 0x0000000141E0FC48
static void* g_0000000141E0FBF8;   // 0x0000000141E0FBF8
static void* g_0000000141E0FC18;   // 0x0000000141E0FC18
static void* g_0000000141E0FC08;   // 0x0000000141E0FC08
static void* g_0000000141E0FC38;   // 0x0000000141E0FC38
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_000000014123C360();   // 0x000000014123C360

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object1_14123C6C0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object1_14123C6C0()
    {
        pVtbl = g_00000001417E3F40;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_14123C6C0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object2_14123C6C0()
    {
        pVtbl = g_00000001417E42D0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_14123C6C0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object3_14123C6C0()
    {
        pVtbl = g_00000001417E4368;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_14123C6C0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    void* p30;
    Object4_14123C6C0()
    {
        pVtbl = (const char*)g_00000001417E3BB0;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p30 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_14123C6C0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object5_14123C6C0()
    {
        pVtbl = g_00000001417E4108;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_14123C6C0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    void* p30;
    Object6_14123C6C0()
    {
        pVtbl = (const char*)g_00000001417E4238;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p30 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_14123C6C0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object7_14123C6C0()
    {
        pVtbl = g_00000001417E3E10;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_14123C6C0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    void* p30;
    Object8_14123C6C0()
    {
        pVtbl = (const char*)g_00000001417E4400;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p30 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_14123C6C0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object9_14123C6C0()
    {
        pVtbl = g_00000001417E3D78;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_14123C6C0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    bool n18;
    char pad19[0x7];
    Object10_14123C6C0()
    {
        pVtbl = g_00000001417E3B18;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n18 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object11_14123C6C0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object11_14123C6C0()
    {
        pVtbl = g_00000001417E3A80;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object12_14123C6C0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    void* p30;
    Object12_14123C6C0()
    {
        pVtbl = g_00000001417E3FD8;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p30 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object13_14123C6C0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object13_14123C6C0()
    {
        pVtbl = g_00000001417E4498;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object14_14123C6C0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object14_14123C6C0()
    {
        pVtbl = g_00000001417E3C48;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object15_14123C6C0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object15_14123C6C0()
    {
        pVtbl = g_00000001417E41A0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object16_14123C6C0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object16_14123C6C0()
    {
        pVtbl = g_00000001417E4530;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object17_14123C6C0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object17_14123C6C0()
    {
        pVtbl = g_00000001417E3EA8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object18_14123C6C0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object18_14123C6C0()
    {
        pVtbl = g_00000001417E4070;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object19_14123C6C0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object19_14123C6C0()
    {
        pVtbl = g_00000001417E3CE0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_14123C6C0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FC48 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FC48;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_14123C6C0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FBF8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FBF8;
        if (g_0000000141E0FC18 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0FC18;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_14123C6C0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FC08 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0FC08;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_14123C6C0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FC38 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0FC38;
    }
};

// 0x000000014123C6C0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 490 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\friends_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 491
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A808C0(g_00000001417E2C30, 3457);
    InternalRegisterGeneratedFile("bgs/low/pb/client/api/client/v2/friends_service.proto", (void (*)(void*, void*))&sub_000000014123BF90);
    g_0000000141E10098 = (void*)new Object1_14123C6C0;
    g_0000000141E10040 = (void*)new Object2_14123C6C0;
    g_0000000141E100B8 = (void*)new Object3_14123C6C0;
    g_0000000141E10068 = (void*)new Object4_14123C6C0;
    g_0000000141E10090 = (void*)new Object5_14123C6C0;
    g_0000000141E100C0 = (void*)new Object6_14123C6C0;
    Instance_141E10038::default_instance_ = (Message_14123EB70*)new Object7_14123C6C0;
    g_0000000141E10050 = (void*)new Object8_14123C6C0;
    g_0000000141E10070 = (void*)new Object9_14123C6C0;
    g_0000000141E10048 = (void*)new Object10_14123C6C0;
    g_0000000141E10060 = (void*)new Object11_14123C6C0;
    g_0000000141E10078 = (void*)new Object12_14123C6C0;
    Instance_141E10030::default_instance_ = (Message_141240880*)new Object13_14123C6C0;
    g_0000000141E10058 = (void*)new Object14_14123C6C0;
    g_0000000141E10088 = (void*)new Object15_14123C6C0;
    Instance_141E100A8::default_instance_ = (void*)new Object16_14123C6C0;
    g_0000000141E10080 = (void*)new Object17_14123C6C0;
    g_0000000141E100B0 = (void*)new Object18_14123C6C0;
    Instance_141E100A0::default_instance_ = (Message_141242E00*)new Object19_14123C6C0;
    ((Links1_14123C6C0*)Instance_141E10038::default_instance_)->InitAsDefaultInstance();
    ((Links2_14123C6C0*)Instance_141E10030::default_instance_)->InitAsDefaultInstance();
    ((Links3_14123C6C0*)Instance_141E100A8::default_instance_)->InitAsDefaultInstance();
    ((Links4_14123C6C0*)Instance_141E100A0::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_000000014123C360);
}
