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
// Deletable_000000014125F150::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_000000014125F150;
namespace Instance_141E101C0
{
static Deletable_000000014125F150* default_instance_;   // 0x0000000141E101C0
}
// Deletable_000000014125F150::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_000000014125F150;
namespace Instance_141E101C8
{
static Deletable_000000014125F150* default_instance_;   // 0x0000000141E101C8
}
// Deletable_000000014125F150::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_000000014125F150;
namespace Instance_141E101D8
{
static Deletable_000000014125F150* default_instance_;   // 0x0000000141E101D8
}
// Deletable_000000014125F150::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_000000014125F150;
namespace Instance_141E101D0
{
static Deletable_000000014125F150* default_instance_;   // 0x0000000141E101D0
}

struct Deletable_000000014125F150;
struct Deletable_00000001411D92D0;
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto();   // 0x00000001411D93F0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x000000014126A2D0
extern const char g_00000001417E7FF0[];   // 0x00000001417E7FF0
void* sub_000000014125EFD0(void* pArg1, void* pArg2);   // 0x000000014125EFD0
extern const char g_00000001417E88C0[];   // 0x00000001417E88C0
// file-local here: the link knew that nobody takes the address of a default instance pointer
static Deletable_000000014125F150* g_0000000141E101E8;   // 0x0000000141E101E8
extern const char g_00000001417E8828[];   // 0x00000001417E8828
extern const char g_00000001417E89F0[];   // 0x00000001417E89F0
static Deletable_000000014125F150* g_0000000141E101E0;   // 0x0000000141E101E0
extern const char g_00000001417E8958[];   // 0x00000001417E8958
static Deletable_000000014125F150* g_0000000141E101F0;   // 0x0000000141E101F0
extern const char g_00000001417E8790[];   // 0x00000001417E8790
extern void* g_00000001417E8660[];   // 0x00000001417E8660
extern const char g_00000001417E86F8[];   // 0x00000001417E86F8
static Deletable_00000001411D92D0* g_0000000141E0FC70;   // 0x0000000141E0FC70
static Deletable_00000001411D92D0* g_0000000141E0FC80;   // 0x0000000141E0FC80
static Deletable_00000001411D92D0* g_0000000141E0FC58;   // 0x0000000141E0FC58
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_000000014125F150();   // 0x000000014125F150

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object1_14125F2A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object1_14125F2A0()
    {
        pVtbl = g_00000001417E88C0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_14125F2A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object2_14125F2A0()
    {
        pVtbl = g_00000001417E8828;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_14125F2A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object3_14125F2A0()
    {
        pVtbl = g_00000001417E89F0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_14125F2A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object4_14125F2A0()
    {
        pVtbl = g_00000001417E8958;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_14125F2A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object5_14125F2A0()
    {
        pVtbl = g_00000001417E8790;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_14125F2A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object6_14125F2A0()
    {
        pVtbl = g_00000001417E8660;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_14125F2A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object7_14125F2A0()
    {
        pVtbl = g_00000001417E86F8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_14125F2A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FC70 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FC70;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_14125F2A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FC70 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FC70;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_14125F2A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FC80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FC80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_14125F2A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FC58 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FC58;
    }
};

// 0x000000014125F2A0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 217 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v1\\recent_players_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 218
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A808C0(g_00000001417E7FF0, 1437);
    InternalRegisterGeneratedFile("bgs/low/pb/client/api/client/v1/recent_players_service.proto", (void (*)(void*, void*))&sub_000000014125EFD0);
    g_0000000141E101E8 = (Deletable_000000014125F150*)new Object1_14125F2A0;
    Instance_141E101C0::default_instance_ = (Deletable_000000014125F150*)new Object2_14125F2A0;
    g_0000000141E101E0 = (Deletable_000000014125F150*)new Object3_14125F2A0;
    g_0000000141E101F0 = (Deletable_000000014125F150*)new Object4_14125F2A0;
    Instance_141E101C8::default_instance_ = (Deletable_000000014125F150*)new Object5_14125F2A0;
    Instance_141E101D8::default_instance_ = (Deletable_000000014125F150*)new Object6_14125F2A0;
    Instance_141E101D0::default_instance_ = (Deletable_000000014125F150*)new Object7_14125F2A0;
    ((Links1_14125F2A0*)Instance_141E101C0::default_instance_)->InitAsDefaultInstance();
    ((Links2_14125F2A0*)Instance_141E101C8::default_instance_)->InitAsDefaultInstance();
    ((Links3_14125F2A0*)Instance_141E101D8::default_instance_)->InitAsDefaultInstance();
    ((Links4_14125F2A0*)Instance_141E101D0::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_000000014125F150);
}
