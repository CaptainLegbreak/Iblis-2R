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
// Object_14127E900::default_instance_, file-local here: the link knew that nobody takes its address
struct Object_14127E900;
namespace Instance_141E10310
{
static Object_14127E900* default_instance_;   // 0x0000000141E10310
}
// Object_14127F440::default_instance_, file-local here: the link knew that nobody takes its address
struct Object_14127F440;
namespace Instance_141E102E0
{
static Object_14127F440* default_instance_;   // 0x0000000141E102E0
}
// Object_1412803D0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_14127FC50;
namespace Instance_141E10318
{
static Message_14127FC50* default_instance_;   // 0x0000000141E10318
}
// Object_1412817C0::default_instance_, file-local here: the link knew that nobody takes its address
struct Object_1412817C0;
namespace Instance_141E10328
{
static Object_1412817C0* default_instance_;   // 0x0000000141E10328
}

struct ProtoString_1413B9650;
struct Object_14127E900;
struct Object_14127F440;
struct Message_14127FC50;
struct Object_1412817C0;
struct Constructed_14127D3E0;
struct Object_1412803D0;
struct Constructed_14127D3E0
{
    Constructed_14127D3E0();   // 0x000000014127D3E0
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x50];
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fgame_account_handle_2eproto();   // 0x000000014127AA20
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x000000014126A2D0
extern const char g_00000001417EBE50[];   // 0x00000001417EBE50
void* sub_000000014127C270(void* pArg1, void* pArg2);   // 0x000000014127C270
extern const char g_00000001417EC690[];   // 0x00000001417EC690
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// file-local here: the link knew that nobody takes the address of a default instance pointer
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
static void* CreateOptions_default_instance_;   // 0x0000000141E102E8
extern void* g_00000001417EC8F0[];   // 0x00000001417EC8F0
static void* g_141E10300;   // 0x0000000141E10300
static void* g_141E10320;   // 0x0000000141E10320
extern const char g_00000001417ECC38[];   // 0x00000001417ECC38
extern const char g_00000001417EC7C0[];   // 0x00000001417EC7C0
extern char g_00000001417ECAC8[];   // 0x00000001417ECAC8
static void* g_141E10330;   // 0x0000000141E10330
extern const char g_00000001417ECCD0[];   // 0x00000001417ECCD0
extern void* g_00000001417EC988[];   // 0x00000001417EC988
static void* g_141E102F8;   // 0x0000000141E102F8
static void* g_0000000141F67950;   // 0x0000000141F67950
extern const char g_00000001417ECB80[];   // 0x00000001417ECB80
extern char g_00000001417ECA30[];   // 0x00000001417ECA30
static void* g_141E102F0;   // 0x0000000141E102F0
extern const char g_00000001417EC728[];   // 0x00000001417EC728
static void* SessionKey_default_instance_;   // 0x0000000141E10308
static void* g_0000000141DDCE70;   // 0x0000000141E102D8
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_000000014127C4B0();   // 0x000000014127C4B0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto();   // 0x000000014127C6E0

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object1_14127C6E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object1_14127C6E0()
    {
        pVtbl = g_00000001417EC690;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_14127C6E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    short n18;
    char pad1A[0x6];
    Object2_14127C6E0()
    {
        pVtbl = g_00000001417EC8F0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n18 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_14127C6E0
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
    Object4_14127C6E0()
    {
        pVtbl = g_00000001417ECC38;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p28 = (void*)pEmpty;
        p18 = nullptr;
        p20 = nullptr;
        n30 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_14127C6E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object5_14127C6E0()
    {
        pVtbl = g_00000001417EC7C0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_14127C6E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    bool n20;
    char pad21[0x7];
    Object6_14127C6E0()
    {
        pVtbl = g_00000001417ECAC8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_14127C6E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    Object7_14127C6E0()
    {
        pVtbl = g_00000001417ECCD0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_14127C6E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    char pad18[0x8];
    int n20;
    char pad24[0x4];
    Object8_14127C6E0()
    {
        pVtbl = (const char*)g_00000001417EC988;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_14127C6E0
{
    char a00[16];
    Object9_14127C6E0()
    {
        memset(a00, 0, sizeof(a00));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_14127C6E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    short n20;
    bool n22;
    char pad23[0x5];
    Object10_14127C6E0()
    {
        pVtbl = g_00000001417ECB80;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        n20 = 0;
        n22 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object11_14127C6E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    int n20;
    char pad24[0x4];
    Object11_14127C6E0()
    {
        pVtbl = g_00000001417ECA30;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object12_14127C6E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object12_14127C6E0()
    {
        pVtbl = g_00000001417EC728;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_14127C6E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141DDCE70 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fgame_account_handle_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141DDCE70;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_14127C6E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141E10328::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141E10328::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_14127C6E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141E10310::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141E10310::default_instance_;
        if (Instance_141E102E0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141E102E0::default_instance_;
        if (g_141E10330 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_141E10330;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_14127C6E0
{
    __forceinline void InitAsDefaultInstance()
    {
        *(void**)((char*)this + 0x0) = (void*)g_0000000141DEAF58;
        *(int*)((char*)g_0000000141F67950 + 0x8) = 0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_14127C6E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_141E102F8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_141E102F8;
    }
};

// 0x000000014127C6E0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 347 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\session_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 348
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fgame_account_handle_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A808C0(g_00000001417EBE50, 2111);
    InternalRegisterGeneratedFile("bgs/low/pb/client/api/client/v2/session_types.proto", (void (*)(void*, void*))&sub_000000014127C270);
    CreateOptions_default_instance_ = (void*)new Object1_14127C6E0;
    g_141E10300 = (void*)new Object2_14127C6E0;
    g_141E10320 = (void*)new Constructed_14127D3E0;
    Instance_141E10310::default_instance_ = (Object_14127E900*)new Object4_14127C6E0;
    Instance_141E102E0::default_instance_ = (Object_14127F440*)new Object5_14127C6E0;
    g_141E10330 = (void*)new Object6_14127C6E0;
    Instance_141E10318::default_instance_ = (Message_14127FC50*)new Object7_14127C6E0;
    g_141E102F8 = (void*)new Object8_14127C6E0;
    g_0000000141F67950 = (void*)new Object9_14127C6E0;
    Instance_141E10328::default_instance_ = (Object_1412817C0*)new Object10_14127C6E0;
    g_141E102F0 = (void*)new Object11_14127C6E0;
    SessionKey_default_instance_ = (void*)new Object12_14127C6E0;
    ((Links1_14127C6E0*)Instance_141E10310::default_instance_)->InitAsDefaultInstance();
    ((Links2_14127C6E0*)Instance_141E102E0::default_instance_)->InitAsDefaultInstance();
    ((Links3_14127C6E0*)Instance_141E10318::default_instance_)->InitAsDefaultInstance();
    ((Links4_14127C6E0*)g_0000000141F67950)->InitAsDefaultInstance();
    ((Links5_14127C6E0*)Instance_141E10328::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_000000014127C4B0);
}
