// The generated registration of one protobuf file: checks that the library is starting up, 
// builds the default instances and links them. Written by a generator from the disassembly.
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
// Message_141529C80::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141529C80;
namespace Instance_141E113C0
{
static Message_141529C80* default_instance_;   // 0x0000000141E113C0
}

struct Message_141528CA0;
struct Message_141529C80;
extern char g_00000001418218A8[];   // 0x00000001418218A8
void sub_0000000141528CA0(Message_141528CA0* pObject);   // 0x0000000141528CA0
extern const char g_0000000141821848[];   // 0x0000000141821848
// file-local here: the link knew that nobody takes the address of a default instance pointer
static void* g_0000000141E113B8;   // 0x0000000141E113B8
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_0000000141528570();   // 0x0000000141528570
void protobuf_AddDesc_1415285B0();   // 0x00000001415285B0

// A string with a 16-byte inline buffer.
struct LiteString_1415285B0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1415285B0()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full)
    {
        *pData = 0;
    }
};

struct Object1_1415285B0
{
    const void* pVtbl;
    LiteString_1415285B0 tText08;
    char pad30[0x88];
    Object1_1415285B0()
        : pVtbl(g_00000001418218A8)
    {
        
        sub_0000000141528CA0((Message_141528CA0*)this);
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_1415285B0
{
    const void* pVtbl;
    LiteString_1415285B0 tText08;
    unsigned aHasBits[1];
    int n34;
    int n38;
    int n3C;
    int n40;
    int n44;
    Object2_1415285B0()
        : pVtbl(g_0000000141821848)
    {
        
        n34 = 0;
        n38 = 0;
        n3C = 0;
        n40 = 0;
        n44 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1415285B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E113B8 == nullptr)
            protobuf_AddDesc_1415285B0();
        *(void**)((char*)this + 0x90) = (void*)g_0000000141E113B8;
        if (g_0000000141E113B8 == nullptr)
            protobuf_AddDesc_1415285B0();
        *(void**)((char*)this + 0xA0) = (void*)g_0000000141E113B8;
        if (g_0000000141E113B8 == nullptr)
            protobuf_AddDesc_1415285B0();
        *(void**)((char*)this + 0xA8) = (void*)g_0000000141E113B8;
        if (g_0000000141E113B8 == nullptr)
            protobuf_AddDesc_1415285B0();
        *(void**)((char*)this + 0xB0) = (void*)g_0000000141E113B8;
    }
};

// 0x00000001415285B0
void protobuf_AddDesc_1415285B0()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 36 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\telemetry-standard-messages-blizzard\\1.0.1\\src\\standard\\network\\udp_quality_sample.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 37
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    Instance_141E113C0::default_instance_ = (Message_141529C80*)new Object1_1415285B0;
    g_0000000141E113B8 = (void*)new Object2_1415285B0;
    ((Links1_1415285B0*)Instance_141E113C0::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_0000000141528570);
}
