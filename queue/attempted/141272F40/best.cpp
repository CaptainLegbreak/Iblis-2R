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
void sub_000000014005F130(void* pOwner, void* pData, __int64 nCount);   // 0x000000014005F130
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
        sub_000000014005F130((void*)&message_, (void*)szText, (__int64)(N - 1));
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

struct ProtoString_1413B9650;
struct Message_141E102B8;
struct Owner_141274DA0;
struct Parent_1412764C0;
struct Defaults_141278670;
struct Deletable_000000014126A160;
struct Message_141E10298;
struct Constructed_141275290;
struct Message_141E102B8
{
    static Message_141E102B8* default_instance_;   // 0x0000000141E102B8
};
struct Message_141E10298
{
    static Owner_141274DA0* default_instance_;   // 0x0000000141E10298
};
struct Constructed_141275290
{
    Constructed_141275290();   // 0x0000000141275290
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x60];
};
struct Parent_1412764C0
{
    static Parent_1412764C0* default_instance_;   // 0x0000000141E10278
};
struct Defaults_141278670
{
    static Defaults_141278670* default_instance_;   // 0x0000000141E10290
};
void protobuf_AddDesc_141226AF0();   // 0x0000000141226AF0
void sub_000000014126A2D0();   // 0x000000014126A2D0
void protobuf_AddDesc_141208C40();   // 0x0000000141208C40
extern const char g_00000001417EA830[];   // 0x00000001417EA830
void sub_0000000141272AA0(void* p1, void* p2);   // 0x0000000141272AA0
extern void* g_00000001417EB598[];   // 0x00000001417EB598
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
// file-local here: the link knew that nobody takes the address of a default instance pointer
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417EBA98[];   // 0x00000001417EBA98
extern const char g_00000001417EB6E0[];   // 0x00000001417EB6E0
extern void* g_0000000141E10280;   // 0x0000000141E10280
extern char g_00000001417EB500[];   // 0x00000001417EB500
extern void* g_0000000141E102D0;   // 0x0000000141E102D0
extern const char g_00000001417EB9D8[];   // 0x00000001417EB9D8
extern void* g_0000000141E102A8;   // 0x0000000141E102A8
extern const char g_00000001417EB940[];   // 0x00000001417EB940
extern void* g_0000000141E102A0;   // 0x0000000141E102A0
extern const char g_00000001417EB3C0[];   // 0x00000001417EB3C0
extern void* g_00000001417EB630[];   // 0x00000001417EB630
extern void* g_0000000141E102C8;   // 0x0000000141E102C8
extern char g_00000001417EB458[];   // 0x00000001417EB458
extern void* g_0000000141E10288;   // 0x0000000141E10288
extern const char g_00000001417EB8A8[];   // 0x00000001417EB8A8
extern void* g_0000000141E102B0;   // 0x0000000141E102B0
extern const char g_00000001417EA040[];   // 0x00000001417EB810
extern void* g_0000000141E102C0;   // 0x0000000141E102C0
extern void* g_0000000141DDCE70;   // 0x0000000141E0FE58
extern Deletable_000000014126A160* g_0000000141E10248;   // 0x0000000141E10248
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_0000000141272D20();   // 0x0000000141272D20
void protobuf_AddDesc_141272F40();   // 0x0000000141272F40

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object1_141272F40
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object1_141272F40()
    {
        pVtbl = g_00000001417EB598;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_141272F40
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    bool n28;
    char pad29[0x3];
    int n2C;
    void* p30;
    Object2_141272F40()
    {
        pVtbl = g_00000001417EBA98;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        n28 = 1;
        n2C = 0;
        p30 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_141272F40
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object3_141272F40()
    {
        pVtbl = g_00000001417EB6E0;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_141272F40
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    Object5_141272F40()
    {
        pVtbl = g_00000001417EB500;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_141272F40
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    char pad28[0x8];
    void* p30;
    void* p38;
    int n40;
    char pad44[0x4];
    void* p48;
    void* p50;
    int n58;
    char pad5C[0x4];
    void* p60;
    void* p68;
    int n70;
    char pad74[0x4];
    Object6_141272F40()
    {
        pVtbl = g_00000001417EB9D8;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        n40 = 0;
        p48 = nullptr;
        p50 = nullptr;
        n58 = 0;
        p60 = nullptr;
        p68 = nullptr;
        n70 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_141272F40
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    char pad28[0x8];
    Object7_141272F40()
    {
        pVtbl = g_00000001417EB940;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_141272F40
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    bool n38;
    char pad39[0x7];
    Object8_141272F40()
    {
        pVtbl = g_00000001417EB3C0;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p30 = (void*)pEmpty;
        p18 = nullptr;
        n38 = 0;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_141272F40
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object9_141272F40()
    {
        pVtbl = g_00000001417EB630;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_141272F40
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    char pad1C[0x4];
    Object10_141272F40()
    {
        pVtbl = g_00000001417EB458;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object11_141272F40
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    int n20;
    char pad24[0x4];
    Object11_141272F40()
    {
        pVtbl = g_00000001417EB8A8;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        n20 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object12_141272F40
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object12_141272F40()
    {
        pVtbl = g_00000001417EA040;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_141272F40
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141DDCE70 == nullptr)
            protobuf_AddDesc_141208C40();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141DDCE70;
        if (g_0000000141DDCE70 == nullptr)
            protobuf_AddDesc_141208C40();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141DDCE70;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_141272F40
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10248 == nullptr)
            sub_000000014126A2D0();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E10248;
        if (g_0000000141E102A8 == nullptr)
            protobuf_AddDesc_141272F40();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E102A8;
        if (Message_141E102B8::default_instance_ == nullptr)
            protobuf_AddDesc_141272F40();
        *(void**)((char*)this + 0x30) = (void*)Message_141E102B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_141272F40
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10248 == nullptr)
            sub_000000014126A2D0();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E10248;
        if (g_0000000141E10248 == nullptr)
            sub_000000014126A2D0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E10248;
        if (g_0000000141E102A0 == nullptr)
            protobuf_AddDesc_141272F40();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E102A0;
        if (g_0000000141E10280 == nullptr)
            protobuf_AddDesc_141272F40();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141E10280;
        if (g_0000000141E10280 == nullptr)
            protobuf_AddDesc_141272F40();
        *(void**)((char*)this + 0x48) = (void*)g_0000000141E10280;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_141272F40
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10248 == nullptr)
            sub_000000014126A2D0();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E10248;
    }
};

// 0x0000000141272F40
void protobuf_AddDesc_141272F40()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 355 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\connection_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 356
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_141226AF0();
    sub_000000014126A2D0();
    protobuf_AddDesc_141208C40();
    sub_0000000140A808C0(g_00000001417EA830, 2822);
    InternalRegisterGeneratedFile("bgs/low/pb/client/connection_service.proto", (void (*)(void*, void*))&sub_0000000141272AA0);
    Message_141E102B8::default_instance_ = (Message_141E102B8*)new Object1_141272F40;
    Message_141E10298::default_instance_ = (Owner_141274DA0*)new Object2_141272F40;
    g_0000000141E10280 = (void*)new Object3_141272F40;
    Parent_1412764C0::default_instance_ = (Parent_1412764C0*)new Constructed_141275290;
    g_0000000141E102D0 = (void*)new Object5_141272F40;
    g_0000000141E102A8 = (void*)new Object6_141272F40;
    g_0000000141E102A0 = (void*)new Object7_141272F40;
    Defaults_141278670::default_instance_ = (Defaults_141278670*)new Object8_141272F40;
    g_0000000141E102C8 = (void*)new Object9_141272F40;
    g_0000000141E10288 = (void*)new Object10_141272F40;
    g_0000000141E102B0 = (void*)new Object11_141272F40;
    g_0000000141E102C0 = (void*)new Object12_141272F40;
    ((Links1_141272F40*)Message_141E102B8::default_instance_)->InitAsDefaultInstance();
    ((Links2_141272F40*)Message_141E10298::default_instance_)->InitAsDefaultInstance();
    ((Links3_141272F40*)Parent_1412764C0::default_instance_)->InitAsDefaultInstance();
    ((Links4_141272F40*)Defaults_141278670::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_0000000141272D20);
}
