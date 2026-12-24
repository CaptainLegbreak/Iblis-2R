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

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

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

#include <cstddef>
#include <cstring>

struct ProtoString_14132B2C0;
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
extern bool g_0000000141CFAF16;   // 0x0000000141CFAF16
extern bool g_0000000141CFAF15;   // 0x0000000141CFAF15
namespace google { namespace protobuf { namespace internal {
inline bool IsStartupProtobufLibraryStarted() { return g_0000000141CFAF16; }
inline bool IsStartupProtobufLibraryComplete() { return g_0000000141CFAF15; }
} } }

void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
struct sub_0000000141488190_Msg;
void sub_0000000141488190(sub_0000000141488190_Msg* pThis);   // 0x0000000141488190
struct sub_0000000141488190_Msg
{
    virtual void* sub_0000000141488130(unsigned int nFlags);   // 0x0000000141488130
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    char unk0x30[120];

    sub_0000000141488190_Msg()
    {
        sub_0000000141488190(this);
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object_141483770
{
    char aData[0x90];

    Object_141483770();   // 0x0000000141483770
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object_141485F60
{
    char aData[0x60];

    Object_141485F60();   // 0x0000000141485F60
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object_141484C20
{
    char aData[0x50];

    Object_141484C20();   // 0x0000000141484C20
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object_1414856B0
{
    char aData[0x50];

    Object_1414856B0();   // 0x00000001414856B0
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object_141486DB0
{
    char aData[0x50];

    Object_141486DB0();   // 0x0000000141486DB0
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object_141487340
{
    char aData[0x60];

    Object_141487340();   // 0x0000000141487340
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object2_1414830B0
{
    virtual void* sub_000000014148AFA0(unsigned int nFlags);   // 0x000000014148AFA0
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34

    Object2_1414830B0()
    {
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object_141489ED0
{
    char aData[0x70];

    Object_141489ED0();   // 0x0000000141489ED0
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object3_1414830B0
{
    virtual void* sub_000000014148B710(unsigned int nFlags);   // 0x000000014148B710
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34

    Object3_1414830B0()
    {
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object_14148B240
{
    char aData[0x48];

    Object_14148B240();   // 0x000000014148B240
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
void sub_0000000141482FB0();   // 0x0000000141482FB0

// file-local: the link knew that no pointer reaches a default instance's pointer
static struct Deletable_0000000141482FB0* default_instance_;   // 0x0000000141D22130
static struct Deletable_0000000141482FB0* g_0000000141D220F0;   // 0x0000000141D220F0
static struct Deletable_0000000141482FB0* g_0000000141D22138;   // 0x0000000141D22138
// iblis: differs the unit has several default instances
static struct Deletable_0000000141482FB0* Context_ProgramInfo_SdkInfo_default_instance_;   // 0x0000000141D22120
static struct Deletable_0000000141482FB0* g_0000000141D22118;   // 0x0000000141D22118
static struct Deletable_0000000141482FB0* g_0000000141D220F8;   // 0x0000000141D220F8
static struct Deletable_0000000141482FB0* g_0000000141D220E8;   // 0x0000000141D220E8
static struct Deletable_0000000141482FB0* g_0000000141D22108;   // 0x0000000141D22108
static struct Deletable_0000000141482FB0* g_0000000141D22110;   // 0x0000000141D22110
static struct Deletable_0000000141482FB0* g_0000000141D22100;   // 0x0000000141D22100
static struct Deletable_0000000141482FB0* g_0000000141D22128;   // 0x0000000141D22128
void protobuf_AddDesc_telemetry_context_2eproto();   // 0x00000001414830B0

// Points the default instance at the default instances of its message fields.
struct Links1_1414830B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D22138 == nullptr)
            protobuf_AddDesc_telemetry_context_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141D22138;
        if (g_0000000141D220F0 == nullptr)
            protobuf_AddDesc_telemetry_context_2eproto();
        *(void**)((char*)this + 0x50) = (void*)g_0000000141D220F0;
        if (g_0000000141D220F8 == nullptr)
            protobuf_AddDesc_telemetry_context_2eproto();
        *(void**)((char*)this + 0x58) = (void*)g_0000000141D220F8;
        if (g_0000000141D220E8 == nullptr)
            protobuf_AddDesc_telemetry_context_2eproto();
        *(void**)((char*)this + 0x80) = (void*)g_0000000141D220E8;
        if (g_0000000141D220E8 == nullptr)
            protobuf_AddDesc_telemetry_context_2eproto();
        *(void**)((char*)this + 0x88) = (void*)g_0000000141D220E8;
        if (g_0000000141D22110 == nullptr)
            protobuf_AddDesc_telemetry_context_2eproto();
        *(void**)((char*)this + 0x90) = (void*)g_0000000141D22110;
        if (g_0000000141D22128 == nullptr)
            protobuf_AddDesc_telemetry_context_2eproto();
        *(void**)((char*)this + 0x98) = (void*)g_0000000141D22128;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1414830B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D22118 == nullptr)
            protobuf_AddDesc_telemetry_context_2eproto();
        *(void**)((char*)this + 0x50) = (void*)g_0000000141D22118;
        if (Context_ProgramInfo_SdkInfo_default_instance_ == nullptr)
            protobuf_AddDesc_telemetry_context_2eproto();
        *(void**)((char*)this + 0x58) = (void*)Context_ProgramInfo_SdkInfo_default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1414830B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D22118 == nullptr)
            protobuf_AddDesc_telemetry_context_2eproto();
        *(void**)((char*)this + 0x48) = (void*)g_0000000141D22118;
    }
};
extern bool g_0000000141E82911;   // 0x0000000141E82911

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x00000001414830B0
void protobuf_AddDesc_telemetry_context_2eproto()
{
    if (g_0000000141E82911)
        return;
    g_0000000141E82911 = true;
#line 43 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\telemetry-standard-messages-blizzard\\1.0.1\\src\\telemetry_context.pb.cc"
    GOOGLE_CHECK_MESSAGE(LogMessage_ProtoMerge, ::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 44
    GOOGLE_CHECK_MESSAGE(SecondLogMessage_ProtoMerge, !::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    default_instance_ = (Deletable_0000000141482FB0*)new sub_0000000141488190_Msg;
    g_0000000141D220F0 = (Deletable_0000000141482FB0*)new Object_141483770;
    g_0000000141D22138 = (Deletable_0000000141482FB0*)new Object_141485F60;
    Context_ProgramInfo_SdkInfo_default_instance_ = (Deletable_0000000141482FB0*)new Object_141484C20;
    g_0000000141D22118 = (Deletable_0000000141482FB0*)new Object_1414856B0;
    g_0000000141D220F8 = (Deletable_0000000141482FB0*)new Object_141486DB0;
    g_0000000141D220E8 = (Deletable_0000000141482FB0*)new Object_141487340;
    g_0000000141D22108 = (Deletable_0000000141482FB0*)new Object2_1414830B0;
    g_0000000141D22110 = (Deletable_0000000141482FB0*)new Object_141489ED0;
    g_0000000141D22100 = (Deletable_0000000141482FB0*)new Object3_1414830B0;
    g_0000000141D22128 = (Deletable_0000000141482FB0*)new Object_14148B240;
    ((Links1_1414830B0*)default_instance_)->InitAsDefaultInstance();
    ((Links2_1414830B0*)g_0000000141D22138)->InitAsDefaultInstance();
    ((Links3_1414830B0*)Context_ProgramInfo_SdkInfo_default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570((void (*)())&sub_0000000141482FB0);
}
