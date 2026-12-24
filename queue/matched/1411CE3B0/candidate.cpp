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
// Deletable_00000001411CE2F0::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_00000001411CE2F0;
namespace Instance_141D20F28
{
static Deletable_00000001411CE2F0* default_instance_;   // 0x0000000141D20F28
}
// Message_1411CD9C0_18::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_00000001411CE2F0;
namespace Instance_141D20F30
{
static Deletable_00000001411CE2F0* default_instance_;   // 0x0000000141D20F30
}
// Deletable_00000001411CE2F0::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_00000001411CE2F0;
namespace Instance_141D20F20
{
static Deletable_00000001411CE2F0* default_instance_;   // 0x0000000141D20F20
}
// Deletable_00000001411CE2F0::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_00000001411CE2F0;
namespace Instance_141D20F18
{
static Deletable_00000001411CE2F0* default_instance_;   // 0x0000000141D20F18
}
// Object_1410F32B0::default_instance_, file-local here: the link knew that nobody takes its address
namespace Instance_141D20718
{
static void* default_instance_;   // 0x0000000141D20718
}

struct ProtoString_14132B2C0;
struct Deletable_00000001411CE2F0;
struct Deletable_0000000141140B10;
struct Message_1411CD9C0_18;
struct Object_1410F32B0;
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x00000001410EFAA0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();   // 0x0000000141112C40
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();   // 0x0000000141140B80
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x00000001411E5930
extern const char g_00000001416F8F90[];   // 0x00000001416F8F90
void* sub_00000001411CE200(void* p1, void* p2);   // 0x00000001411CE200
extern const char g_00000001416F93B8[];   // 0x00000001416F93B8
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// file-local here: the link knew that nobody takes the address of a default instance pointer
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_00000001416F94E8[];   // 0x00000001416F94E8
extern const char g_00000001416F9580[];   // 0x00000001416F9580
extern const char g_00000001416F9450[];   // 0x00000001416F9450
static void* g_0000000141D206D8;   // 0x0000000141D206D8
static void* g_0000000141D206E8;   // 0x0000000141D206E8
static Deletable_0000000141140B10* g_0000000141D20958;   // 0x0000000141D20958
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_00000001411CE2F0();   // 0x00000001411CE2F0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_types_2eproto();   // 0x00000001411CE3B0

void sub_0000000140A06B30(const void* pEncoded, int nSize);   // 0x0000000140A06B30
void* sub_00000001409F0070();   // 0x00000001409F0070
void sub_00000001409F0110(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x00000001409F0110
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_00000001409F0070();
    sub_00000001409F0110(pFactory, szFile, pfnRegister);
}


struct Object1_1411CE3B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object1_1411CE3B0()
    {
        pVtbl = g_00000001416F93B8;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_1411CE3B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object2_1411CE3B0()
    {
        pVtbl = g_00000001416F94E8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_1411CE3B0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    void* p30;
    bool n38;
    char pad39[0x7];
    Object3_1411CE3B0()
    {
        pVtbl = g_00000001416F9580;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p30 = nullptr;
        n38 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_1411CE3B0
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
    int n40;
    char pad44[0x4];
    void* p48;
    void* p50;
    void* p58;
    void* p60;
    void* p68;
    Object4_1411CE3B0()
    {
        pVtbl = g_00000001416F9450;
        p08 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        n40 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p28 = (void*)pEmpty;
        p58 = (void*)pEmpty;
        p60 = (void*)pEmpty;
        p18 = nullptr;
        p20 = nullptr;
        p48 = nullptr;
        p50 = nullptr;
        p68 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1411CE3B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141D20F30::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141D20F30::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1411CE3B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206D8;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1411CE3B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141D20718::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)Instance_141D20718::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_1411CE3B0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D20958;
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x48) = (void*)g_0000000141D20958;
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x50) = (void*)g_0000000141D20958;
        if (Instance_141D20718::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x68) = (void*)Instance_141D20718::default_instance_;
    }
};

// 0x00000001411CE3B0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_types_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 165 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\notification_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 166
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A06B30(g_00000001416F8F90, 1023);
    InternalRegisterGeneratedFile("bgs/low/pb/client/notification_types.proto", (void (*)(void*, void*))&sub_00000001411CE200);
    Instance_141D20F28::default_instance_ = (Deletable_00000001411CE2F0*)new Object1_1411CE3B0;
    Instance_141D20F30::default_instance_ = (Deletable_00000001411CE2F0*)new Object2_1411CE3B0;
    Instance_141D20F20::default_instance_ = (Deletable_00000001411CE2F0*)new Object3_1411CE3B0;
    Instance_141D20F18::default_instance_ = (Deletable_00000001411CE2F0*)new Object4_1411CE3B0;
    ((Links1_1411CE3B0*)Instance_141D20F28::default_instance_)->InitAsDefaultInstance();
    ((Links2_1411CE3B0*)Instance_141D20F30::default_instance_)->InitAsDefaultInstance();
    ((Links3_1411CE3B0*)Instance_141D20F20::default_instance_)->InitAsDefaultInstance();
    ((Links4_1411CE3B0*)Instance_141D20F18::default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570(&sub_00000001411CE2F0);
}
