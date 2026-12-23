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
#define GOOGLE_CHECK(EXPRESSION) \
    (EXPRESSION) ? (void)0 : LogFinisher_ProtoMerge() = LogMessage_ProtoMerge(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

// Whether the protobuf library has started, and whether its start-up has finished.
extern bool g_0000000141DEAADA;   // 0x0000000141DEAADA
extern bool g_0000000141DEAADB;   // 0x0000000141DEAADB
namespace google { namespace protobuf { namespace internal {
inline bool IsStartupProtobufLibraryStarted() { return g_0000000141DEAADA; }
inline bool IsStartupProtobufLibraryComplete() { return g_0000000141DEAADB; }
} } }

void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}
void protobuf_AddDesc_telemetry_extensions_2eproto();   // 0x0000000140818DA0
void protobuf_AddDesc_common_user_data_2eproto();   // 0x0000000140748950
void protobuf_AddDesc_common_character_details_2eproto();   // 0x000000014073D400
void protobuf_AddDesc_common_game_context_2eproto();   // 0x000000014073EA70
void protobuf_AddDesc_common_skill_state_2eproto();   // 0x00000001407592E0
void protobuf_AddDesc_common_stat_entry_2eproto();   // 0x0000000140758130
void protobuf_AddDesc_settings_game_accessibility_2eproto();   // 0x0000000140755010
void protobuf_AddDesc_settings_game_audio_2eproto();   // 0x0000000140749F00
void protobuf_AddDesc_settings_game_automap_2eproto();   // 0x0000000140750DF0
void protobuf_AddDesc_settings_game_gameplay_2eproto();   // 0x0000000140757260
void protobuf_AddDesc_settings_game_graphics_2eproto();   // 0x000000014074D230
void protobuf_AddDesc_settings_game_ui_2eproto();   // 0x0000000140752060
void protobuf_AddDesc_settings_system_cpu_2eproto();   // 0x000000014074FA70
void protobuf_AddDesc_settings_system_gpu_2eproto();   // 0x0000000140756050
void protobuf_AddDesc_settings_system_memory_2eproto();   // 0x00000001407543C0
void sub_0000000140D75A40();   // 0x0000000140D75A40
struct Object_140D75F50
{
    char aData[0xA8];

    Object_140D75F50();   // 0x0000000140D75F50
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
void sub_0000000140D75A90();   // 0x0000000140D75A90

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001417A5E40[];   // 0x00000001417A5E40
static struct Object_140D75A90* default_instance_;   // 0x0000000141DEB8E0
static void* g_0000000141DDCE50;   // 0x0000000141DDCE50
static void* g_0000000141DDCE08;   // 0x0000000141DDCE08
static struct Deletable_000000014073EA00* g_0000000141DDCE18;   // 0x0000000141DDCE18
// iblis: differs the unit has several default instances
static struct Deletable_0000000140759270* g_0000000141DDCEC0;   // 0x0000000141DDCEC0
static void* g_0000000141DDCE70;   // 0x0000000141DDCE70
static void* GpuDetails_default_instance_;   // 0x0000000141DDCEA0
static void* g_0000000141DDCE90;   // 0x0000000141DDCE90
static void* g_0000000141DDCE98;   // 0x0000000141DDCE98
static void* AudioSettings_default_instance_;   // 0x0000000141DDCE58
static void* g_0000000141DDCE78;   // 0x0000000141DDCE78
static void* g_0000000141DDCEA8;   // 0x0000000141DDCEA8
static void* g_0000000141DDCE68;   // 0x0000000141DDCE68
static void* g_0000000141DDCE80;   // 0x0000000141DDCE80
void protobuf_AddDesc_user_report_V4_2eproto();   // 0x0000000140D75AD0

// Points the default instance at the default instances of its message fields.
struct Links1_140D75AD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141DDCE50 == nullptr)
            protobuf_AddDesc_common_user_data_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141DDCE50;
        if (g_0000000141DDCE08 == nullptr)
            protobuf_AddDesc_common_character_details_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141DDCE08;
        if (g_0000000141DDCE18 == nullptr)
            protobuf_AddDesc_common_game_context_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141DDCE18;
        if (g_0000000141DDCEC0 == nullptr)
            protobuf_AddDesc_common_skill_state_2eproto();
        *(void**)((char*)this + 0x40) = (void*)g_0000000141DDCEC0;
        if (g_0000000141DDCE70 == nullptr)
            protobuf_AddDesc_settings_system_cpu_2eproto();
        *(void**)((char*)this + 0x60) = (void*)g_0000000141DDCE70;
        if (GpuDetails_default_instance_ == nullptr)
            protobuf_AddDesc_settings_system_gpu_2eproto();
        *(void**)((char*)this + 0x68) = (void*)GpuDetails_default_instance_;
        if (g_0000000141DDCE90 == nullptr)
            protobuf_AddDesc_settings_system_memory_2eproto();
        *(void**)((char*)this + 0x70) = (void*)g_0000000141DDCE90;
        if (g_0000000141DDCE98 == nullptr)
            protobuf_AddDesc_settings_game_accessibility_2eproto();
        *(void**)((char*)this + 0x78) = (void*)g_0000000141DDCE98;
        if (AudioSettings_default_instance_ == nullptr)
            protobuf_AddDesc_settings_game_audio_2eproto();
        *(void**)((char*)this + 0x80) = (void*)AudioSettings_default_instance_;
        if (g_0000000141DDCE78 == nullptr)
            protobuf_AddDesc_settings_game_automap_2eproto();
        *(void**)((char*)this + 0x88) = (void*)g_0000000141DDCE78;
        if (g_0000000141DDCEA8 == nullptr)
            protobuf_AddDesc_settings_game_gameplay_2eproto();
        *(void**)((char*)this + 0x90) = (void*)g_0000000141DDCEA8;
        if (g_0000000141DDCE68 == nullptr)
            protobuf_AddDesc_settings_game_graphics_2eproto();
        *(void**)((char*)this + 0x98) = (void*)g_0000000141DDCE68;
        if (g_0000000141DDCE80 == nullptr)
            protobuf_AddDesc_settings_game_ui_2eproto();
        *(void**)((char*)this + 0xA0) = (void*)g_0000000141DDCE80;
    }
};
extern bool g_0000000141F718C5;   // 0x0000000141F718C5

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x0000000140D75AD0
void protobuf_AddDesc_user_report_V4_2eproto()
{
    if (g_0000000141F718C5)
        return;
    g_0000000141F718C5 = true;
#line 102 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\user_report_V4.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 103
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_telemetry_extensions_2eproto();
    protobuf_AddDesc_common_user_data_2eproto();
    protobuf_AddDesc_common_character_details_2eproto();
    protobuf_AddDesc_common_game_context_2eproto();
    protobuf_AddDesc_common_skill_state_2eproto();
    protobuf_AddDesc_common_stat_entry_2eproto();
    protobuf_AddDesc_settings_game_accessibility_2eproto();
    protobuf_AddDesc_settings_game_audio_2eproto();
    protobuf_AddDesc_settings_game_automap_2eproto();
    protobuf_AddDesc_settings_game_gameplay_2eproto();
    protobuf_AddDesc_settings_game_graphics_2eproto();
    protobuf_AddDesc_settings_game_ui_2eproto();
    protobuf_AddDesc_settings_system_cpu_2eproto();
    protobuf_AddDesc_settings_system_gpu_2eproto();
    protobuf_AddDesc_settings_system_memory_2eproto();
    sub_0000000140A808C0(g_00000001417A5E40, 1571);
    InternalRegisterGeneratedFile("user_report_V4.proto", (void (*)(void*, void*))&sub_0000000140D75A40);
    default_instance_ = (Object_140D75A90*)new Object_140D75F50;
    ((Links1_140D75AD0*)default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280((void (*)())&sub_0000000140D75A90);
}
