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
// Object_14114FAB0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_14114F550;
namespace Instance_141D20A28
{
static Message_14114F550* default_instance_;   // 0x0000000141D20A28
}

struct ProtoString_14132B2C0;
struct Message_14114F550;
struct Object_14114FAB0;
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();   // 0x000000014120A3A0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fattribute_types_2eproto();   // 0x00000001411422D0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();   // 0x000000014121F9A0
extern const char g_00000001416E6EE0[];   // 0x00000001416E6EE0
void* sub_000000014114BDD0(void*,void*);   // 0x000000014114BDD0
extern const char g_00000001416E7760[];   // 0x00000001416E7760
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// file-local here: the link knew that nobody takes the address of a default instance pointer
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
static void* g_0000000141D209E0;   // 0x0000000141D209E0
static void* g_0000000141E77808;   // 0x0000000141E77808
extern const char g_00000001416E7C58[];   // 0x00000001416E7C58
static void* g_0000000141D209C8;   // 0x0000000141D209C8
extern char g_00000001416E7BC0[];   // 0x00000001416E7BC0
static void* g_0000000141D20A18;   // 0x0000000141D20A18
extern const char g_00000001416E79C0[];   // 0x00000001416E79C0
static void* g_0000000141D20A10;   // 0x0000000141D20A10
extern const char g_00000001416E7890[];   // 0x00000001416E7890
static void* g_0000000141D20A08;   // 0x0000000141D20A08
extern const char g_00000001416E7E20[];   // 0x00000001416E7E20
extern void* g_00000001416E7928[];   // 0x00000001416E7928
static void* g_0000000141D209F8;   // 0x0000000141D209F8
extern const char g_00000001416E77F8[];   // 0x00000001416E77F8
static void* g_0000000141D209D0;   // 0x0000000141D209D0
extern char g_00000001416E7B08[];   // 0x00000001416E7B08
static void* g_0000000141D20A20;   // 0x0000000141D20A20
extern const char g_00000001416E7EB8[];   // 0x00000001416E7EB8
static void* g_0000000141D209F0;   // 0x0000000141D209F0
extern const char g_00000001416E7D88[];   // 0x00000001416E7D88
static void* g_0000000141D20A00;   // 0x0000000141D20A00
extern const char g_00000001416E7A70[];   // 0x00000001416E7A70
static void* g_0000000141D209E8;   // 0x0000000141D209E8
extern char g_00000001416E7CF0[];   // 0x00000001416E7CF0
static void* g_0000000141D209D8;   // 0x0000000141D209D8
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_000000014114C080();   // 0x000000014114C080
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();   // 0x000000014114C310

void sub_0000000140A06B30(const void* pEncoded, int nSize);   // 0x0000000140A06B30
void* sub_00000001409F0070();   // 0x00000001409F0070
void sub_00000001409F0110(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x00000001409F0110
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_00000001409F0070();
    sub_00000001409F0110(pFactory, szFile, pfnRegister);
}


struct Object1_14114C310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    char pad20[0x8];
    int n28;
    char pad2C[0x4];
    Object1_14114C310()
    {
        pVtbl = g_00000001416E7760;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        n28 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_14114C310
{
    char a00[16];
    char a10[16];
    Object2_14114C310()
    {
        memset(a00, 0, sizeof(a00));
        memset(a10, 0, sizeof(a10));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_14114C310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    int n30;
    char pad34[0x4];
    Object3_14114C310()
    {
        pVtbl = g_00000001416E7C58;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n30 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_14114C310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    char pad1C[0x4];
    Object4_14114C310()
    {
        pVtbl = g_00000001416E7BC0;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_14114C310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    bool n18;
    char pad19[0x7];
    Object5_14114C310()
    {
        pVtbl = g_00000001416E79C0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n18 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_14114C310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object6_14114C310()
    {
        pVtbl = g_00000001416E7890;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p28 = (void*)pEmpty;
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_14114C310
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
    void* p40;
    int n48;
    char pad4C[0x4];
    void* p50;
    void* p58;
    Object7_14114C310()
    {
        pVtbl = g_00000001416E7E20;
        p08 = nullptr;
        p38 = nullptr;
        p40 = nullptr;
        n48 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        p50 = nullptr;
        p58 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_14114C310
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
    Object8_14114C310()
    {
        pVtbl = g_00000001416E7928;
        p08 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        n40 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p18 = nullptr;
        p28 = nullptr;
        p48 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_14114C310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    int n20;
    char pad24[0x4];
    Object9_14114C310()
    {
        pVtbl = g_00000001416E77F8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        n20 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_14114C310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object10_14114C310()
    {
        pVtbl = g_00000001416E7B08;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object11_14114C310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object11_14114C310()
    {
        pVtbl = g_00000001416E7EB8;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object12_14114C310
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
    int n50;
    char pad54[0x4];
    Object12_14114C310()
    {
        pVtbl = g_00000001416E7D88;
        p08 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        n40 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p28 = (void*)pEmpty;
        p18 = nullptr;
        n50 = 0;
        p48 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object13_14114C310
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
    int n38;
    char pad3C[0x4];
    Object13_14114C310()
    {
        pVtbl = g_00000001416E7A70;
        p08 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        n38 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object14_14114C310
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
    Object14_14114C310()
    {
        pVtbl = g_00000001416E7CF0;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p28 = (void*)pEmpty;
        p18 = nullptr;
        n30 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_14114C310
{
    __forceinline void InitAsDefaultInstance()
    {
        *(void**)((char*)this + 0x8) = (void*)g_0000000141CFBD30;
        *(void**)((char*)this + 0x10) = (void*)g_0000000141CFBD30;
        *(void**)((char*)this + 0x18) = (void*)g_0000000141CFBD30;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_14114C310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20A08 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D20A08;
        if (g_0000000141D20A08 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141D20A08;
    }
};

// 0x000000014114C310
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 394 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\friends_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 395
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fattribute_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();
    sub_0000000140A06B30(g_00000001416E6EE0, 1928);
    InternalRegisterGeneratedFile("bgs/low/pb/client/api/client/v2/friends_types.proto", (void (*)(void*, void*))&sub_000000014114BDD0);
    g_0000000141D209E0 = (void*)new Object1_14114C310;
    g_0000000141E77808 = (void*)new Object2_14114C310;
    g_0000000141D209C8 = (void*)new Object3_14114C310;
    g_0000000141D20A18 = (void*)new Object4_14114C310;
    g_0000000141D20A10 = (void*)new Object5_14114C310;
    g_0000000141D20A08 = (void*)new Object6_14114C310;
    Instance_141D20A28::default_instance_ = (Message_14114F550*)new Object7_14114C310;
    g_0000000141D209F8 = (void*)new Object8_14114C310;
    g_0000000141D209D0 = (void*)new Object9_14114C310;
    g_0000000141D20A20 = (void*)new Object10_14114C310;
    g_0000000141D209F0 = (void*)new Object11_14114C310;
    g_0000000141D20A00 = (void*)new Object12_14114C310;
    g_0000000141D209E8 = (void*)new Object13_14114C310;
    g_0000000141D209D8 = (void*)new Object14_14114C310;
    *(void**)((char*)g_0000000141E77808 + 0x0) = nullptr;
    ((Links1_14114C310*)g_0000000141E77808)->InitAsDefaultInstance();
    ((Links2_14114C310*)Instance_141D20A28::default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570(&sub_000000014114C080);
}
