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

struct sub_00000001415167D0_Msg;
struct Deletable_00000001415115F0;
struct D2Message141513260Strc;
struct D2Message1415153F0Strc;
struct D2Message141519880Strc;
struct Message_1415178D0;
struct Object_141511DB0;
struct Object_1415145A0;
struct Message_141514EF0;
struct Constructed_141513260;
struct Object_0000000141513CF0;
struct Constructed_1415153F0;
struct Object_141515980;
struct Object_141518510;
struct Constructed_141519880;
struct Message_1415178D0
{
    static Deletable_00000001415115F0* default_instance_;   // 0x0000000141E112F8
};
struct Object_141511DB0
{
    Object_141511DB0();   // 0x0000000141511DB0
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x90];
};
struct Object_1415145A0
{
    Object_1415145A0();   // 0x00000001415145A0
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x60];
};
struct Message_141514EF0
{
    static Deletable_00000001415115F0* default_instance_;   // 0x0000000141E11300
};
struct Constructed_141513260
{
    Constructed_141513260();   // 0x0000000141513260
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x50];
};
struct Object_0000000141513CF0
{
    Object_0000000141513CF0();   // 0x0000000141513CF0
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x50];
};
struct Constructed_1415153F0
{
    Constructed_1415153F0();   // 0x00000001415153F0
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x50];
};
struct Object_141515980
{
    Object_141515980();   // 0x0000000141515980
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x60];
};
struct Object_141518510
{
    Object_141518510();   // 0x0000000141518510
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x70];
};
struct Constructed_141519880
{
    Constructed_141519880();   // 0x0000000141519880
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x48];
};
extern const char g_0000000141820868[];   // 0x0000000141820868
void sub_00000001415167D0(sub_00000001415167D0_Msg* m);   // 0x00000001415167D0
extern Deletable_00000001415115F0* g_0000000141E11340;   // 0x0000000141E11340
extern Deletable_00000001415115F0* g_0000000141E11310;   // 0x0000000141E11310
extern Deletable_00000001415115F0* g_0000000141E11308;   // 0x0000000141E11308
extern Deletable_00000001415115F0* g_0000000141E11348;   // 0x0000000141E11348
extern Deletable_00000001415115F0* g_0000000141E11338;   // 0x0000000141E11338
extern const char g_00000001418209E8[];   // 0x00000001418209E8
extern Deletable_00000001415115F0* g_0000000141E11330;   // 0x0000000141E11330
extern Deletable_00000001415115F0* g_0000000141E11328;   // 0x0000000141E11328
extern const char g_00000001418207A8[];   // 0x00000001418207A8
extern Deletable_00000001415115F0* g_0000000141E11320;   // 0x0000000141E11320
extern Deletable_00000001415115F0* g_0000000141E11318;   // 0x0000000141E11318
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_00000001415115F0();   // 0x00000001415115F0
void protobuf_AddDesc_1415116F0();   // 0x00000001415116F0

// A string with a 16-byte inline buffer.
struct LiteString_1415116F0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1415116F0()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full)
    {
        *pData = 0;
    }
};

struct Object1_1415116F0
{
    const void* pVtbl;
    LiteString_1415116F0 tText08;
    char pad30[0x78];
    Object1_1415116F0()
        : pVtbl(g_0000000141820868)
    {
        
        sub_00000001415167D0((sub_00000001415167D0_Msg*)this);
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_1415116F0
{
    const void* pVtbl;
    LiteString_1415116F0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object8_1415116F0()
        : pVtbl(g_00000001418209E8)
    {
        
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_1415116F0
{
    const void* pVtbl;
    LiteString_1415116F0 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    Object10_1415116F0()
        : pVtbl(g_00000001418207A8)
    {
        
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1415116F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Message_141514EF0::default_instance_ == nullptr)
            protobuf_AddDesc_1415116F0();
        *(void**)((char*)this + 0x38) = (void*)Message_141514EF0::default_instance_;
        if (g_0000000141E11340 == nullptr)
            protobuf_AddDesc_1415116F0();
        *(void**)((char*)this + 0x50) = (void*)g_0000000141E11340;
        if (g_0000000141E11348 == nullptr)
            protobuf_AddDesc_1415116F0();
        *(void**)((char*)this + 0x58) = (void*)g_0000000141E11348;
        if (g_0000000141E11338 == nullptr)
            protobuf_AddDesc_1415116F0();
        *(void**)((char*)this + 0x80) = (void*)g_0000000141E11338;
        if (g_0000000141E11338 == nullptr)
            protobuf_AddDesc_1415116F0();
        *(void**)((char*)this + 0x88) = (void*)g_0000000141E11338;
        if (g_0000000141E11328 == nullptr)
            protobuf_AddDesc_1415116F0();
        *(void**)((char*)this + 0x90) = (void*)g_0000000141E11328;
        if (g_0000000141E11318 == nullptr)
            protobuf_AddDesc_1415116F0();
        *(void**)((char*)this + 0x98) = (void*)g_0000000141E11318;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1415116F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E11308 == nullptr)
            protobuf_AddDesc_1415116F0();
        *(void**)((char*)this + 0x50) = (void*)g_0000000141E11308;
        if (g_0000000141E11310 == nullptr)
            protobuf_AddDesc_1415116F0();
        *(void**)((char*)this + 0x58) = (void*)g_0000000141E11310;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1415116F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E11308 == nullptr)
            protobuf_AddDesc_1415116F0();
        *(void**)((char*)this + 0x48) = (void*)g_0000000141E11308;
    }
};

// 0x00000001415116F0
void protobuf_AddDesc_1415116F0()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 43 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\telemetry-standard-messages-blizzard\\1.0.1\\src\\telemetry_context.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 44
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    Message_1415178D0::default_instance_ = (Deletable_00000001415115F0*)new Object1_1415116F0;
    g_0000000141E11340 = (Deletable_00000001415115F0*)new Object_141511DB0;
    Message_141514EF0::default_instance_ = (Deletable_00000001415115F0*)new Object_1415145A0;
    g_0000000141E11310 = (Deletable_00000001415115F0*)new Constructed_141513260;
    g_0000000141E11308 = (Deletable_00000001415115F0*)new Object_0000000141513CF0;
    g_0000000141E11348 = (Deletable_00000001415115F0*)new Constructed_1415153F0;
    g_0000000141E11338 = (Deletable_00000001415115F0*)new Object_141515980;
    g_0000000141E11330 = (Deletable_00000001415115F0*)new Object8_1415116F0;
    g_0000000141E11328 = (Deletable_00000001415115F0*)new Object_141518510;
    g_0000000141E11320 = (Deletable_00000001415115F0*)new Object10_1415116F0;
    g_0000000141E11318 = (Deletable_00000001415115F0*)new Constructed_141519880;
    ((Links1_1415116F0*)Message_1415178D0::default_instance_)->InitAsDefaultInstance();
    ((Links2_1415116F0*)Message_141514EF0::default_instance_)->InitAsDefaultInstance();
    ((Links3_1415116F0*)g_0000000141E11310)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_00000001415115F0);
}
