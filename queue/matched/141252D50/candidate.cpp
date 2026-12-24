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
// Deletable_0000000141252C90::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_0000000141252C90;
namespace Instance_141E10158
{
static Deletable_0000000141252C90* default_instance_;   // 0x0000000141E10158
}
// Message_141252360_18::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_0000000141252C90;
namespace Instance_141E10150
{
static Deletable_0000000141252C90* default_instance_;   // 0x0000000141E10150
}
// Deletable_0000000141252C90::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_0000000141252C90;
namespace Instance_141E10140
{
static Deletable_0000000141252C90* default_instance_;   // 0x0000000141E10140
}
// Deletable_0000000141252C90::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_0000000141252C90;
namespace Instance_141E10148
{
static Deletable_0000000141252C90* default_instance_;   // 0x0000000141E10148
}
// Object_141177760::default_instance_, file-local here: the link knew that nobody takes its address
namespace Instance_141E0F938
{
static void* default_instance_;   // 0x0000000141E0F938
}

struct ProtoString_1413B9650;
struct Deletable_0000000141252C90;
struct Deletable_00000001411C5270;
struct Message_141252360_18;
struct Object_141177760;
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x0000000141173F50
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();   // 0x0000000141197300
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();   // 0x00000001411C52E0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x000000014126A2D0
extern const char g_00000001417E6520[];   // 0x00000001417E6520
void* sub_0000000141252BA0(void* p1, void* p2);   // 0x0000000141252BA0
extern const char g_00000001417E6BC0[];   // 0x00000001417E6BC0
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// file-local here: the link knew that nobody takes the address of a default instance pointer
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417E6A90[];   // 0x00000001417E6A90
extern const char g_00000001417E69F8[];   // 0x00000001417E69F8
extern const char g_00000001417E6B28[];   // 0x00000001417E6B28
static void* g_0000000141E0F8C8;   // 0x0000000141E0F8C8
static void* g_0000000141E0F8E0;   // 0x0000000141E0F8E0
static Deletable_00000001411C5270* g_0000000141E0FB80;   // 0x0000000141E0FB80
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_0000000141252C90();   // 0x0000000141252C90
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_types_2eproto();   // 0x0000000141252D50

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object1_141252D50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object1_141252D50()
    {
        pVtbl = g_00000001417E6BC0;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_141252D50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object2_141252D50()
    {
        pVtbl = g_00000001417E6A90;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_141252D50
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
    bool n38;
    char pad39[0x7];
    Object3_141252D50()
    {
        pVtbl = g_00000001417E69F8;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p30 = nullptr;
        n38 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_141252D50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    void* p38;
    int n40;
    char pad44[0x4];
    void* p48;
    void* p50;
    void* p58;
    void* p60;
    void* p68;
    Object4_141252D50()
    {
        pVtbl = g_00000001417E6B28;
        p08 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        n40 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p28 = (void*)pEmpty;
        p58 = (void*)pEmpty;
        p60 = (void*)pEmpty;
        p18 = nullptr;
        p20 = nullptr;
        p48 = nullptr;
        p50 = nullptr;
        p68 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_141252D50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141E10150::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141E10150::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_141252D50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_141252D50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141E0F938::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)Instance_141E0F938::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_141252D50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0FB80;
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x48) = (void*)g_0000000141E0FB80;
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x50) = (void*)g_0000000141E0FB80;
        if (Instance_141E0F938::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x68) = (void*)Instance_141E0F938::default_instance_;
    }
};

// 0x0000000141252D50
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_types_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 165 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\notification_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 166
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A808C0(g_00000001417E6520, 1023);
    InternalRegisterGeneratedFile("bgs/low/pb/client/notification_types.proto", (void (*)(void*, void*))&sub_0000000141252BA0);
    Instance_141E10158::default_instance_ = (Deletable_0000000141252C90*)new Object1_141252D50;
    Instance_141E10150::default_instance_ = (Deletable_0000000141252C90*)new Object2_141252D50;
    Instance_141E10140::default_instance_ = (Deletable_0000000141252C90*)new Object3_141252D50;
    Instance_141E10148::default_instance_ = (Deletable_0000000141252C90*)new Object4_141252D50;
    ((Links1_141252D50*)Instance_141E10158::default_instance_)->InitAsDefaultInstance();
    ((Links2_141252D50*)Instance_141E10150::default_instance_)->InitAsDefaultInstance();
    ((Links3_141252D50*)Instance_141E10140::default_instance_)->InitAsDefaultInstance();
    ((Links4_141252D50*)Instance_141E10148::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_0000000141252C90);
}
