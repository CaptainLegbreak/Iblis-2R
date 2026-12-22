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
// IObject::default_instance_, file-local here: the link knew that nobody takes its address
struct IObject;
namespace Message_1413E4800_file
{
static IObject* default_instance_;   // 0x0000000141E10798
}

struct IProvider;
struct IObject;
void sub_00000001413BCB00();   // 0x00000001413BCB00
void sub_000000014141C670();   // 0x000000014141C670
extern const char g_0000000141807E30[];   // 0x0000000141807E30
extern const char g_0000000141807DD0[];   // 0x0000000141807DD0
// file-local here: the link knew that nobody takes the address of a default instance pointer
static IProvider* g_0000000141E107A0;   // 0x0000000141E107A0
static void* g_0000000141E109F0;   // 0x0000000141E109F0
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_00000001413E4010();   // 0x00000001413E4010

// A string with a 16-byte inline buffer.
struct LiteString_1413E4050
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1413E4050()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full)
    {
        *pData = 0;
    }
};

struct Object1_1413E4050
{
    const void* pVtbl;
    LiteString_1413E4050 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object1_1413E4050()
        : pVtbl(g_0000000141807E30)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_1413E4050
{
    const void* pVtbl;
    LiteString_1413E4050 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object2_1413E4050()
        : pVtbl(g_0000000141807DD0)
    {
        
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1413E4050
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E109F0 == nullptr)
            sub_000000014141C670();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141E109F0;
    }
};

// 0x00000001413E4050
void protobuf_AddDesc_1413E4050()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 37 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\limited_time_event.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 38
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    sub_00000001413BCB00();
    sub_000000014141C670();
    Message_1413E4800_file::default_instance_ = (IObject*)new Object1_1413E4050;
    g_0000000141E107A0 = (IProvider*)new Object2_1413E4050;
    ((Links1_1413E4050*)Message_1413E4800_file::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_00000001413E4010);
}
