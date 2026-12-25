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
// Deletable_00000001411DA7B0::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_00000001411DA7B0;
namespace Instance_141D20F98
{
static Deletable_00000001411DA7B0* default_instance_;   // 0x0000000141D20F98
}
// Deletable_00000001411DA7B0::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_00000001411DA7B0;
namespace Instance_141D20FA0
{
static Deletable_00000001411DA7B0* default_instance_;   // 0x0000000141D20FA0
}
// Deletable_00000001411DA7B0::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_00000001411DA7B0;
namespace Instance_141D20FC0
{
static Deletable_00000001411DA7B0* default_instance_;   // 0x0000000141D20FC0
}
// Deletable_00000001411DA7B0::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_00000001411DA7B0;
namespace Instance_141D20FC8
{
static Deletable_00000001411DA7B0* default_instance_;   // 0x0000000141D20FC8
}

struct Deletable_00000001411DA7B0;
struct Deletable_0000000141154A90;
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto();   // 0x0000000141154BB0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x00000001411E5930
extern const char g_00000001416FAA90[];   // 0x00000001416FAA90
void* sub_00000001411DA630(void* pArg1, void* pArg2);   // 0x00000001411DA630
extern void* g_00000001416FB328[];   // 0x00000001416FB328
// file-local here: the link knew that nobody takes the address of a default instance pointer
static Deletable_00000001411DA7B0* g_0000000141D20FB0;   // 0x0000000141D20FB0
extern const char g_00000001416FB0C8[];   // 0x00000001416FB0C8
static Deletable_00000001411DA7B0* g_0000000141D20FB8;   // 0x0000000141D20FB8
extern const char g_00000001416FB3C0[];   // 0x00000001416FB3C0
extern const char g_00000001416FB290[];   // 0x00000001416FB290
static Deletable_00000001411DA7B0* g_0000000141D20FA8;   // 0x0000000141D20FA8
extern const char g_00000001416FB1F8[];   // 0x00000001416FB1F8
extern void* g_00000001416FB030[];   // 0x00000001416FB030
extern const char g_00000001416FB160[];   // 0x00000001416FB160
static Deletable_0000000141154A90* g_0000000141D20A38;   // 0x0000000141D20A38
static Deletable_0000000141154A90* g_0000000141D20A50;   // 0x0000000141D20A50
static Deletable_0000000141154A90* g_0000000141D20A58;   // 0x0000000141D20A58
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_00000001411DA7B0();   // 0x00000001411DA7B0

void sub_0000000140A06B30(const void* pEncoded, int nSize);   // 0x0000000140A06B30
void* sub_00000001409F0070();   // 0x00000001409F0070
void sub_00000001409F0110(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x00000001409F0110
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_00000001409F0070();
    sub_00000001409F0110(pFactory, szFile, pfnRegister);
}

struct Object1_1411DA900
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object1_1411DA900()
    {
        pVtbl = (const char*)g_00000001416FB328;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_1411DA900
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object2_1411DA900()
    {
        pVtbl = g_00000001416FB0C8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_1411DA900
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object3_1411DA900()
    {
        pVtbl = g_00000001416FB3C0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_1411DA900
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object4_1411DA900()
    {
        pVtbl = g_00000001416FB290;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_1411DA900
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object5_1411DA900()
    {
        pVtbl = g_00000001416FB1F8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_1411DA900
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object6_1411DA900()
    {
        pVtbl = g_00000001416FB030;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_1411DA900
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object7_1411DA900()
    {
        pVtbl = g_00000001416FB160;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1411DA900
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20A38 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20A38;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1411DA900
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20A38 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20A38;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1411DA900
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20A50 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20A50;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_1411DA900
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20A58 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20A58;
    }
};

// 0x00000001411DA900
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 217 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v1\\recent_players_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 218
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A06B30(g_00000001416FAA90, 1437);
    InternalRegisterGeneratedFile("bgs/low/pb/client/api/client/v1/recent_players_service.proto", (void (*)(void*, void*))&sub_00000001411DA630);
    g_0000000141D20FB0 = (Deletable_00000001411DA7B0*)new Object1_1411DA900;
    Instance_141D20F98::default_instance_ = (Deletable_00000001411DA7B0*)new Object2_1411DA900;
    g_0000000141D20FB8 = (Deletable_00000001411DA7B0*)new Object3_1411DA900;
    g_0000000141D20FA8 = (Deletable_00000001411DA7B0*)new Object4_1411DA900;
    Instance_141D20FA0::default_instance_ = (Deletable_00000001411DA7B0*)new Object5_1411DA900;
    Instance_141D20FC0::default_instance_ = (Deletable_00000001411DA7B0*)new Object6_1411DA900;
    Instance_141D20FC8::default_instance_ = (Deletable_00000001411DA7B0*)new Object7_1411DA900;
    ((Links1_1411DA900*)Instance_141D20F98::default_instance_)->InitAsDefaultInstance();
    ((Links2_1411DA900*)Instance_141D20FA0::default_instance_)->InitAsDefaultInstance();
    ((Links3_1411DA900*)Instance_141D20FC0::default_instance_)->InitAsDefaultInstance();
    ((Links4_1411DA900*)Instance_141D20FC8::default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570(&sub_00000001411DA7B0);
}
