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

struct Deletable_00000001411C5270;
struct Message_14121E4C0;
struct Defaults_14121ECE0;
struct Message_141E0FF58;
struct Message_141E0FF60;
struct Message141221330;
struct Message_141E0FF88;
struct Object_141222380;
struct Message_14121E4C0
{
    static Message_14121E4C0* default_instance_;   // 0x0000000141E0FF68
};
struct Defaults_14121ECE0
{
    static Defaults_14121ECE0* default_instance_;   // 0x0000000141E0FF48
};
struct Message_141E0FF58
{
    static Message_141E0FF58* default_instance_;   // 0x0000000141E0FF58
};
struct Message_141E0FF60
{
    static Message_141E0FF60* default_instance_;   // 0x0000000141E0FF60
};
struct Message141221330
{
    static Message141221330* default_instance_;   // 0x0000000141E0FF50
};
struct Message_141E0FF88
{
    static Message_141E0FF88* default_instance_;   // 0x0000000141E0FF88
};
struct Object_141222380
{
    static Object_141222380* default_instance_;   // 0x0000000141E0FF70
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();   // 0x00000001411C52E0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto();   // 0x0000000141192A20
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x000000014126A2D0
extern const char g_00000001417DFCA0[];   // 0x00000001417DFCA0
void* sub_000000014121D000(void* pArg1, void* pArg2);   // 0x000000014121D000
extern void* g_00000001417E05C0[];   // 0x00000001417E05C0
extern const char g_00000001417E0788[];   // 0x00000001417E0788
extern char g_00000001417E0658[];   // 0x00000001417E0658
extern char g_00000001417E0978[];   // 0x00000001417E0978
extern void* g_00000001417E08D0[];   // 0x00000001417E08D0
struct Deletable_0000000140714120;
extern Deletable_0000000140714120* g_0000000141E0FF80;   // 0x0000000141E0FF80
extern void* g_00000001417E06F0[];   // 0x00000001417E06F0
extern const char g_00000001417E0820[];   // 0x00000001417E0820
extern void* g_00000001417E0A28[];   // 0x00000001417E0A28
extern Deletable_0000000140714120* g_0000000141E0FF78;   // 0x0000000141E0FF78
extern void* g_00000001417E0AC0[];   // 0x00000001417E0AC0
// file-local here: the link knew that nobody takes the address of a default instance pointer
static Deletable_00000001411C5270* g_0000000141E0FB80;   // 0x0000000141E0FB80
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_000000014121D1E0();   // 0x000000014121D1E0

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object1_14121D380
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
    void* p48;
    int n50;
    char pad54[0x4];
    Object1_14121D380()
    {
        pVtbl = g_00000001417E05C0;
        p08 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        n50 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_14121D380
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object2_14121D380()
    {
        pVtbl = g_00000001417E0788;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_14121D380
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
    void* p38;
    bool n40;
    char pad41[0x7];
    Object3_14121D380()
    {
        pVtbl = g_00000001417E0658;
        p08 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        n40 = 0;
        p38 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_14121D380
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
    void* p38;
    Object4_14121D380()
    {
        pVtbl = g_00000001417E0978;
        p08 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p38 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_14121D380
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object5_14121D380()
    {
        pVtbl = (const char*)g_00000001417E08D0;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_14121D380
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
    void* p38;
    void* p40;
    void* p48;
    void* p50;
    int n58;
    char pad5C[0x4];
    void* p60;
    Object6_14121D380()
    {
        pVtbl = g_00000001417E06F0;
        p08 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        p50 = nullptr;
        n58 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p60 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_14121D380
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    int n20;
    char pad24[0x4];
    Object7_14121D380()
    {
        pVtbl = g_00000001417E0820;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        n20 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_14121D380
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object8_14121D380()
    {
        pVtbl = (const char*)g_00000001417E0A28;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_14121D380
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
    void* p38;
    Object9_14121D380()
    {
        pVtbl = g_00000001417E0AC0;
        p08 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p38 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_14121D380
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_14121D380
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_14121D380
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_14121D380
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_14121D380
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_14121D380
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links7_14121D380
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
    }
};

// 0x000000014121D380
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 281 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\presence_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 282
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A808C0(g_00000001417DFCA0, 2283);
    InternalRegisterGeneratedFile("bgs/low/pb/client/presence_service.proto", (void (*)(void*, void*))&sub_000000014121D000);
    Message_14121E4C0::default_instance_ = (Message_14121E4C0*)new Object1_14121D380;
    Defaults_14121ECE0::default_instance_ = (Defaults_14121ECE0*)new Object2_14121D380;
    Message_141E0FF58::default_instance_ = (Message_141E0FF58*)new Object3_14121D380;
    Message_141E0FF60::default_instance_ = (Message_141E0FF60*)new Object4_14121D380;
    g_0000000141E0FF80 = (Deletable_0000000140714120*)(new Object5_14121D380);
    Message141221330::default_instance_ = (Message141221330*)new Object6_14121D380;
    Message_141E0FF88::default_instance_ = (Message_141E0FF88*)new Object7_14121D380;
    g_0000000141E0FF78 = (Deletable_0000000140714120*)(new Object8_14121D380);
    Object_141222380::default_instance_ = (Object_141222380*)new Object9_14121D380;
    ((Links1_14121D380*)Message_14121E4C0::default_instance_)->InitAsDefaultInstance();
    ((Links2_14121D380*)Defaults_14121ECE0::default_instance_)->InitAsDefaultInstance();
    ((Links3_14121D380*)Message_141E0FF58::default_instance_)->InitAsDefaultInstance();
    ((Links4_14121D380*)Message_141E0FF60::default_instance_)->InitAsDefaultInstance();
    ((Links5_14121D380*)Message141221330::default_instance_)->InitAsDefaultInstance();
    ((Links6_14121D380*)Message_141E0FF88::default_instance_)->InitAsDefaultInstance();
    ((Links7_14121D380*)Object_141222380::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_000000014121D1E0);
}
