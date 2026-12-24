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
struct String_140035890
{
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
};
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
        ((String_140035890*)((void*)&message_))->append((const char*)((void*)szText), (__int64)(N - 1));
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
// Deletable_0000000140714120::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_0000000140714120;
namespace Deletable_0000000140714120_file
{
static Deletable_0000000140714120* default_instance_;   // 0x0000000141DDCD18
}

struct ProtoString_1413B9650;
struct Deletable_0000000140714120;
void protobuf_AddDesc_telemetry_extensions_2eproto();   // 0x0000000140818DA0
void protobuf_AddDesc_common_user_data_2eproto();   // 0x0000000140748950
void protobuf_AddDesc_settings_game_accessibility_2eproto();   // 0x0000000140755010
void protobuf_AddDesc_settings_game_audio_2eproto();   // 0x0000000140749F00
void protobuf_AddDesc_settings_game_automap_2eproto();   // 0x0000000140750DF0
void protobuf_AddDesc_settings_game_gameplay_2eproto();   // 0x0000000140757260
void protobuf_AddDesc_settings_game_global_creation_2eproto();   // 0x000000014074C3D0
void protobuf_AddDesc_settings_game_graphics_2eproto();   // 0x000000014074D230
void protobuf_AddDesc_settings_game_online_creation_2eproto();   // 0x0000000140752FC0
void protobuf_AddDesc_settings_game_ui_2eproto();   // 0x0000000140752060
void protobuf_AddDesc_settings_system_cpu_2eproto();   // 0x000000014074FA70
void protobuf_AddDesc_settings_system_gpu_2eproto();   // 0x0000000140756050
void protobuf_AddDesc_settings_system_memory_2eproto();   // 0x00000001407543C0
extern const char g_0000000141748B60[];   // 0x0000000141748B60
void* sub_00000001407140A0(void* p1, void* p2);   // 0x00000001407140A0
extern const char g_00000001417492A0[];   // 0x00000001417492A0
extern const char g_00000001417491C0[];   // 0x00000001417491C0
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// file-local here: the link knew that nobody takes the address of a default instance pointer
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
static Deletable_0000000140714120* GameClientClosed_ClosingContext_default_instance_;   // 0x0000000141DDCD20
static void* g_0000000141DDCE50;   // 0x0000000141DDCE50
static void* g_0000000141DDCE70;   // 0x0000000141DDCE70
static void* GpuDetails_default_instance_;   // 0x0000000141DDCEA0
static void* g_0000000141DDCE90;   // 0x0000000141DDCE90
static void* g_0000000141DDCE98;   // 0x0000000141DDCE98
static void* AudioSettings_default_instance_;   // 0x0000000141DDCE58
static void* g_0000000141DDCE78;   // 0x0000000141DDCE78
static void* g_0000000141DDCEA8;   // 0x0000000141DDCEA8
static void* GlobalGameCreationSettings_default_instance_;   // 0x0000000141DDCE60
static void* g_0000000141DDCE68;   // 0x0000000141DDCE68
static void* OnlineGameCreationSettings_default_instance_;   // 0x0000000141DDCE88
static void* g_0000000141DDCE80;   // 0x0000000141DDCE80
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_0000000140714120();   // 0x0000000140714120
void protobuf_AddDesc_client_game_closed_2eproto();   // 0x0000000140714190

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object1_140714190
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
    void* p40;
    void* p48;
    void* p50;
    void* p58;
    void* p60;
    void* p68;
    void* p70;
    void* p78;
    Object1_140714190()
    {
        pVtbl = g_00000001417492A0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        p50 = nullptr;
        p58 = nullptr;
        p60 = nullptr;
        p68 = nullptr;
        p70 = nullptr;
        p78 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_140714190
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object2_140714190()
    {
        pVtbl = g_00000001417491C0;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p28 = (void*)pEmpty;
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_140714190
{
    __forceinline void InitAsDefaultInstance()
    {
        if (GameClientClosed_ClosingContext_default_instance_ == nullptr)
            protobuf_AddDesc_client_game_closed_2eproto();
        *(void**)((char*)this + 0x18) = (void*)GameClientClosed_ClosingContext_default_instance_;
        if (g_0000000141DDCE50 == nullptr)
            protobuf_AddDesc_common_user_data_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141DDCE50;
        if (g_0000000141DDCE70 == nullptr)
            protobuf_AddDesc_settings_system_cpu_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141DDCE70;
        if (GpuDetails_default_instance_ == nullptr)
            protobuf_AddDesc_settings_system_gpu_2eproto();
        *(void**)((char*)this + 0x30) = (void*)GpuDetails_default_instance_;
        if (g_0000000141DDCE90 == nullptr)
            protobuf_AddDesc_settings_system_memory_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141DDCE90;
        if (g_0000000141DDCE98 == nullptr)
            protobuf_AddDesc_settings_game_accessibility_2eproto();
        *(void**)((char*)this + 0x40) = (void*)g_0000000141DDCE98;
        if (AudioSettings_default_instance_ == nullptr)
            protobuf_AddDesc_settings_game_audio_2eproto();
        *(void**)((char*)this + 0x48) = (void*)AudioSettings_default_instance_;
        if (g_0000000141DDCE78 == nullptr)
            protobuf_AddDesc_settings_game_automap_2eproto();
        *(void**)((char*)this + 0x50) = (void*)g_0000000141DDCE78;
        if (g_0000000141DDCEA8 == nullptr)
            protobuf_AddDesc_settings_game_gameplay_2eproto();
        *(void**)((char*)this + 0x58) = (void*)g_0000000141DDCEA8;
        if (GlobalGameCreationSettings_default_instance_ == nullptr)
            protobuf_AddDesc_settings_game_global_creation_2eproto();
        *(void**)((char*)this + 0x60) = (void*)GlobalGameCreationSettings_default_instance_;
        if (g_0000000141DDCE68 == nullptr)
            protobuf_AddDesc_settings_game_graphics_2eproto();
        *(void**)((char*)this + 0x68) = (void*)g_0000000141DDCE68;
        if (OnlineGameCreationSettings_default_instance_ == nullptr)
            protobuf_AddDesc_settings_game_online_creation_2eproto();
        *(void**)((char*)this + 0x70) = (void*)OnlineGameCreationSettings_default_instance_;
        if (g_0000000141DDCE80 == nullptr)
            protobuf_AddDesc_settings_game_ui_2eproto();
        *(void**)((char*)this + 0x78) = (void*)g_0000000141DDCE80;
    }
};

// 0x0000000140714190
void protobuf_AddDesc_client_game_closed_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 123 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\client_game_closed.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 124
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_telemetry_extensions_2eproto();
    protobuf_AddDesc_common_user_data_2eproto();
    protobuf_AddDesc_settings_game_accessibility_2eproto();
    protobuf_AddDesc_settings_game_audio_2eproto();
    protobuf_AddDesc_settings_game_automap_2eproto();
    protobuf_AddDesc_settings_game_gameplay_2eproto();
    protobuf_AddDesc_settings_game_global_creation_2eproto();
    protobuf_AddDesc_settings_game_graphics_2eproto();
    protobuf_AddDesc_settings_game_online_creation_2eproto();
    protobuf_AddDesc_settings_game_ui_2eproto();
    protobuf_AddDesc_settings_system_cpu_2eproto();
    protobuf_AddDesc_settings_system_gpu_2eproto();
    protobuf_AddDesc_settings_system_memory_2eproto();
    sub_0000000140A808C0(g_0000000141748B60, 1627);
    InternalRegisterGeneratedFile("client_game_closed.proto", (void (*)(void*, void*))&sub_00000001407140A0);
    Deletable_0000000140714120_file::default_instance_ = (Deletable_0000000140714120*)new Object1_140714190;
    GameClientClosed_ClosingContext_default_instance_ = (Deletable_0000000140714120*)new Object2_140714190;
    ((Links1_140714190*)Deletable_0000000140714120_file::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_0000000140714120);
}
