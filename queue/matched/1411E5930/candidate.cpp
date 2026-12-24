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
// Deletable_00000001411E57C0::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_00000001411E57C0;
namespace Instance_141D21008
{
static Deletable_00000001411E57C0* default_instance_;   // 0x0000000141D21008
}
// Deletable_00000001411E57C0::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_00000001411E57C0;
namespace Instance_141D21018
{
static Deletable_00000001411E57C0* default_instance_;   // 0x0000000141D21018
}

struct Deletable_00000001411E57C0;
struct ProtoString_14132B2C0;
struct sub_00000001411E8B90_Object;
struct Constructed_1411E8B90;
struct Constructed_1411E8B90
{
    Constructed_1411E8B90();   // 0x00000001411E8B90
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0xD0];
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();   // 0x000000014120A3A0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fmethod_options_2eproto();   // 0x000000014123A800
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fmessage_options_2eproto();   // 0x0000000141211C20
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fservice_options_2eproto();   // 0x0000000141238AC0
extern const char g_00000001416FC550[];   // 0x00000001416FC550
void* sub_00000001411E5610(void* pArg1, void* pArg2);   // 0x00000001411E5610
extern const char g_00000001416FCAC0[];   // 0x00000001416FCAC0
// file-local here: the link knew that nobody takes the address of a default instance pointer
static Deletable_00000001411E57C0* g_0000000141D21028;   // 0x0000000141D21028
extern const char g_00000001416FCBF0[];   // 0x00000001416FCBF0
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
static Deletable_00000001411E57C0* Address_default_instance_;   // 0x0000000141D21040
extern const char g_00000001416FCB58[];   // 0x00000001416FCB58
static Deletable_00000001411E57C0* g_0000000141D21030;   // 0x0000000141D21030
extern const char g_00000001416FCEB0[];   // 0x00000001416FCEB0
extern const char g_00000001416FCD80[];   // 0x00000001416FCD80
static Deletable_00000001411E57C0* g_0000000141D21020;   // 0x0000000141D21020
extern const char g_00000001416FCE18[];   // 0x00000001416FCE18
extern const char g_00000001416FCC88[];   // 0x00000001416FCC88
static Deletable_00000001411E57C0* g_0000000141D21038;   // 0x0000000141D21038
static Deletable_00000001411E57C0* g_0000000141D21010;   // 0x0000000141D21010
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_00000001411E57C0();   // 0x00000001411E57C0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x00000001411E5930

void sub_0000000140A06B30(const void* pEncoded, int nSize);   // 0x0000000140A06B30
void* sub_00000001409F0070();   // 0x00000001409F0070
void sub_00000001409F0110(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x00000001409F0110
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_00000001409F0070();
    sub_00000001409F0110(pFactory, szFile, pfnRegister);
}


struct Object1_1411E5930
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object1_1411E5930()
    {
        pVtbl = g_00000001416FCAC0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_1411E5930
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    int n20;
    char pad24[0x4];
    Object2_1411E5930()
    {
        pVtbl = g_00000001416FCBF0;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        n20 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_1411E5930
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    Object3_1411E5930()
    {
        pVtbl = g_00000001416FCB58;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_1411E5930
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object4_1411E5930()
    {
        pVtbl = g_00000001416FCEB0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_1411E5930
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object5_1411E5930()
    {
        pVtbl = g_00000001416FCD80;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_1411E5930
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object6_1411E5930()
    {
        pVtbl = g_00000001416FCE18;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_1411E5930
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object7_1411E5930()
    {
        pVtbl = g_00000001416FCC88;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        p20 = (void*)pEmpty;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1411E5930
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D21030 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D21030;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1411E5930
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141D21008::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141D21008::default_instance_;
    }
};

// 0x00000001411E5930
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 263 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\rpc_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 264
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fmethod_options_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fmessage_options_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fservice_options_2eproto();
    sub_0000000140A06B30(g_00000001416FC550, 1194);
    InternalRegisterGeneratedFile("bgs/low/pb/client/rpc_types.proto", (void (*)(void*, void*))&sub_00000001411E5610);
    g_0000000141D21028 = (Deletable_00000001411E57C0*)new Object1_1411E5930;
    Address_default_instance_ = (Deletable_00000001411E57C0*)new Object2_1411E5930;
    g_0000000141D21030 = (Deletable_00000001411E57C0*)new Object3_1411E5930;
    Instance_141D21008::default_instance_ = (Deletable_00000001411E57C0*)new Object4_1411E5930;
    g_0000000141D21020 = (Deletable_00000001411E57C0*)new Object5_1411E5930;
    Instance_141D21018::default_instance_ = (Deletable_00000001411E57C0*)new Object6_1411E5930;
    g_0000000141D21038 = (Deletable_00000001411E57C0*)new Object7_1411E5930;
    g_0000000141D21010 = (Deletable_00000001411E57C0*)new Constructed_1411E8B90;
    ((Links1_1411E5930*)Instance_141D21008::default_instance_)->InitAsDefaultInstance();
    ((Links2_1411E5930*)Instance_141D21018::default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570(&sub_00000001411E57C0);
}
