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
// Message_141D20E78::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411BA300;
namespace Instance_141D20E78
{
static Message_1411BA300* default_instance_;   // 0x0000000141D20E78
}
// Message_1411BBEE0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411BBEE0;
namespace Instance_141D20E08
{
static Message_1411BBEE0* default_instance_;   // 0x0000000141D20E08
}
// Message_141D20E50::default_instance_, file-local here: the link knew that nobody takes its address
namespace Instance_141D20E50
{
static void* default_instance_;   // 0x0000000141D20E50
}
// Message_1411BE460::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411BE460;
namespace Instance_141D20E48
{
static Message_1411BE460* default_instance_;   // 0x0000000141D20E48
}

struct Message_1411BA300;
struct Message_1411BBEE0;
struct Message_1411BE460;
struct Message_141D20E78;
struct Message_141D20E50;
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();   // 0x000000014114C310
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x00000001411E5930
extern const char g_00000001416F55F0[];   // 0x00000001416F55F0
void sub_00000001411B7720(void* p1, void* p2);   // 0x00000001411B7720
extern void* g_00000001416F6AC8[];   // 0x00000001416F6AC8
// file-local here: the link knew that nobody takes the address of a default instance pointer
static void* g_0000000141D20E38;   // 0x0000000141D20E38
extern const char g_00000001416F6C90[];   // 0x00000001416F6C90
static void* g_0000000141D20E70;   // 0x0000000141D20E70
extern const char g_00000001416F6DC0[];   // 0x00000001416F6DC0
static void* g_0000000141D20E20;   // 0x0000000141D20E20
extern void* g_00000001416F66A0[];   // 0x00000001416F66A0
static void* g_0000000141D20E10;   // 0x0000000141D20E10
extern const char g_00000001416F6B60[];   // 0x00000001416F6B60
static void* g_0000000141D20E40;   // 0x0000000141D20E40
extern void* g_00000001416F6A30[];   // 0x00000001416F6A30
static void* g_0000000141D20E28;   // 0x0000000141D20E28
extern const char g_00000001416F6868[];   // 0x00000001416F6868
extern void* g_00000001416F6E58[];   // 0x00000001416F6E58
static void* g_0000000141D20E80;   // 0x0000000141D20E80
extern char g_00000001416F67D0[];   // 0x00000001416F67D0
static void* g_0000000141D20E58;   // 0x0000000141D20E58
extern const char g_00000001416F6570[];   // 0x00000001416F6570
static void* g_0000000141D20E88;   // 0x0000000141D20E88
extern char g_00000001416F64D8[];   // 0x00000001416F64D8
static void* g_0000000141D20E90;   // 0x0000000141D20E90
extern const char g_00000001416F6900[];   // 0x00000001416F6900
static void* g_0000000141D20E18;   // 0x0000000141D20E18
extern const char g_00000001416F6D28[];   // 0x00000001416F6D28
extern const char g_00000001416F6738[];   // 0x00000001416F6738
static void* g_0000000141D20E98;   // 0x0000000141D20E98
extern const char g_00000001416F6BF8[];   // 0x00000001416F6BF8
static void* g_0000000141D20E30;   // 0x0000000141D20E30
extern void* g_00000001416F6EF0[];   // 0x00000001416F6EF0
extern const char g_00000001416F6440[];   // 0x00000001416F6440
static void* g_0000000141D20E60;   // 0x0000000141D20E60
extern const char g_00000001416F6998[];   // 0x00000001416F6998
static void* g_0000000141D20E68;   // 0x0000000141D20E68
extern const char g_00000001416F6608[];   // 0x00000001416F6608
static void* g_0000000141D20A10;   // 0x0000000141D20A10
static void* g_0000000141D209E0;   // 0x0000000141D209E0
static void* g_0000000141D209C8;   // 0x0000000141D209C8
static void* g_0000000141D20A18;   // 0x0000000141D20A18
static void* g_0000000141D209F0;   // 0x0000000141D209F0
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_00000001411B7AF0();   // 0x00000001411B7AF0

void sub_0000000140A06B30(const void* pEncoded, int nSize);   // 0x0000000140A06B30
void* sub_00000001409F0070();   // 0x00000001409F0070
void sub_00000001409F0110(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x00000001409F0110
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_00000001409F0070();
    sub_00000001409F0110(pFactory, szFile, pfnRegister);
}


struct Object1_1411B7E50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object1_1411B7E50()
    {
        pVtbl = g_00000001416F6AC8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_1411B7E50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object2_1411B7E50()
    {
        pVtbl = g_00000001416F6C90;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_1411B7E50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object3_1411B7E50()
    {
        pVtbl = g_00000001416F6DC0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_1411B7E50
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
    Object4_1411B7E50()
    {
        pVtbl = (const char*)g_00000001416F66A0;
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

struct Object5_1411B7E50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object5_1411B7E50()
    {
        pVtbl = g_00000001416F6B60;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_1411B7E50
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
    Object6_1411B7E50()
    {
        pVtbl = (const char*)g_00000001416F6A30;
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

struct Object7_1411B7E50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object7_1411B7E50()
    {
        pVtbl = g_00000001416F6868;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_1411B7E50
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
    Object8_1411B7E50()
    {
        pVtbl = (const char*)g_00000001416F6E58;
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

struct Object9_1411B7E50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object9_1411B7E50()
    {
        pVtbl = g_00000001416F67D0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_1411B7E50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    bool n18;
    char pad19[0x7];
    Object10_1411B7E50()
    {
        pVtbl = g_00000001416F6570;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n18 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object11_1411B7E50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object11_1411B7E50()
    {
        pVtbl = g_00000001416F64D8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object12_1411B7E50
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
    Object12_1411B7E50()
    {
        pVtbl = g_00000001416F6900;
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

struct Object13_1411B7E50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object13_1411B7E50()
    {
        pVtbl = g_00000001416F6D28;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object14_1411B7E50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object14_1411B7E50()
    {
        pVtbl = g_00000001416F6738;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object15_1411B7E50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object15_1411B7E50()
    {
        pVtbl = g_00000001416F6BF8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object16_1411B7E50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object16_1411B7E50()
    {
        pVtbl = g_00000001416F6EF0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object17_1411B7E50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object17_1411B7E50()
    {
        pVtbl = g_00000001416F6440;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object18_1411B7E50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object18_1411B7E50()
    {
        pVtbl = g_00000001416F6998;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object19_1411B7E50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object19_1411B7E50()
    {
        pVtbl = g_00000001416F6608;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1411B7E50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20A10 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20A10;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1411B7E50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D209E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D209E0;
        if (g_0000000141D209C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D209C8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1411B7E50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20A18 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D20A18;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_1411B7E50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D209F0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D209F0;
    }
};

// 0x00000001411B7E50
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 490 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\friends_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 491
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A06B30(g_00000001416F55F0, 3457);
    InternalRegisterGeneratedFile("bgs/low/pb/client/api/client/v2/friends_service.proto", (void (*)(void*, void*))&sub_00000001411B7720);
    g_0000000141D20E38 = (void*)new Object1_1411B7E50;
    g_0000000141D20E70 = (void*)new Object2_1411B7E50;
    g_0000000141D20E20 = (void*)new Object3_1411B7E50;
    g_0000000141D20E10 = (void*)new Object4_1411B7E50;
    g_0000000141D20E40 = (void*)new Object5_1411B7E50;
    g_0000000141D20E28 = (void*)new Object6_1411B7E50;
    Instance_141D20E78::default_instance_ = (Message_1411BA300*)new Object7_1411B7E50;
    g_0000000141D20E80 = (void*)new Object8_1411B7E50;
    g_0000000141D20E58 = (void*)new Object9_1411B7E50;
    g_0000000141D20E88 = (void*)new Object10_1411B7E50;
    g_0000000141D20E90 = (void*)new Object11_1411B7E50;
    g_0000000141D20E18 = (void*)new Object12_1411B7E50;
    Instance_141D20E08::default_instance_ = (Message_1411BBEE0*)new Object13_1411B7E50;
    g_0000000141D20E98 = (void*)new Object14_1411B7E50;
    g_0000000141D20E30 = (void*)new Object15_1411B7E50;
    Instance_141D20E50::default_instance_ = (void*)new Object16_1411B7E50;
    g_0000000141D20E60 = (void*)new Object17_1411B7E50;
    g_0000000141D20E68 = (void*)new Object18_1411B7E50;
    Instance_141D20E48::default_instance_ = (Message_1411BE460*)new Object19_1411B7E50;
    ((Links1_1411B7E50*)Instance_141D20E78::default_instance_)->InitAsDefaultInstance();
    ((Links2_1411B7E50*)Instance_141D20E08::default_instance_)->InitAsDefaultInstance();
    ((Links3_1411B7E50*)Instance_141D20E50::default_instance_)->InitAsDefaultInstance();
    ((Links4_1411B7E50*)Instance_141D20E48::default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570(&sub_00000001411B7AF0);
}
