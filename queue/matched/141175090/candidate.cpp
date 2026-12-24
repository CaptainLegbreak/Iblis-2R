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
// Message_141D20BC8::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20BC8
{
static Message* default_instance_;   // 0x0000000141D20BC8
}
// D2Object140BE58B0Strc::default_instance_, file-local here: the link knew that nobody takes its address
struct D2Object140BE58B0Strc;
namespace Instance_141D20BA8
{
static D2Object140BE58B0Strc* default_instance_;   // 0x0000000141D20BA8
}
// Message_141D20BD0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20BD0
{
static Message* default_instance_;   // 0x0000000141D20BD0
}
// Message_141D20BC0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20BC0
{
static Message* default_instance_;   // 0x0000000141D20BC0
}
// Message_141D20BB0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20BB0
{
static Message* default_instance_;   // 0x0000000141D20BB0
}
// Object_141177520::default_instance_, file-local here: the link knew that nobody takes its address
struct Request_14108ACA0;
namespace Instance_141D20BA0
{
static Request_14108ACA0* default_instance_;   // 0x0000000141D20BA0
}
// Message_141177B20::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141177B20;
namespace Instance_141D20B98
{
static Message_141177B20* default_instance_;   // 0x0000000141D20B98
}
// Object_1411788C0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message1411FD5E0;
namespace Instance_141D20B90
{
static Message1411FD5E0* default_instance_;   // 0x0000000141D20B90
}
// Object_1411792A0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20BB8
{
static Message* default_instance_;   // 0x0000000141D20BB8
}
// Object_1411229C0::default_instance_, file-local here: the link knew that nobody takes its address
struct D2Object140BE5870Strc;
namespace Instance_141D20800
{
static D2Object140BE5870Strc* default_instance_;   // 0x0000000141D20800
}
// Object_1411185D0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D207F0
{
static Message* default_instance_;   // 0x0000000141D207F0
}
// Object_141125F10::default_instance_, file-local here: the link knew that nobody takes its address
struct D2Object140BE5890Strc;
namespace Instance_141D207E8
{
static D2Object140BE5890Strc* default_instance_;   // 0x0000000141D207E8
}

struct Message;
struct D2Object140BE58B0Strc;
struct Request_14108ACA0;
struct Message_141177B20;
struct Message1411FD5E0;
struct D2Object140BE5870Strc;
struct D2Object140BE5890Strc;
struct Message_141D20BC8;
struct Message_141D20BD0;
struct Message_141D20BC0;
struct Message_141D20BB0;
struct Object_141177520;
struct Object_1411788C0;
struct Object_1411792A0;
struct Object_1411229C0;
struct Object_1411185D0;
struct Object_141125F10;
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();   // 0x0000000141117700
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x00000001411E5930
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();   // 0x000000014121F9A0
extern const char g_00000001416ED2C0[];   // 0x00000001416ED2C0
void* sub_0000000141174D10(void* pArg1, void* pArg2);   // 0x0000000141174D10
extern void* g_00000001416EE230[];   // 0x00000001416EE230
extern const char g_00000001416EE100[];   // 0x00000001416EE100
extern void* g_00000001416EDEA0[];   // 0x00000001416EDEA0
extern const char g_00000001416EE2C8[];   // 0x00000001416EE2C8
extern const char g_00000001416EDFD0[];   // 0x00000001416EDFD0
extern char g_00000001416EDE08[];   // 0x00000001416EDE08
extern char g_00000001416EE198[];   // 0x00000001416EE198
extern char g_00000001416EDF38[];   // 0x00000001416EDF38
extern char g_00000001416EE068[];   // 0x00000001416EE068
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x00000001410EFAA0
// file-local here: the link knew that nobody takes the address of a default instance pointer
static void* g_0000000141D206E8;   // 0x0000000141D206E8
static void* g_0000000141D20798;   // 0x0000000141D20798
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_0000000141174EF0();   // 0x0000000141174EF0

void sub_0000000140A06B30(const void* pEncoded, int nSize);   // 0x0000000140A06B30
void* sub_00000001409F0070();   // 0x00000001409F0070
void sub_00000001409F0110(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x00000001409F0110
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_00000001409F0070();
    sub_00000001409F0110(pFactory, szFile, pfnRegister);
}


struct Object1_141175090
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object1_141175090()
    {
        pVtbl = g_00000001416EE230;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_141175090
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object2_141175090()
    {
        pVtbl = g_00000001416EE100;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_141175090
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object3_141175090()
    {
        pVtbl = g_00000001416EDEA0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_141175090
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object4_141175090()
    {
        pVtbl = g_00000001416EE2C8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_141175090
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object5_141175090()
    {
        pVtbl = g_00000001416EDFD0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_141175090
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object6_141175090()
    {
        pVtbl = g_00000001416EDE08;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_141175090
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
    Object7_141175090()
    {
        pVtbl = g_00000001416EE198;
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

struct Object8_141175090
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object8_141175090()
    {
        pVtbl = g_00000001416EDF38;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_141175090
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
    Object9_141175090()
    {
        pVtbl = g_00000001416EE068;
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
struct Links1_141175090
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_141175090
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20798 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20798;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_141175090
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_141175090
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_141175090
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20798 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20798;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_141175090
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
        if (Instance_141D20800::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141D20800::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links7_141175090
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141D207F0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links8_141175090
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
        if (Instance_141D207E8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141D207E8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links9_141175090
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
    }
};

// 0x0000000141175090
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 274 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\channel_membership_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 275
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();
    sub_0000000140A06B30(g_00000001416ED2C0, 2809);
    InternalRegisterGeneratedFile("bgs/low/pb/client/api/client/v2/channel_membership_service.proto", (void (*)(void*, void*))&sub_0000000141174D10);
    Instance_141D20BC8::default_instance_ = (Message*)new Object1_141175090;
    Instance_141D20BA8::default_instance_ = (D2Object140BE58B0Strc*)new Object2_141175090;
    Instance_141D20BD0::default_instance_ = (Message*)new Object3_141175090;
    Instance_141D20BC0::default_instance_ = (Message*)new Object4_141175090;
    Instance_141D20BB0::default_instance_ = (Message*)new Object5_141175090;
    Instance_141D20BA0::default_instance_ = (Request_14108ACA0*)new Object6_141175090;
    Instance_141D20B98::default_instance_ = (Message_141177B20*)new Object7_141175090;
    Instance_141D20B90::default_instance_ = (Message1411FD5E0*)new Object8_141175090;
    Instance_141D20BB8::default_instance_ = (Message*)new Object9_141175090;
    ((Links1_141175090*)Instance_141D20BC8::default_instance_)->InitAsDefaultInstance();
    ((Links2_141175090*)Instance_141D20BA8::default_instance_)->InitAsDefaultInstance();
    ((Links3_141175090*)Instance_141D20BD0::default_instance_)->InitAsDefaultInstance();
    ((Links4_141175090*)Instance_141D20BC0::default_instance_)->InitAsDefaultInstance();
    ((Links5_141175090*)Instance_141D20BB0::default_instance_)->InitAsDefaultInstance();
    ((Links6_141175090*)Instance_141D20BA0::default_instance_)->InitAsDefaultInstance();
    ((Links7_141175090*)Instance_141D20B98::default_instance_)->InitAsDefaultInstance();
    ((Links8_141175090*)Instance_141D20B90::default_instance_)->InitAsDefaultInstance();
    ((Links9_141175090*)Instance_141D20BB8::default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570(&sub_0000000141174EF0);
}
