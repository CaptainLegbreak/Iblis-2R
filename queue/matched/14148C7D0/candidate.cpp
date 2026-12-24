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
extern const char g_0000000141734000[];   // 0x0000000141734000
struct Object1_14148C7D0
{
    const void* pVtbl;                      // 0x00
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    void* p30;                                // 0x30
    void* p38;                                // 0x38
    void* p40;                                // 0x40
    int n48;                                // 0x48
    char unk0x4c[4];
    void* p50;                                // 0x50
    void* p58;                                // 0x58
    void* p60;                                // 0x60
    int n68;                                // 0x68
    char unk0x6c[4];
    int n70;                                // 0x70
    char unk0x74[4];

    Object1_14148C7D0() : pVtbl(g_0000000141734000)
    {
        p38 = 0;
        p40 = 0;
        n48 = 0;
        p58 = 0;
        p60 = 0;
        n68 = 0;
        p30 = 0;
        p50 = 0;
        n70 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object_14148CB20
{
    char aData[0x70];

    Object_14148CB20();   // 0x000000014148CB20
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object_14148D790
{
    char aData[0x48];

    Object_14148D790();   // 0x000000014148D790
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
void sub_000000014148C780();   // 0x000000014148C780

extern struct Deletable_000000014148C780* g_0000000141D22158;   // 0x0000000141D22158
extern struct Deletable_000000014148C780* g_0000000141D22150;   // 0x0000000141D22150
extern struct Deletable_000000014148C780* g_0000000141D22148;   // 0x0000000141D22148
extern bool g_0000000141E82913;   // 0x0000000141E82913

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x000000014148C7D0
void protobuf_AddDesc_standard_2fmetric_2fmetric_set_2eproto()
{
    if (g_0000000141E82913)
        return;
    g_0000000141E82913 = true;
#line 37 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\telemetry-standard-messages-blizzard\\1.0.1\\src\\standard\\metric\\metric_set.pb.cc"
    GOOGLE_CHECK_MESSAGE(LogMessage_ProtoMerge, ::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 38
    GOOGLE_CHECK_MESSAGE(SecondLogMessage_ProtoMerge, !::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    g_0000000141D22158 = (Deletable_000000014148C780*)new Object1_14148C7D0;
    g_0000000141D22150 = (Deletable_000000014148C780*)new Object_14148CB20;
    g_0000000141D22148 = (Deletable_000000014148C780*)new Object_14148D790;
    sub_00000001409F2570(&sub_000000014148C780);
}
