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
// Deletable_000000014072CF60::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_000000014072CF60;
namespace Deletable_000000014072CF60_file
{
static Deletable_000000014072CF60* default_instance_;   // 0x0000000141DDCDA8
}
// Deletable_000000014073EA00::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_000000014073EA00;
namespace Deletable_000000014073EA00_file
{
static Deletable_000000014073EA00* default_instance_;   // 0x0000000141DDCE18
}

struct ProtoString_1413B9650;
struct Deletable_000000014072CF60;
struct Deletable_000000014075B2E0;
struct Deletable_0000000140759270;
struct Deletable_000000014073EA00;
void protobuf_AddDesc_telemetry_extensions_2eproto();   // 0x0000000140818DA0
void protobuf_AddDesc_common_user_data_2eproto();   // 0x0000000140748950
void protobuf_AddDesc_common_character_details_2eproto();   // 0x000000014073D400
void protobuf_AddDesc_common_game_context_2eproto();   // 0x000000014073EA70
void protobuf_AddDesc_common_skill_state_2eproto();   // 0x00000001407592E0
void protobuf_AddDesc_common_inventory_state_2eproto();   // 0x000000014075B350
void protobuf_AddDesc_common_stat_entry_2eproto();   // 0x0000000140758130
extern const char g_000000014174C2E0[];   // 0x000000014174C2E0
void* sub_000000014072CEE0(void* p1, void* p2);   // 0x000000014072CEE0
extern const char g_000000014174C638[];   // 0x000000014174C638
extern const char g_000000014174C6D0[];   // 0x000000014174C6D0
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// file-local here: the link knew that nobody takes the address of a default instance pointer
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
static Deletable_000000014072CF60* BossKilled_BossDetails_default_instance_;   // 0x0000000141DDCDB0
static Deletable_000000014075B2E0* g_0000000141DDCED0;   // 0x0000000141DDCED0
static Deletable_0000000140759270* g_0000000141DDCEC0;   // 0x0000000141DDCEC0
static void* g_0000000141DDCE08;   // 0x0000000141DDCE08
static void* g_0000000141DDCE50;   // 0x0000000141DDCE50
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_000000014072CF60();   // 0x000000014072CF60
void protobuf_AddDesc_game_boss_killed_2eproto();   // 0x000000014072CFD0

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object1_14072CFD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    int n30;
    char pad34[0x4];
    void* p38;
    void* p40;
    void* p48;
    void* p50;
    void* p58;
    Object1_14072CFD0()
    {
        pVtbl = g_000000014174C638;
        p08 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        p50 = nullptr;
        p58 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_14072CFD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object2_14072CFD0()
    {
        pVtbl = g_000000014174C6D0;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_14072CFD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (BossKilled_BossDetails_default_instance_ == nullptr)
            protobuf_AddDesc_game_boss_killed_2eproto();
        *(void**)((char*)this + 0x18) = (void*)BossKilled_BossDetails_default_instance_;
        if (g_0000000141DDCED0 == nullptr)
            protobuf_AddDesc_common_inventory_state_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141DDCED0;
        if (g_0000000141DDCEC0 == nullptr)
            protobuf_AddDesc_common_skill_state_2eproto();
        *(void**)((char*)this + 0x40) = (void*)g_0000000141DDCEC0;
        if (g_0000000141DDCE08 == nullptr)
            protobuf_AddDesc_common_character_details_2eproto();
        *(void**)((char*)this + 0x48) = (void*)g_0000000141DDCE08;
        if (Deletable_000000014073EA00_file::default_instance_ == nullptr)
            protobuf_AddDesc_common_game_context_2eproto();
        *(void**)((char*)this + 0x50) = (void*)Deletable_000000014073EA00_file::default_instance_;
        if (g_0000000141DDCE50 == nullptr)
            protobuf_AddDesc_common_user_data_2eproto();
        *(void**)((char*)this + 0x58) = (void*)g_0000000141DDCE50;
    }
};

// 0x000000014072CFD0
void protobuf_AddDesc_game_boss_killed_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 116 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\game_boss_killed.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 117
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_telemetry_extensions_2eproto();
    protobuf_AddDesc_common_user_data_2eproto();
    protobuf_AddDesc_common_character_details_2eproto();
    protobuf_AddDesc_common_game_context_2eproto();
    protobuf_AddDesc_common_skill_state_2eproto();
    protobuf_AddDesc_common_inventory_state_2eproto();
    protobuf_AddDesc_common_stat_entry_2eproto();
    sub_0000000140A808C0(g_000000014174C2E0, 853);
    InternalRegisterGeneratedFile("game_boss_killed.proto", (void (*)(void*, void*))&sub_000000014072CEE0);
    Deletable_000000014072CF60_file::default_instance_ = (Deletable_000000014072CF60*)new Object1_14072CFD0;
    BossKilled_BossDetails_default_instance_ = (Deletable_000000014072CF60*)new Object2_14072CFD0;
    ((Links1_14072CFD0*)Deletable_000000014072CF60_file::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_000000014072CF60);
}
