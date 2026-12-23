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
// Message_141E0FDE0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FDE0
{
static Message* default_instance_;   // 0x0000000141E0FDE0
}
// D2Object140C60CC0Strc::default_instance_, file-local here: the link knew that nobody takes its address
struct D2Object140C60CC0Strc;
namespace Instance_141E0FDB8
{
static D2Object140C60CC0Strc* default_instance_;   // 0x0000000141E0FDB8
}
// Message_141E0FDE8::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FDE8
{
static Message* default_instance_;   // 0x0000000141E0FDE8
}
// Message_141E0FDF0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FDF0
{
static Message* default_instance_;   // 0x0000000141E0FDF0
}
// Message_141E0FDF8::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FDF8
{
static Message* default_instance_;   // 0x0000000141E0FDF8
}
// Object_1411FBD60::default_instance_, file-local here: the link knew that nobody takes its address
struct Request_14110F080;
namespace Instance_141E0FDD0
{
static Request_14110F080* default_instance_;   // 0x0000000141E0FDD0
}
// Message_1411FC360::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411FC360;
namespace Instance_141E0FDC0
{
static Message_1411FC360* default_instance_;   // 0x0000000141E0FDC0
}
// Object_1411FD100::default_instance_, file-local here: the link knew that nobody takes its address
struct Message1411FD5E0;
namespace Instance_141E0FDC8
{
static Message1411FD5E0* default_instance_;   // 0x0000000141E0FDC8
}
// Object_1411FDAE0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FDD8
{
static Message* default_instance_;   // 0x0000000141E0FDD8
}
// Object_1411A7080::default_instance_, file-local here: the link knew that nobody takes its address
struct D2Object140C60C80Strc;
namespace Instance_141E0F9C0
{
static D2Object140C60C80Strc* default_instance_;   // 0x0000000141E0F9C0
}
// Object_14119CC90::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0F9B8
{
static Message* default_instance_;   // 0x0000000141E0F9B8
}
// Object_1411AA5D0::default_instance_, file-local here: the link knew that nobody takes its address
struct D2Object140C60CA0Strc;
namespace Instance_141E0F9A8
{
static D2Object140C60CA0Strc* default_instance_;   // 0x0000000141E0F9A8
}

struct Message;
struct D2Object140C60CC0Strc;
struct Request_14110F080;
struct Message_1411FC360;
struct Message1411FD5E0;
struct D2Object140C60C80Strc;
struct D2Object140C60CA0Strc;
struct Message_141E0FDE0;
struct Message_141E0FDE8;
struct Message_141E0FDF0;
struct Message_141E0FDF8;
struct Object_1411FBD60;
struct Object_1411FD100;
struct Object_1411FDAE0;
struct Object_1411A7080;
struct Object_14119CC90;
struct Object_1411AA5D0;
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();   // 0x000000014119BDC0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x000000014126A2D0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();   // 0x00000001412A44F0
extern const char g_00000001417DA900[];   // 0x00000001417DA900
void* sub_00000001411F9550(void* pArg1, void* pArg2);   // 0x00000001411F9550
extern void* g_00000001417DB8C0[];   // 0x00000001417DB8C0
extern const char g_00000001417DB828[];   // 0x00000001417DB828
extern void* g_00000001417DB660[];   // 0x00000001417DB660
extern const char g_00000001417DB6F8[];   // 0x00000001417DB6F8
extern const char g_00000001417DB400[];   // 0x00000001417DB400
extern char g_00000001417DB498[];   // 0x00000001417DB498
extern char g_00000001417DB790[];   // 0x00000001417DB790
extern char g_00000001417DB5C8[];   // 0x00000001417DB5C8
extern char g_00000001417DB530[];   // 0x00000001417DB530
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x0000000141173F50
// file-local here: the link knew that nobody takes the address of a default instance pointer
static void* g_0000000141E0F8E0;   // 0x0000000141E0F8E0
static void* g_0000000141E0F9F8;   // 0x0000000141E0F9F8
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_00000001411F9730();   // 0x00000001411F9730

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object1_1411F98D0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object1_1411F98D0()
    {
        pVtbl = g_00000001417DB8C0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_1411F98D0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object2_1411F98D0()
    {
        pVtbl = g_00000001417DB828;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_1411F98D0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object3_1411F98D0()
    {
        pVtbl = g_00000001417DB660;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_1411F98D0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object4_1411F98D0()
    {
        pVtbl = g_00000001417DB6F8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_1411F98D0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object5_1411F98D0()
    {
        pVtbl = g_00000001417DB400;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_1411F98D0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object6_1411F98D0()
    {
        pVtbl = g_00000001417DB498;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_1411F98D0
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
    Object7_1411F98D0()
    {
        pVtbl = g_00000001417DB790;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_1411F98D0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object8_1411F98D0()
    {
        pVtbl = g_00000001417DB5C8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_1411F98D0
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
    Object9_1411F98D0()
    {
        pVtbl = g_00000001417DB530;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1411F98D0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1411F98D0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F9F8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F9F8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1411F98D0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_1411F98D0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_1411F98D0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F9F8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F9F8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_1411F98D0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9C0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141E0F9C0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links7_1411F98D0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links8_1411F98D0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9A8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141E0F9A8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links9_1411F98D0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
    }
};

// 0x00000001411F98D0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 274 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\channel_membership_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 275
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();
    sub_0000000140A808C0(g_00000001417DA900, 2809);
    InternalRegisterGeneratedFile("bgs/low/pb/client/api/client/v2/channel_membership_service.proto", (void (*)(void*, void*))&sub_00000001411F9550);
    Instance_141E0FDE0::default_instance_ = (Message*)new Object1_1411F98D0;
    Instance_141E0FDB8::default_instance_ = (D2Object140C60CC0Strc*)new Object2_1411F98D0;
    Instance_141E0FDE8::default_instance_ = (Message*)new Object3_1411F98D0;
    Instance_141E0FDF0::default_instance_ = (Message*)new Object4_1411F98D0;
    Instance_141E0FDF8::default_instance_ = (Message*)new Object5_1411F98D0;
    Instance_141E0FDD0::default_instance_ = (Request_14110F080*)new Object6_1411F98D0;
    Instance_141E0FDC0::default_instance_ = (Message_1411FC360*)new Object7_1411F98D0;
    Instance_141E0FDC8::default_instance_ = (Message1411FD5E0*)new Object8_1411F98D0;
    Instance_141E0FDD8::default_instance_ = (Message*)new Object9_1411F98D0;
    ((Links1_1411F98D0*)Instance_141E0FDE0::default_instance_)->InitAsDefaultInstance();
    ((Links2_1411F98D0*)Instance_141E0FDB8::default_instance_)->InitAsDefaultInstance();
    ((Links3_1411F98D0*)Instance_141E0FDE8::default_instance_)->InitAsDefaultInstance();
    ((Links4_1411F98D0*)Instance_141E0FDF0::default_instance_)->InitAsDefaultInstance();
    ((Links5_1411F98D0*)Instance_141E0FDF8::default_instance_)->InitAsDefaultInstance();
    ((Links6_1411F98D0*)Instance_141E0FDD0::default_instance_)->InitAsDefaultInstance();
    ((Links7_1411F98D0*)Instance_141E0FDC0::default_instance_)->InitAsDefaultInstance();
    ((Links8_1411F98D0*)Instance_141E0FDC8::default_instance_)->InitAsDefaultInstance();
    ((Links9_1411F98D0*)Instance_141E0FDD8::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_00000001411F9730);
}
