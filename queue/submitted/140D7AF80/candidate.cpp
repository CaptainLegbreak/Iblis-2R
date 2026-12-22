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

struct Message_140D7CC10;
struct Deletable_000000014073EA00;
struct Message_140D7CC10
{
    static Message_140D7CC10* default_instance_;   // 0x0000000141DEB8F8
};
struct Deletable_000000014073EA00
{
    static Deletable_000000014073EA00* default_instance_;   // 0x0000000141DDCE18
};
void sub_0000000140818DA0();   // 0x0000000140818DA0
void sub_000000014073EA70();   // 0x000000014073EA70
void sub_000000014074D230();   // 0x000000014074D230
void sub_000000014074FA70();   // 0x000000014074FA70
void sub_0000000140756050();   // 0x0000000140756050
void sub_00000001407543C0();   // 0x00000001407543C0
extern const char g_00000001417A6A40[];   // 0x00000001417A6A40
void sub_0000000140D7AEF0();   // 0x0000000140D7AEF0
extern const char g_00000001417A6FB8[];   // 0x00000001417A6FB8
extern void* g_0000000141DDCE70;   // 0x0000000141DDCE70
extern void* g_0000000141DDCEA0;   // 0x0000000141DDCEA0
extern void* g_0000000141DDCE90;   // 0x0000000141DDCE90
extern void* g_0000000141DDCE68;   // 0x0000000141DDCE68
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_0000000140D7AF40();   // 0x0000000140D7AF40

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}

// X::default_instance(): builds the file first when it has not run yet.
inline void* DefaultInstance(void*& pInstance, void (*pfnAddDesc)())
{
    if (pInstance == nullptr)
        pfnAddDesc();
    return pInstance;
}

struct Object1_140D7AF80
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
    short n40;
    bool n42;
    char pad43[0x1];
    int n44;
    void* p48;
    void* p50;
    void* p58;
    void* p60;
    void* p68;
    void* p70;
    void* p78;
    void* p80;
    void* p88;
    void* p90;
    void* p98;
    int nA0;
    char padA4[0x4];
    Object1_140D7AF80()
    {
        pVtbl = g_00000001417A6FB8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        n40 = 0;
        n42 = 0;
        p48 = nullptr;
        n44 = 0;
        p50 = nullptr;
        p58 = nullptr;
        p60 = nullptr;
        p68 = nullptr;
        p70 = nullptr;
        p78 = nullptr;
        p80 = nullptr;
        p88 = nullptr;
        p90 = nullptr;
        p98 = nullptr;
        nA0 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_140D7AF80
{
    void InitAsDefaultInstance()
    {
        *(void**)((char*)this + 0x18) = DefaultInstance((void*&)Deletable_000000014073EA00::default_instance_, &sub_000000014073EA70);
        *(void**)((char*)this + 0x20) = DefaultInstance((void*&)g_0000000141DDCE70, &sub_000000014074FA70);
        *(void**)((char*)this + 0x28) = DefaultInstance((void*&)g_0000000141DDCEA0, &sub_0000000140756050);
        *(void**)((char*)this + 0x30) = DefaultInstance((void*&)g_0000000141DDCE90, &sub_00000001407543C0);
        *(void**)((char*)this + 0x38) = DefaultInstance((void*&)g_0000000141DDCE68, &sub_000000014074D230);
    }
};

// 0x0000000140D7AF80
void protobuf_AddDesc_140D7AF80()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 112 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\performance_decrease_update.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 113
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    sub_0000000140818DA0();
    sub_000000014073EA70();
    sub_000000014074D230();
    sub_000000014074FA70();
    sub_0000000140756050();
    sub_00000001407543C0();
    sub_0000000140A808C0(g_00000001417A6A40, 1165);
    InternalRegisterGeneratedFile("performance_decrease_update.proto", (void (*)(void*, void*))&sub_0000000140D7AEF0);
    Message_140D7CC10::default_instance_ = (Message_140D7CC10*)new Object1_140D7AF80;
    ((Links1_140D7AF80*)Message_140D7CC10::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_0000000140D7AF40);
}
