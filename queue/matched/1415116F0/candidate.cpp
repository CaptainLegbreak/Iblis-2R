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

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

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

#include <cstddef>
#include <cstring>

struct ProtoString_1413B9650;
// non-original: in the image each CHECK's message has a stack slot of its own, where this compiler lets the two
// temporaries share one. The second one's type leaves room for the first in front, which gives the image's frame.
struct SecondLogMessage_ProtoMerge
{
    void* aUnused[sizeof(LogMessage_ProtoMerge) / sizeof(void*)];
    LogMessage_ProtoMerge tMessage;

    __forceinline SecondLogMessage_ProtoMerge(int nLevel, const char* szFile, int nLine) : tMessage(nLevel, szFile, nLine) {}

    template <unsigned int N>
    __forceinline LogMessage_ProtoMerge& operator<<(const char (&szText)[N]) { return tMessage << szText; }
};
#define GOOGLE_CHECK_MESSAGE(MESSAGE, EXPRESSION) \
    (EXPRESSION) ? (void)0 : LogFinisher_ProtoMerge() = MESSAGE(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

// Whether the protobuf library has started, and whether its start-up has finished.
extern bool g_0000000141DEAADA;   // 0x0000000141DEAADA
extern bool g_0000000141DEAADB;   // 0x0000000141DEAADB
namespace google { namespace protobuf { namespace internal {
inline bool IsStartupProtobufLibraryStarted() { return g_0000000141DEAADA; }
inline bool IsStartupProtobufLibraryComplete() { return g_0000000141DEAADB; }
} } }

void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
struct sub_00000001415167D0_Msg;
void sub_00000001415167D0(sub_00000001415167D0_Msg* pThis);   // 0x00000001415167D0
struct sub_00000001415167D0_Msg
{
    virtual void* sub_0000000141516770(unsigned int nFlags);   // 0x0000000141516770
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    char unk0x30[120];

    sub_00000001415167D0_Msg()
    {
        sub_00000001415167D0(this);
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object_141511DB0
{
    char aData[0x90];

    Object_141511DB0();   // 0x0000000141511DB0
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object_1415145A0
{
    char aData[0x60];

    Object_1415145A0();   // 0x00000001415145A0
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object_141513260
{
    char aData[0x50];

    Object_141513260();   // 0x0000000141513260
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object_141513CF0
{
    char aData[0x50];

    Object_141513CF0();   // 0x0000000141513CF0
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object_1415153F0
{
    char aData[0x50];

    Object_1415153F0();   // 0x00000001415153F0
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object_141515980
{
    char aData[0x60];

    Object_141515980();   // 0x0000000141515980
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object2_1415116F0
{
    virtual void* sub_00000001415195E0(unsigned int nFlags);   // 0x00000001415195E0
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34

    Object2_1415116F0()
    {
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object_141518510
{
    char aData[0x70];

    Object_141518510();   // 0x0000000141518510
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object3_1415116F0
{
    virtual void* sub_0000000141519D50(unsigned int nFlags);   // 0x0000000141519D50
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34

    Object3_1415116F0()
    {
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object_141519880
{
    char aData[0x48];

    Object_141519880();   // 0x0000000141519880
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
void sub_00000001415115F0();   // 0x00000001415115F0

// file-local: the link knew that no pointer reaches a default instance's pointer
static struct Deletable_00000001415115F0* default_instance_;   // 0x0000000141E112F8
static struct Deletable_00000001415115F0* g_0000000141E11340;   // 0x0000000141E11340
static struct Deletable_00000001415115F0* g_0000000141E11300;   // 0x0000000141E11300
// iblis: differs the unit has several default instances
static struct Deletable_00000001415115F0* Context_ProgramInfo_SdkInfo_default_instance_;   // 0x0000000141E11310
static struct Deletable_00000001415115F0* g_0000000141E11308;   // 0x0000000141E11308
static struct Deletable_00000001415115F0* g_0000000141E11348;   // 0x0000000141E11348
static struct Deletable_00000001415115F0* g_0000000141E11338;   // 0x0000000141E11338
static struct Deletable_00000001415115F0* g_0000000141E11330;   // 0x0000000141E11330
static struct Deletable_00000001415115F0* g_0000000141E11328;   // 0x0000000141E11328
static struct Deletable_00000001415115F0* g_0000000141E11320;   // 0x0000000141E11320
static struct Deletable_00000001415115F0* g_0000000141E11318;   // 0x0000000141E11318
void protobuf_AddDesc_telemetry_context_2eproto();   // 0x00000001415116F0

// Points the default instance at the default instances of its message fields.
struct Links1_1415116F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E11300 == nullptr)
            protobuf_AddDesc_telemetry_context_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141E11300;
        if (g_0000000141E11340 == nullptr)
            protobuf_AddDesc_telemetry_context_2eproto();
        *(void**)((char*)this + 0x50) = (void*)g_0000000141E11340;
        if (g_0000000141E11348 == nullptr)
            protobuf_AddDesc_telemetry_context_2eproto();
        *(void**)((char*)this + 0x58) = (void*)g_0000000141E11348;
        if (g_0000000141E11338 == nullptr)
            protobuf_AddDesc_telemetry_context_2eproto();
        *(void**)((char*)this + 0x80) = (void*)g_0000000141E11338;
        if (g_0000000141E11338 == nullptr)
            protobuf_AddDesc_telemetry_context_2eproto();
        *(void**)((char*)this + 0x88) = (void*)g_0000000141E11338;
        if (g_0000000141E11328 == nullptr)
            protobuf_AddDesc_telemetry_context_2eproto();
        *(void**)((char*)this + 0x90) = (void*)g_0000000141E11328;
        if (g_0000000141E11318 == nullptr)
            protobuf_AddDesc_telemetry_context_2eproto();
        *(void**)((char*)this + 0x98) = (void*)g_0000000141E11318;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1415116F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E11308 == nullptr)
            protobuf_AddDesc_telemetry_context_2eproto();
        *(void**)((char*)this + 0x50) = (void*)g_0000000141E11308;
        if (Context_ProgramInfo_SdkInfo_default_instance_ == nullptr)
            protobuf_AddDesc_telemetry_context_2eproto();
        *(void**)((char*)this + 0x58) = (void*)Context_ProgramInfo_SdkInfo_default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1415116F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E11308 == nullptr)
            protobuf_AddDesc_telemetry_context_2eproto();
        *(void**)((char*)this + 0x48) = (void*)g_0000000141E11308;
    }
};
extern bool g_0000000141F71B51;   // 0x0000000141F71B51

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x00000001415116F0
void protobuf_AddDesc_telemetry_context_2eproto()
{
    if (g_0000000141F71B51)
        return;
    g_0000000141F71B51 = true;
#line 43 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\telemetry-standard-messages-blizzard\\1.0.1\\src\\telemetry_context.pb.cc"
    GOOGLE_CHECK_MESSAGE(LogMessage_ProtoMerge, ::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 44
    GOOGLE_CHECK_MESSAGE(SecondLogMessage_ProtoMerge, !::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    default_instance_ = (Deletable_00000001415115F0*)new sub_00000001415167D0_Msg;
    g_0000000141E11340 = (Deletable_00000001415115F0*)new Object_141511DB0;
    g_0000000141E11300 = (Deletable_00000001415115F0*)new Object_1415145A0;
    Context_ProgramInfo_SdkInfo_default_instance_ = (Deletable_00000001415115F0*)new Object_141513260;
    g_0000000141E11308 = (Deletable_00000001415115F0*)new Object_141513CF0;
    g_0000000141E11348 = (Deletable_00000001415115F0*)new Object_1415153F0;
    g_0000000141E11338 = (Deletable_00000001415115F0*)new Object_141515980;
    g_0000000141E11330 = (Deletable_00000001415115F0*)new Object2_1415116F0;
    g_0000000141E11328 = (Deletable_00000001415115F0*)new Object_141518510;
    g_0000000141E11320 = (Deletable_00000001415115F0*)new Object3_1415116F0;
    g_0000000141E11318 = (Deletable_00000001415115F0*)new Object_141519880;
    ((Links1_1415116F0*)default_instance_)->InitAsDefaultInstance();
    ((Links2_1415116F0*)g_0000000141E11300)->InitAsDefaultInstance();
    ((Links3_1415116F0*)Context_ProgramInfo_SdkInfo_default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280((void (*)())&sub_00000001415115F0);
}
