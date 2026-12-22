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
// Object_14124DD40::default_instance_, file-local here: the link knew that nobody takes its address
struct Settings_14124E340;
namespace Instance_141E10108
{
static Settings_14124E340* default_instance_;   // 0x0000000141E10108
}
// Object_14124E940::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_14124E410;
namespace Instance_141E10118
{
static Message_14124E410* default_instance_;   // 0x0000000141E10118
}

struct ProtoString_1413B9650;
struct Settings_14124E340;
struct Message_14124E410;
struct Object_14124DD40;
struct Object_14124E940;
void sub_00000001411C6A30();   // 0x00000001411C6A30
void sub_0000000141173F50();   // 0x0000000141173F50
void sub_000000014126A2D0();   // 0x000000014126A2D0
extern const char g_00000001417E5360[];   // 0x00000001417E5360
void* sub_000000014124C700(void* p1, void* p2);   // 0x000000014124C700
extern const char g_00000001417E5738[];   // 0x00000001417E5738
// iblis: differs the name the tree has for it is another address's
// file-local here: the link knew that nobody takes the address of a default instance pointer
static void* g_0000000141E10100;   // 0x0000000141E10100
extern char g_00000001417E5900[];   // 0x000000014EB213B3
static void* g_0000000141E10110;   // 0x0000000141E10110
static void* g_0000000141F67528;   // 0x0000000141F67528
extern const char g_00000001417E57D0[];   // 0x00000001417E57D0
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417E5868[];   // 0x00000001417E5868
static void* g_0000000141E0F8E0;   // 0x0000000141E0F8E0
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_000000014124C7F0();   // 0x000000014124C7F0
void protobuf_AddDesc_14124C8F0();   // 0x000000014124C8F0

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object1_14124C8F0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object1_14124C8F0()
    {
        pVtbl = g_00000001417E5738;
        p08 = nullptr;
        nCachedSize = 0;
        p18 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_14124C8F0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    char pad18[0x8];
    int n20;
    char pad24[0x4];
    Object2_14124C8F0()
    {
        pVtbl = g_00000001417E5900;
        p08 = nullptr;
        nCachedSize = 0;
        n20 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_14124C8F0
{
    char a00[16];
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_14124C8F0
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
    Object4_14124C8F0()
    {
        pVtbl = g_00000001417E57D0;
        p08 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        n40 = 0;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        p18 = (void*)pEmpty;
        p20 = nullptr;
        p28 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_14124C8F0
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
    Object5_14124C8F0()
    {
        pVtbl = g_00000001417E5868;
        p08 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        n40 = 0;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        p18 = (void*)pEmpty;
        p20 = nullptr;
        p28 = nullptr;
        p48 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_14124C8F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10110 == nullptr)
            protobuf_AddDesc_14124C8F0();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E10110;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_14124C8F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10100 == nullptr)
            protobuf_AddDesc_14124C8F0();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E10100;
        if (g_0000000141E10100 == nullptr)
            protobuf_AddDesc_14124C8F0();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E10100;
    }
};

// 0x000000014124C8F0
void protobuf_AddDesc_14124C8F0()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 170 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\notification_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 171
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    sub_00000001411C6A30();
    sub_0000000141173F50();
    sub_000000014126A2D0();
    sub_0000000140A808C0(g_00000001417E5360, 834);
    InternalRegisterGeneratedFile("bgs/low/pb/client/api/client/v2/notification_types.proto", (void (*)(void*, void*))&sub_000000014124C700);
    g_0000000141E10100 = (void*)new Object1_14124C8F0;
    g_0000000141E10110 = (void*)new Object2_14124C8F0;
    g_0000000141F67528 = (void*)new Object3_14124C8F0();
    Instance_141E10108::default_instance_ = (Settings_14124E340*)new Object4_14124C8F0;
    Instance_141E10118::default_instance_ = (Message_14124E410*)new Object5_14124C8F0;
    *(int*)((char*)g_0000000141F67528 + 0x0) = 0;
    if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)g_0000000141F67528 + 0x8) = (void*)g_0000000141E0F8E0;
    ((Links1_14124C8F0*)Instance_141E10108::default_instance_)->InitAsDefaultInstance();
    ((Links2_14124C8F0*)Instance_141E10118::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_000000014124C7F0);
}
