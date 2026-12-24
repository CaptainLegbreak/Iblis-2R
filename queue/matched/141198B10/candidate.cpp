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

struct Deletable_0000000141140B10;
struct Message_141199C50;
struct Defaults_14119A470;
struct Message_141D20D48;
struct Message_141D20D58;
struct Message141221330;
struct Message_141D20D28;
struct Object_14119DB10;
struct Message_141199C50
{
    static Message_141199C50* default_instance_;   // 0x0000000141D20D38
};
struct Defaults_14119A470
{
    static Defaults_14119A470* default_instance_;   // 0x0000000141D20D40
};
struct Message_141D20D48
{
    static Message_141D20D48* default_instance_;   // 0x0000000141D20D48
};
struct Message_141D20D58
{
    static Message_141D20D58* default_instance_;   // 0x0000000141D20D58
};
struct Message141221330
{
    static Message141221330* default_instance_;   // 0x0000000141D20D50
};
struct Message_141D20D28
{
    static Message_141D20D28* default_instance_;   // 0x0000000141D20D28
};
struct Object_14119DB10
{
    static Object_14119DB10* default_instance_;   // 0x0000000141D20D60
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();   // 0x0000000141140B80
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto();   // 0x000000014110E470
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x00000001411E5930
extern const char g_00000001416F25F0[];   // 0x00000001416F25F0
void* sub_0000000141198790(void* pArg1, void* pArg2);   // 0x0000000141198790
extern void* g_00000001416F2FA0[];   // 0x00000001416F2FA0
extern const char g_00000001416F3168[];   // 0x00000001416F3168
extern char g_00000001416F3200[];   // 0x00000001416F3200
extern char g_00000001416F3298[];   // 0x00000001416F3298
extern void* g_00000001416F3478[];   // 0x00000001416F3478
struct Deletable_00000001406A4420;
extern Deletable_00000001406A4420* g_0000000141D20D30;   // 0x0000000141D20D30
extern void* g_00000001416F3038[];   // 0x00000001416F3038
extern const char g_00000001416F30D0[];   // 0x00000001416F30D0
extern void* g_00000001416F3348[];   // 0x00000001416F3348
extern Deletable_00000001406A4420* g_0000000141D20D20;   // 0x0000000141D20D20
extern void* g_00000001416F33E0[];   // 0x00000001416F33E0
// file-local here: the link knew that nobody takes the address of a default instance pointer
static Deletable_0000000141140B10* g_0000000141D20958;   // 0x0000000141D20958
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_0000000141198970();   // 0x0000000141198970

void sub_0000000140A06B30(const void* pEncoded, int nSize);   // 0x0000000140A06B30
void* sub_00000001409F0070();   // 0x00000001409F0070
void sub_00000001409F0110(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x00000001409F0110
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_00000001409F0070();
    sub_00000001409F0110(pFactory, szFile, pfnRegister);
}


struct Object1_141198B10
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
    int n50;
    char pad54[0x4];
    Object1_141198B10()
    {
        pVtbl = g_00000001416F2FA0;
        p08 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        n50 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_141198B10
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object2_141198B10()
    {
        pVtbl = g_00000001416F3168;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_141198B10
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
    bool n40;
    char pad41[0x7];
    Object3_141198B10()
    {
        pVtbl = g_00000001416F3200;
        p08 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        n40 = 0;
        p38 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_141198B10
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
    Object4_141198B10()
    {
        pVtbl = g_00000001416F3298;
        p08 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p38 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_141198B10
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object5_141198B10()
    {
        pVtbl = (const char*)g_00000001416F3478;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_141198B10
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
    int n58;
    char pad5C[0x4];
    void* p60;
    Object6_141198B10()
    {
        pVtbl = g_00000001416F3038;
        p08 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        p50 = nullptr;
        n58 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p60 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_141198B10
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    int n20;
    char pad24[0x4];
    Object7_141198B10()
    {
        pVtbl = g_00000001416F30D0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        n20 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_141198B10
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object8_141198B10()
    {
        pVtbl = (const char*)g_00000001416F3348;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_141198B10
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
    Object9_141198B10()
    {
        pVtbl = g_00000001416F33E0;
        p08 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p38 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_141198B10
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D20958;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_141198B10
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D20958;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_141198B10
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141D20958;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_141198B10
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141D20958;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_141198B10
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_141198B10
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links7_141198B10
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
    }
};

// 0x0000000141198B10
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 281 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\presence_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 282
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A06B30(g_00000001416F25F0, 2283);
    InternalRegisterGeneratedFile("bgs/low/pb/client/presence_service.proto", (void (*)(void*, void*))&sub_0000000141198790);
    Message_141199C50::default_instance_ = (Message_141199C50*)new Object1_141198B10;
    Defaults_14119A470::default_instance_ = (Defaults_14119A470*)new Object2_141198B10;
    Message_141D20D48::default_instance_ = (Message_141D20D48*)new Object3_141198B10;
    Message_141D20D58::default_instance_ = (Message_141D20D58*)new Object4_141198B10;
    g_0000000141D20D30 = (Deletable_00000001406A4420*)(new Object5_141198B10);
    Message141221330::default_instance_ = (Message141221330*)new Object6_141198B10;
    Message_141D20D28::default_instance_ = (Message_141D20D28*)new Object7_141198B10;
    g_0000000141D20D20 = (Deletable_00000001406A4420*)(new Object8_141198B10);
    Object_14119DB10::default_instance_ = (Object_14119DB10*)new Object9_141198B10;
    ((Links1_141198B10*)Message_141199C50::default_instance_)->InitAsDefaultInstance();
    ((Links2_141198B10*)Defaults_14119A470::default_instance_)->InitAsDefaultInstance();
    ((Links3_141198B10*)Message_141D20D48::default_instance_)->InitAsDefaultInstance();
    ((Links4_141198B10*)Message_141D20D58::default_instance_)->InitAsDefaultInstance();
    ((Links5_141198B10*)Message141221330::default_instance_)->InitAsDefaultInstance();
    ((Links6_141198B10*)Message_141D20D28::default_instance_)->InitAsDefaultInstance();
    ((Links7_141198B10*)Object_14119DB10::default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570(&sub_0000000141198970);
}
