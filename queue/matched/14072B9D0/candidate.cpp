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
struct String_140035890;
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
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

#define GOOGLE_CHECK_NE(A, B) GOOGLE_CHECK((A) != (B))
#define GOOGLE_CHECK(EXPRESSION) \
    (EXPRESSION) ? (void)0 : LogFinisher_ProtoMerge() = LogMessage_ProtoMerge(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

namespace google { namespace protobuf { namespace internal {
extern bool g_0000000141DEAADA;   // 0x0000000141DEAADA
extern bool g_0000000141DEAADB;   // 0x0000000141DEAADB
inline bool IsStartupProtobufLibraryStarted() { return g_0000000141DEAADA; }
inline bool IsStartupProtobufLibraryComplete() { return g_0000000141DEAADB; }
} } }

struct Message_14072C520;
struct Deletable_000000014073EA00;
struct Message_14072C520
{
    static Message_14072C520* default_instance_;   // 0x0000000141DDCDA0
};
struct Deletable_000000014073EA00
{
    static Deletable_000000014073EA00* default_instance_;   // 0x0000000141DDCE18
};
void protobuf_AddDesc_telemetry_extensions_2eproto();   // 0x0000000140818DA0
void protobuf_AddDesc_common_game_context_2eproto();   // 0x000000014073EA70
void protobuf_AddDesc_settings_system_cpu_2eproto();   // 0x000000014074FA70
void protobuf_AddDesc_settings_system_gpu_2eproto();   // 0x0000000140756050
void protobuf_AddDesc_settings_system_memory_2eproto();   // 0x00000001407543C0
extern const char g_000000014174BF60[];   // 0x000000014174BF60
void* sub_000000014072B940(void* p1, void* p2);   // 0x000000014072B940
extern const char g_000000014174C1A0[];   // 0x000000014174C1A0
struct Object_000000014074FA30;
extern Object_000000014074FA30* g_0000000141DDCE70;   // 0x0000000141DDCE70
extern void* GpuDetails_default_instance_;   // 0x0000000141DDCEA0
struct Object_0000000140754380;
extern Object_0000000140754380* g_0000000141DDCE90;   // 0x0000000141DDCE90
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_000000014072B990();   // 0x000000014072B990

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

struct Object1_14072B9D0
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
    Object1_14072B9D0()
    {
        pVtbl = g_000000014174C1A0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_14072B9D0
{
    void InitAsDefaultInstance()
    {
        *(void**)((char*)this + 0x18) = DefaultInstance((void*&)Deletable_000000014073EA00::default_instance_, &protobuf_AddDesc_common_game_context_2eproto);
        *(void**)((char*)this + 0x20) = DefaultInstance((void*&)g_0000000141DDCE70, &protobuf_AddDesc_settings_system_cpu_2eproto);
        *(void**)((char*)this + 0x28) = DefaultInstance((void*&)GpuDetails_default_instance_, &protobuf_AddDesc_settings_system_gpu_2eproto);
        *(void**)((char*)this + 0x30) = DefaultInstance((void*&)g_0000000141DDCE90, &protobuf_AddDesc_settings_system_memory_2eproto);
    }
};

// 0x000000014072B9D0
void protobuf_AddDesc_client_loading_screen_updated_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 91 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\client_loading_screen_updated.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 92
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_telemetry_extensions_2eproto();
    protobuf_AddDesc_common_game_context_2eproto();
    protobuf_AddDesc_settings_system_cpu_2eproto();
    protobuf_AddDesc_settings_system_gpu_2eproto();
    protobuf_AddDesc_settings_system_memory_2eproto();
    sub_0000000140A808C0(g_000000014174BF60, 575);
    InternalRegisterGeneratedFile("client_loading_screen_updated.proto", (void (*)(void*, void*))&sub_000000014072B940);
    Message_14072C520::default_instance_ = (Message_14072C520*)new Object1_14072B9D0;
    ((Links1_14072B9D0*)Message_14072C520::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_000000014072B990);
}
