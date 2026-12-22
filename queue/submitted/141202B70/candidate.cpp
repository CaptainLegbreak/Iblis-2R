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
// Object_141203900::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_0000000141202AD0;
namespace Instance_141E0FE40
{
static Deletable_0000000141202AD0* default_instance_;   // 0x0000000141E0FE40
}
// Deletable_0000000141202AD0::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_0000000141202AD0;
namespace Instance_141E0FE38
{
static Deletable_0000000141202AD0* default_instance_;   // 0x0000000141E0FE38
}
// Deletable_0000000141202AD0::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_0000000141202AD0;
namespace Instance_141E0FE30
{
static Deletable_0000000141202AD0* default_instance_;   // 0x0000000141E0FE30
}

struct ProtoString_1413B9650;
struct Deletable_0000000141202AD0;
struct Deletable_0000000141256830;
struct Object_141203900;
void sub_0000000141173F50();   // 0x0000000141173F50
void sub_00000001412A86C0();   // 0x00000001412A86C0
void sub_000000014126A2D0();   // 0x000000014126A2D0
void sub_00000001412568A0();   // 0x00000001412568A0
void sub_00000001412A63B0();   // 0x00000001412A63B0
extern const char g_00000001417DC780[];   // 0x00000001417DC780
void* sub_0000000141202A20(void* p1, void* p2);   // 0x0000000141202A20
extern const char g_00000001417DC5D0[];   // 0x00000001417DC5D0
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
// file-local here: the link knew that nobody takes the address of a default instance pointer
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_00000001417DC668[];   // 0x00000001417DC668
extern const char g_00000001417DC538[];   // 0x00000001417DC538
static void* g_0000000141E0F8C8;   // 0x0000000141E0F8C8
static void* g_0000000141DDCE70;   // 0x0000000141E10490
static Deletable_0000000141256830* g_0000000141E10168;   // 0x0000000141E10168
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_0000000141202AD0();   // 0x0000000141202AD0

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object1_141202B70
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
    int n58;
    char pad5C[0x4];
    Object1_141202B70()
    {
        pVtbl = g_00000001417DC5D0;
        p08 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        n40 = 0;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p28 = (void*)pEmpty;
        p18 = nullptr;
        p20 = nullptr;
        p48 = nullptr;
        n58 = 0;
        p50 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_141202B70
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object2_141202B70()
    {
        pVtbl = g_00000001417DC668;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p28 = (void*)pEmpty;
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_141202B70
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object3_141202B70()
    {
        pVtbl = g_00000001417DC538;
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

// Points the default instance at the default instances of its message fields.
struct Links1_141202B70
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
        if (g_0000000141E0F8C8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8C8;
        if (g_0000000141DDCE70 == nullptr)
            sub_00000001412A63B0();
        *(void**)((char*)this + 0x50) = (void*)g_0000000141DDCE70;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_141202B70
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
        if (g_0000000141E10168 == nullptr)
            sub_00000001412568A0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E10168;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_141202B70
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
    }
};

// 0x0000000141202B70
void protobuf_AddDesc_141202B70()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 140 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\whisper_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 141
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    sub_0000000141173F50();
    sub_00000001412A86C0();
    sub_000000014126A2D0();
    sub_00000001412568A0();
    sub_00000001412A63B0();
    sub_0000000140A808C0(g_00000001417DC780, 763);
    InternalRegisterGeneratedFile("bgs/low/pb/client/whisper_types.proto", (void (*)(void*, void*))&sub_0000000141202A20);
    Instance_141E0FE40::default_instance_ = (Deletable_0000000141202AD0*)new Object1_141202B70;
    Instance_141E0FE38::default_instance_ = (Deletable_0000000141202AD0*)new Object2_141202B70;
    Instance_141E0FE30::default_instance_ = (Deletable_0000000141202AD0*)new Object3_141202B70;
    ((Links1_141202B70*)Instance_141E0FE40::default_instance_)->InitAsDefaultInstance();
    ((Links2_141202B70*)Instance_141E0FE38::default_instance_)->InitAsDefaultInstance();
    ((Links3_141202B70*)Instance_141E0FE30::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_0000000141202AD0);
}
