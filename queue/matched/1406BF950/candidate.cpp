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

struct Deletable_00000001406BF8E0;
struct Deletable_00000001406EB5E0;
struct Deletable_00000001406E9570;
struct Deletable_00000001406CED00;
struct Deletable_00000001406EDBC0;
struct Deletable_00000001406BF8E0
{
    static Deletable_00000001406BF8E0* default_instance_;   // 0x0000000141CEDBA8
};
struct Deletable_00000001406CED00
{
    static Deletable_00000001406CED00* default_instance_;   // 0x0000000141CEDC08
};
struct Deletable_00000001406EDBC0
{
    static Deletable_00000001406EDBC0* default_instance_;   // 0x0000000141CEDCD0
};
void protobuf_AddDesc_telemetry_extensions_2eproto();   // 0x00000001407A7C80
void protobuf_AddDesc_common_user_data_2eproto();   // 0x00000001406D8C50
void protobuf_AddDesc_common_character_details_2eproto();   // 0x00000001406CD700
void protobuf_AddDesc_common_game_context_2eproto();   // 0x00000001406CED70
void protobuf_AddDesc_common_inventory_state_2eproto();   // 0x00000001406EB650
void protobuf_AddDesc_common_skill_state_2eproto();   // 0x00000001406E95E0
void protobuf_AddDesc_common_stat_entry_2eproto();   // 0x00000001406E8430
void protobuf_AddDesc_common_attacker_state_2eproto();   // 0x00000001406EDC30
extern const char g_000000014165FC20[];   // 0x000000014165FC20
void* sub_00000001406BF860(void* p1, void* p2);   // 0x00000001406BF860
extern void* g_00000001416600A0[];   // 0x00000001416600A0
extern const char g_0000000141660008[];   // 0x0000000141660008
// file-local here: the link knew that nobody takes the address of a default instance pointer
static Deletable_00000001406BF8E0* g_0000000141CEDBB0;   // 0x0000000141CEDBB0
static void* g_0000000141CEDC40;   // 0x0000000141CEDC40
static Deletable_00000001406EB5E0* g_0000000141CEDCB8;   // 0x0000000141CEDCB8
static Deletable_00000001406E9570* g_0000000141CEDCA8;   // 0x0000000141CEDCA8
static void* g_0000000141CEDBF8;   // 0x0000000141CEDBF8
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_00000001406BF8E0();   // 0x00000001406BF8E0
void protobuf_AddDesc_game_player_died_2eproto();   // 0x00000001406BF950

void sub_0000000140A06B30(const void* pEncoded, int nSize);   // 0x0000000140A06B30
void* sub_00000001409F0070();   // 0x00000001409F0070
void sub_00000001409F0110(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x00000001409F0110
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_00000001409F0070();
    sub_00000001409F0110(pFactory, szFile, pfnRegister);
}


struct Object1_1406BF950
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    int n38;
    char pad3C[0x4];
    void* p40;
    void* p48;
    void* p50;
    void* p58;
    void* p60;
    Object1_1406BF950()
    {
        pVtbl = g_00000001416600A0;
        p08 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        n38 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        p50 = nullptr;
        p58 = nullptr;
        p60 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_1406BF950
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    bool n28;
    char pad29[0x7];
    Object2_1406BF950()
    {
        pVtbl = g_0000000141660008;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1406BF950
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141CEDC40 == nullptr)
            protobuf_AddDesc_common_user_data_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141CEDC40;
        if (g_0000000141CEDBB0 == nullptr)
            protobuf_AddDesc_game_player_died_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141CEDBB0;
        if (g_0000000141CEDCB8 == nullptr)
            protobuf_AddDesc_common_inventory_state_2eproto();
        *(void**)((char*)this + 0x40) = (void*)g_0000000141CEDCB8;
        if (g_0000000141CEDCA8 == nullptr)
            protobuf_AddDesc_common_skill_state_2eproto();
        *(void**)((char*)this + 0x48) = (void*)g_0000000141CEDCA8;
        if (g_0000000141CEDBF8 == nullptr)
            protobuf_AddDesc_common_character_details_2eproto();
        *(void**)((char*)this + 0x50) = (void*)g_0000000141CEDBF8;
        if (Deletable_00000001406CED00::default_instance_ == nullptr)
            protobuf_AddDesc_common_game_context_2eproto();
        *(void**)((char*)this + 0x58) = (void*)Deletable_00000001406CED00::default_instance_;
        if (Deletable_00000001406EDBC0::default_instance_ == nullptr)
            protobuf_AddDesc_common_attacker_state_2eproto();
        *(void**)((char*)this + 0x60) = (void*)Deletable_00000001406EDBC0::default_instance_;
    }
};

// 0x00000001406BF950
void protobuf_AddDesc_game_player_died_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 118 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\protobuf\\D2Proto\\game_player_died.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 119
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_telemetry_extensions_2eproto();
    protobuf_AddDesc_common_user_data_2eproto();
    protobuf_AddDesc_common_character_details_2eproto();
    protobuf_AddDesc_common_game_context_2eproto();
    protobuf_AddDesc_common_inventory_state_2eproto();
    protobuf_AddDesc_common_skill_state_2eproto();
    protobuf_AddDesc_common_stat_entry_2eproto();
    protobuf_AddDesc_common_attacker_state_2eproto();
    sub_0000000140A06B30(g_000000014165FC20, 993);
    InternalRegisterGeneratedFile("game_player_died.proto", (void (*)(void*, void*))&sub_00000001406BF860);
    Deletable_00000001406BF8E0::default_instance_ = (Deletable_00000001406BF8E0*)new Object1_1406BF950;
    g_0000000141CEDBB0 = (Deletable_00000001406BF8E0*)new Object2_1406BF950;
    ((Links1_1406BF950*)Deletable_00000001406BF8E0::default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570(&sub_00000001406BF8E0);
}
