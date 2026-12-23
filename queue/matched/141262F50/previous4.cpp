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
// Deletable_0000000141262E60::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_0000000141262E60;
namespace Instance_141E10208
{
static Deletable_0000000141262E60* default_instance_;   // 0x0000000141E10208
}
// Deletable_0000000141262E60::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_0000000141262E60;
namespace Instance_141E10218
{
static Deletable_0000000141262E60* default_instance_;   // 0x0000000141E10218
}
// Deletable_0000000141262E60::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_0000000141262E60;
namespace Instance_141E101F8
{
static Deletable_0000000141262E60* default_instance_;   // 0x0000000141E101F8
}
// Deletable_0000000141262E60::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_0000000141262E60;
namespace Instance_141E10210
{
static Deletable_0000000141262E60* default_instance_;   // 0x0000000141E10210
}
// Object_141266150::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_0000000141262E60;
namespace Instance_141E10200
{
static Deletable_0000000141262E60* default_instance_;   // 0x0000000141E10200
}
// Message_141E0F9B8::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0F9B8
{
static Message* default_instance_;   // 0x0000000141E0F9B8
}

struct Deletable_0000000141262E60;
struct Message;
struct Deletable_00000001412B9850;
struct Object_141266150;
struct Message_141E0F9B8;
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();   // 0x000000014119BDC0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_types_2eproto();   // 0x00000001412B9970
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x000000014126A2D0
extern const char g_00000001417E8AA0[];   // 0x00000001417E8AA0
void* sub_0000000141262D40(void* pArg1, void* pArg2);   // 0x0000000141262D40
extern const char g_00000001417E95C8[];   // 0x00000001417E95C8
extern const char g_00000001417E9400[];   // 0x00000001417E9400
extern const char g_00000001417E9350[];   // 0x00000001417E9350
extern const char g_00000001417E9498[];   // 0x00000001417E9498
extern const char g_00000001417E9530[];   // 0x00000001417E9530
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x0000000141173F50
// file-local here: the link knew that nobody takes the address of a default instance pointer
static void* g_0000000141E0F8E0;   // 0x0000000141E0F8E0
static Deletable_00000001412B9850* ChannelStateAssignment_default_instance_;   // 0x0000000141E10510
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_0000000141262E60();   // 0x0000000141262E60

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object1_141262F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object1_141262F50()
    {
        pVtbl = g_00000001417E95C8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_141262F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    int n38;
    char pad3C[0x4];
    Object2_141262F50()
    {
        pVtbl = g_00000001417E9400;
        p08 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        n38 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_141262F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    int n38;
    char pad3C[0x4];
    void* p40;
    void* p48;
    int n50;
    char pad54[0x4];
    Object3_141262F50()
    {
        pVtbl = g_00000001417E9350;
        p08 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        n38 = 0;
        p40 = nullptr;
        p48 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        n50 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_141262F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    int n38;
    char pad3C[0x4];
    Object4_141262F50()
    {
        pVtbl = g_00000001417E9498;
        p08 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        n38 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_141262F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    int n38;
    char pad3C[0x4];
    Object5_141262F50()
    {
        pVtbl = g_00000001417E9530;
        p08 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        n38 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_141262F50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
        if (ChannelStateAssignment_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)ChannelStateAssignment_default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_141262F50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_141262F50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_141262F50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_141262F50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// 0x0000000141262F50
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_listener_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 188 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\server\\v2\\channel_listener.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 189
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A808C0(g_00000001417E8AA0, 2030);
    InternalRegisterGeneratedFile("bgs/low/pb/client/api/server/v2/channel_listener.proto", (void (*)(void*, void*))&sub_0000000141262D40);
    Instance_141E10208::default_instance_ = (Deletable_0000000141262E60*)new Object1_141262F50;
    Instance_141E10218::default_instance_ = (Deletable_0000000141262E60*)new Object2_141262F50;
    Instance_141E101F8::default_instance_ = (Deletable_0000000141262E60*)new Object3_141262F50;
    Instance_141E10210::default_instance_ = (Deletable_0000000141262E60*)new Object4_141262F50;
    Instance_141E10200::default_instance_ = (Deletable_0000000141262E60*)new Object5_141262F50;
    ((Links1_141262F50*)Instance_141E10208::default_instance_)->InitAsDefaultInstance();
    ((Links2_141262F50*)Instance_141E10218::default_instance_)->InitAsDefaultInstance();
    ((Links3_141262F50*)Instance_141E101F8::default_instance_)->InitAsDefaultInstance();
    ((Links4_141262F50*)Instance_141E10210::default_instance_)->InitAsDefaultInstance();
    ((Links5_141262F50*)Instance_141E10200::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_0000000141262E60);
}
