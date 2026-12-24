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
#define GOOGLE_CHECK(EXPRESSION) \
    (EXPRESSION) ? (void)0 : LogFinisher_ProtoMerge() = LogMessage_ProtoMerge(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

// Whether the protobuf library has started, and whether its start-up has finished.
extern bool g_0000000141CFAF16;   // 0x0000000141CFAF16
extern bool g_0000000141CFAF15;   // 0x0000000141CFAF15
namespace google { namespace protobuf { namespace internal {
inline bool IsStartupProtobufLibraryStarted() { return g_0000000141CFAF16; }
inline bool IsStartupProtobufLibraryComplete() { return g_0000000141CFAF15; }
} } }

void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_0000000140A06B30(const void* pEncoded, int nSize);   // 0x0000000140A06B30
void* sub_00000001409F0070();   // 0x00000001409F0070
void sub_00000001409F0110(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x00000001409F0110
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_00000001409F0070();
    sub_00000001409F0110(pFactory, szFile, pfnRegister);
}
void protobuf_AddDesc_telemetry_extensions_2eproto();   // 0x00000001407A7C80
void protobuf_AddDesc_common_user_data_2eproto();   // 0x00000001406D8C50
void protobuf_AddDesc_common_character_details_2eproto();   // 0x00000001406CD700
void protobuf_AddDesc_common_game_context_2eproto();   // 0x00000001406CED70
void protobuf_AddDesc_common_skill_state_2eproto();   // 0x00000001406E95E0
void protobuf_AddDesc_common_stat_entry_2eproto();   // 0x00000001406E8430
void protobuf_AddDesc_settings_game_accessibility_2eproto();   // 0x00000001406E5310
void protobuf_AddDesc_settings_game_audio_2eproto();   // 0x00000001406DA200
void protobuf_AddDesc_settings_game_automap_2eproto();   // 0x00000001406E10F0
void protobuf_AddDesc_settings_game_gameplay_2eproto();   // 0x00000001406E7560
void protobuf_AddDesc_settings_game_graphics_2eproto();   // 0x00000001406DD530
void protobuf_AddDesc_settings_game_ui_2eproto();   // 0x00000001406E2360
void protobuf_AddDesc_settings_system_cpu_2eproto();   // 0x00000001406DFD70
void protobuf_AddDesc_settings_system_gpu_2eproto();   // 0x00000001406E6350
void protobuf_AddDesc_settings_system_memory_2eproto();   // 0x00000001406E46C0
void sub_0000000140CF1770();   // 0x0000000140CF1770
struct Object_140CF1C80
{
    char aData[0xA8];

    Object_140CF1C80();   // 0x0000000140CF1C80
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
void sub_0000000140CF17C0();   // 0x0000000140CF17C0

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001416B8760[];   // 0x00000001416B8760
static struct Object_140CF17C0* default_instance_;   // 0x0000000141CFC6B0
static void* g_0000000141CEDC40;   // 0x0000000141CEDC40
static void* g_0000000141CEDBF8;   // 0x0000000141CEDBF8
static struct Deletable_00000001406CED00* g_0000000141CEDC08;   // 0x0000000141CEDC08
// iblis: differs the unit has several default instances
static struct Deletable_00000001406E9570* g_0000000141CEDCA8;   // 0x0000000141CEDCA8
static void* g_0000000141CEDC60;   // 0x0000000141CEDC60
static void* GpuDetails_default_instance_;   // 0x0000000141CEDC90
static void* g_0000000141CEDC80;   // 0x0000000141CEDC80
static void* g_0000000141CEDC88;   // 0x0000000141CEDC88
static void* AudioSettings_default_instance_;   // 0x0000000141CEDC48
static void* g_0000000141CEDC68;   // 0x0000000141CEDC68
static void* g_0000000141CEDC98;   // 0x0000000141CEDC98
static void* g_0000000141CEDC58;   // 0x0000000141CEDC58
static void* g_0000000141CEDC70;   // 0x0000000141CEDC70
void protobuf_AddDesc_user_report_V4_2eproto();   // 0x0000000140CF1800

// Points the default instance at the default instances of its message fields.
struct Links1_140CF1800
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141CEDC40 == nullptr)
            protobuf_AddDesc_common_user_data_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141CEDC40;
        if (g_0000000141CEDBF8 == nullptr)
            protobuf_AddDesc_common_character_details_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141CEDBF8;
        if (g_0000000141CEDC08 == nullptr)
            protobuf_AddDesc_common_game_context_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141CEDC08;
        if (g_0000000141CEDCA8 == nullptr)
            protobuf_AddDesc_common_skill_state_2eproto();
        *(void**)((char*)this + 0x40) = (void*)g_0000000141CEDCA8;
        if (g_0000000141CEDC60 == nullptr)
            protobuf_AddDesc_settings_system_cpu_2eproto();
        *(void**)((char*)this + 0x60) = (void*)g_0000000141CEDC60;
        if (GpuDetails_default_instance_ == nullptr)
            protobuf_AddDesc_settings_system_gpu_2eproto();
        *(void**)((char*)this + 0x68) = (void*)GpuDetails_default_instance_;
        if (g_0000000141CEDC80 == nullptr)
            protobuf_AddDesc_settings_system_memory_2eproto();
        *(void**)((char*)this + 0x70) = (void*)g_0000000141CEDC80;
        if (g_0000000141CEDC88 == nullptr)
            protobuf_AddDesc_settings_game_accessibility_2eproto();
        *(void**)((char*)this + 0x78) = (void*)g_0000000141CEDC88;
        if (AudioSettings_default_instance_ == nullptr)
            protobuf_AddDesc_settings_game_audio_2eproto();
        *(void**)((char*)this + 0x80) = (void*)AudioSettings_default_instance_;
        if (g_0000000141CEDC68 == nullptr)
            protobuf_AddDesc_settings_game_automap_2eproto();
        *(void**)((char*)this + 0x88) = (void*)g_0000000141CEDC68;
        if (g_0000000141CEDC98 == nullptr)
            protobuf_AddDesc_settings_game_gameplay_2eproto();
        *(void**)((char*)this + 0x90) = (void*)g_0000000141CEDC98;
        if (g_0000000141CEDC58 == nullptr)
            protobuf_AddDesc_settings_game_graphics_2eproto();
        *(void**)((char*)this + 0x98) = (void*)g_0000000141CEDC58;
        if (g_0000000141CEDC70 == nullptr)
            protobuf_AddDesc_settings_game_ui_2eproto();
        *(void**)((char*)this + 0xA0) = (void*)g_0000000141CEDC70;
    }
};
extern bool g_0000000141E82675;   // 0x0000000141E82675

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x0000000140CF1800
void protobuf_AddDesc_user_report_V4_2eproto()
{
    if (g_0000000141E82675)
        return;
    g_0000000141E82675 = true;
#line 102 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\protobuf\\D2Proto\\user_report_V4.pb.cc"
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
    sub_0000000140A06B30(g_00000001416B8760, 1571);
    InternalRegisterGeneratedFile("user_report_V4.proto", (void (*)(void*, void*))&sub_0000000140CF1770);
    default_instance_ = (Object_140CF17C0*)new Object_140CF1C80;
    ((Links1_140CF1800*)default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570((void (*)())&sub_0000000140CF17C0);
}
