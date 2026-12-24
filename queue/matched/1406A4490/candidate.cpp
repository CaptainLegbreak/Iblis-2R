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

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
struct String_1400357E0
{
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
void sub_00000001409F2240();   // 0x00000001409F2240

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

#define GOOGLE_CHECK_NE(A, B) GOOGLE_CHECK((A) != (B))
#define GOOGLE_CHECK(EXPRESSION) \
    (EXPRESSION) ? (void)0 : LogFinisher_ProtoMerge() = LogMessage_ProtoMerge(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

namespace google { namespace protobuf { namespace internal {
extern bool g_0000000141CFAF16;   // 0x0000000141CFAF16
extern bool g_0000000141CFAF15;   // 0x0000000141CFAF15
inline bool IsStartupProtobufLibraryStarted() { return g_0000000141CFAF16; }
inline bool IsStartupProtobufLibraryComplete() { return g_0000000141CFAF15; }
} } }
// Deletable_00000001406A4420::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_00000001406A4420;
namespace Deletable_00000001406A4420_file
{
static Deletable_00000001406A4420* default_instance_;   // 0x0000000141CEDB08
}

struct ProtoString_14132B2C0;
struct Deletable_00000001406A4420;
void protobuf_AddDesc_telemetry_extensions_2eproto();   // 0x00000001407A7C80
void protobuf_AddDesc_common_user_data_2eproto();   // 0x00000001406D8C50
void protobuf_AddDesc_settings_game_accessibility_2eproto();   // 0x00000001406E5310
void protobuf_AddDesc_settings_game_audio_2eproto();   // 0x00000001406DA200
void protobuf_AddDesc_settings_game_automap_2eproto();   // 0x00000001406E10F0
void protobuf_AddDesc_settings_game_gameplay_2eproto();   // 0x00000001406E7560
void protobuf_AddDesc_settings_game_global_creation_2eproto();   // 0x00000001406DC6D0
void protobuf_AddDesc_settings_game_graphics_2eproto();   // 0x00000001406DD530
void protobuf_AddDesc_settings_game_online_creation_2eproto();   // 0x00000001406E32C0
void protobuf_AddDesc_settings_game_ui_2eproto();   // 0x00000001406E2360
void protobuf_AddDesc_settings_system_cpu_2eproto();   // 0x00000001406DFD70
void protobuf_AddDesc_settings_system_gpu_2eproto();   // 0x00000001406E6350
void protobuf_AddDesc_settings_system_memory_2eproto();   // 0x00000001406E46C0
extern const char g_000000014165BF60[];   // 0x000000014165BF60
void* sub_00000001406A43A0(void* p1, void* p2);   // 0x00000001406A43A0
extern const char g_000000014165C6A0[];   // 0x000000014165C6A0
extern const char g_000000014165C5C0[];   // 0x000000014165C5C0
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// file-local here: the link knew that nobody takes the address of a default instance pointer
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
static Deletable_00000001406A4420* GameClientClosed_ClosingContext_default_instance_;   // 0x0000000141CEDB10
static void* g_0000000141CEDC40;   // 0x0000000141CEDC40
static void* g_0000000141CEDC60;   // 0x0000000141CEDC60
static void* GpuDetails_default_instance_;   // 0x0000000141CEDC90
static void* g_0000000141CEDC80;   // 0x0000000141CEDC80
static void* g_0000000141CEDC88;   // 0x0000000141CEDC88
static void* AudioSettings_default_instance_;   // 0x0000000141CEDC48
static void* g_0000000141CEDC68;   // 0x0000000141CEDC68
static void* g_0000000141CEDC98;   // 0x0000000141CEDC98
static void* GlobalGameCreationSettings_default_instance_;   // 0x0000000141CEDC50
static void* g_0000000141CEDC58;   // 0x0000000141CEDC58
static void* OnlineGameCreationSettings_default_instance_;   // 0x0000000141CEDC78
static void* g_0000000141CEDC70;   // 0x0000000141CEDC70
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_00000001406A4420();   // 0x00000001406A4420
void protobuf_AddDesc_client_game_closed_2eproto();   // 0x00000001406A4490

void sub_0000000140A06B30(const void* pEncoded, int nSize);   // 0x0000000140A06B30
void* sub_00000001409F0070();   // 0x00000001409F0070
void sub_00000001409F0110(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x00000001409F0110
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_00000001409F0070();
    sub_00000001409F0110(pFactory, szFile, pfnRegister);
}


struct Object1_1406A4490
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
    Object1_1406A4490()
    {
        pVtbl = g_000000014165C6A0;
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

struct Object2_1406A4490
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object2_1406A4490()
    {
        pVtbl = g_000000014165C5C0;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p28 = (void*)pEmpty;
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1406A4490
{
    __forceinline void InitAsDefaultInstance()
    {
        if (GameClientClosed_ClosingContext_default_instance_ == nullptr)
            protobuf_AddDesc_client_game_closed_2eproto();
        *(void**)((char*)this + 0x18) = (void*)GameClientClosed_ClosingContext_default_instance_;
        if (g_0000000141CEDC40 == nullptr)
            protobuf_AddDesc_common_user_data_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141CEDC40;
        if (g_0000000141CEDC60 == nullptr)
            protobuf_AddDesc_settings_system_cpu_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141CEDC60;
        if (GpuDetails_default_instance_ == nullptr)
            protobuf_AddDesc_settings_system_gpu_2eproto();
        *(void**)((char*)this + 0x30) = (void*)GpuDetails_default_instance_;
        if (g_0000000141CEDC80 == nullptr)
            protobuf_AddDesc_settings_system_memory_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141CEDC80;
        if (g_0000000141CEDC88 == nullptr)
            protobuf_AddDesc_settings_game_accessibility_2eproto();
        *(void**)((char*)this + 0x40) = (void*)g_0000000141CEDC88;
        if (AudioSettings_default_instance_ == nullptr)
            protobuf_AddDesc_settings_game_audio_2eproto();
        *(void**)((char*)this + 0x48) = (void*)AudioSettings_default_instance_;
        if (g_0000000141CEDC68 == nullptr)
            protobuf_AddDesc_settings_game_automap_2eproto();
        *(void**)((char*)this + 0x50) = (void*)g_0000000141CEDC68;
        if (g_0000000141CEDC98 == nullptr)
            protobuf_AddDesc_settings_game_gameplay_2eproto();
        *(void**)((char*)this + 0x58) = (void*)g_0000000141CEDC98;
        if (GlobalGameCreationSettings_default_instance_ == nullptr)
            protobuf_AddDesc_settings_game_global_creation_2eproto();
        *(void**)((char*)this + 0x60) = (void*)GlobalGameCreationSettings_default_instance_;
        if (g_0000000141CEDC58 == nullptr)
            protobuf_AddDesc_settings_game_graphics_2eproto();
        *(void**)((char*)this + 0x68) = (void*)g_0000000141CEDC58;
        if (OnlineGameCreationSettings_default_instance_ == nullptr)
            protobuf_AddDesc_settings_game_online_creation_2eproto();
        *(void**)((char*)this + 0x70) = (void*)OnlineGameCreationSettings_default_instance_;
        if (g_0000000141CEDC70 == nullptr)
            protobuf_AddDesc_settings_game_ui_2eproto();
        *(void**)((char*)this + 0x78) = (void*)g_0000000141CEDC70;
    }
};

// 0x00000001406A4490
void protobuf_AddDesc_client_game_closed_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 123 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\protobuf\\D2Proto\\client_game_closed.pb.cc"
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
    sub_0000000140A06B30(g_000000014165BF60, 1627);
    InternalRegisterGeneratedFile("client_game_closed.proto", (void (*)(void*, void*))&sub_00000001406A43A0);
    Deletable_00000001406A4420_file::default_instance_ = (Deletable_00000001406A4420*)new Object1_1406A4490;
    GameClientClosed_ClosingContext_default_instance_ = (Deletable_00000001406A4420*)new Object2_1406A4490;
    ((Links1_1406A4490*)Deletable_00000001406A4420_file::default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570(&sub_00000001406A4420);
}
