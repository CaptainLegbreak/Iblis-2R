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
// Object_1411F9DB0::default_instance_, file-local here: the link knew that nobody takes its address
struct Object_1411F9DB0;
namespace Instance_141D210F8
{
static Object_1411F9DB0* default_instance_;   // 0x0000000141D210F8
}
// Object_1411FA8F0::default_instance_, file-local here: the link knew that nobody takes its address
struct Object_1411FA8F0;
namespace Instance_141D210B8
{
static Object_1411FA8F0* default_instance_;   // 0x0000000141D210B8
}
// Object_1411FB880::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411FB100;
namespace Instance_141D21108
{
static Message_1411FB100* default_instance_;   // 0x0000000141D21108
}
// Object_1411FCC70::default_instance_, file-local here: the link knew that nobody takes its address
struct Object_1411FCC70;
namespace Instance_141D210E0
{
static Object_1411FCC70* default_instance_;   // 0x0000000141D210E0
}

struct ProtoString_14132B2C0;
struct Object_1411F9DB0;
struct Object_1411FA8F0;
struct Message_1411FB100;
struct Object_1411FCC70;
struct Constructed_1411F8890;
struct Object_1411FB880;
struct Constructed_1411F8890
{
    Constructed_1411F8890();   // 0x00000001411F8890
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x50];
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fgame_account_handle_2eproto();   // 0x00000001411F5F20
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x00000001411E5930
extern const char g_00000001416FE830[];   // 0x00000001416FE830
void* sub_00000001411F7770(void* pArg1, void* pArg2);   // 0x00000001411F7770
extern const char g_00000001416FF070[];   // 0x00000001416FF070
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// file-local here: the link knew that nobody takes the address of a default instance pointer
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
static void* CreateOptions_default_instance_;   // 0x0000000141D210C0
extern void* g_00000001416FF238[];   // 0x00000001416FF238
static void* g_141D210D8;   // 0x0000000141D210D8
static void* g_141D21100;   // 0x0000000141D21100
extern const char g_00000001416FF400[];   // 0x00000001416FF400
extern const char g_00000001416FF2D0[];   // 0x00000001416FF2D0
extern char g_00000001416FF5D8[];   // 0x00000001416FF5D8
static void* g_141D210E8;   // 0x0000000141D210E8
extern const char g_00000001416FF540[];   // 0x00000001416FF540
extern void* g_00000001416FF368[];   // 0x00000001416FF368
static void* g_141D210D0;   // 0x0000000141D210D0
static void* g_0000000141E786E0;   // 0x0000000141E786E0
extern const char g_00000001416FF690[];   // 0x00000001416FF690
extern char g_00000001416FF4A8[];   // 0x00000001416FF4A8
static void* g_141D210C8;   // 0x0000000141D210C8
extern const char g_00000001416FF108[];   // 0x00000001416FF108
static void* SessionKey_default_instance_;   // 0x0000000141D210F0
static void* g_0000000141CEDC60;   // 0x0000000141D210B0
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_00000001411F79B0();   // 0x00000001411F79B0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto();   // 0x00000001411F7BE0

void sub_0000000140A06B30(const void* pEncoded, int nSize);   // 0x0000000140A06B30
void* sub_00000001409F0070();   // 0x00000001409F0070
void sub_00000001409F0110(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x00000001409F0110
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_00000001409F0070();
    sub_00000001409F0110(pFactory, szFile, pfnRegister);
}


struct Object1_1411F7BE0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object1_1411F7BE0()
    {
        pVtbl = g_00000001416FF070;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_1411F7BE0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    short n18;
    char pad1A[0x6];
    Object2_1411F7BE0()
    {
        pVtbl = g_00000001416FF238;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n18 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_1411F7BE0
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
    Object4_1411F7BE0()
    {
        pVtbl = g_00000001416FF400;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p28 = (void*)pEmpty;
        p18 = nullptr;
        p20 = nullptr;
        n30 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_1411F7BE0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object5_1411F7BE0()
    {
        pVtbl = g_00000001416FF2D0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_1411F7BE0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    bool n20;
    char pad21[0x7];
    Object6_1411F7BE0()
    {
        pVtbl = g_00000001416FF5D8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_1411F7BE0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    Object7_1411F7BE0()
    {
        pVtbl = g_00000001416FF540;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_1411F7BE0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    char pad18[0x8];
    int n20;
    char pad24[0x4];
    Object8_1411F7BE0()
    {
        pVtbl = (const char*)g_00000001416FF368;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_1411F7BE0
{
    char a00[16];
    Object9_1411F7BE0()
    {
        memset(a00, 0, sizeof(a00));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_1411F7BE0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    short n20;
    bool n22;
    char pad23[0x5];
    Object10_1411F7BE0()
    {
        pVtbl = g_00000001416FF690;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        n20 = 0;
        n22 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object11_1411F7BE0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    int n20;
    char pad24[0x4];
    Object11_1411F7BE0()
    {
        pVtbl = g_00000001416FF4A8;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object12_1411F7BE0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object12_1411F7BE0()
    {
        pVtbl = g_00000001416FF108;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1411F7BE0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141CEDC60 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fgame_account_handle_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141CEDC60;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1411F7BE0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141D210E0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141D210E0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1411F7BE0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141D210F8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141D210F8::default_instance_;
        if (Instance_141D210B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141D210B8::default_instance_;
        if (g_141D210E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_141D210E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_1411F7BE0
{
    __forceinline void InitAsDefaultInstance()
    {
        *(void**)((char*)this + 0x0) = (void*)g_0000000141CFBD30;
        *(int*)((char*)g_0000000141E786E0 + 0x8) = 0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_1411F7BE0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_141D210D0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_141D210D0;
    }
};

// 0x00000001411F7BE0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 347 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\session_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 348
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fgame_account_handle_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A06B30(g_00000001416FE830, 2111);
    InternalRegisterGeneratedFile("bgs/low/pb/client/api/client/v2/session_types.proto", (void (*)(void*, void*))&sub_00000001411F7770);
    CreateOptions_default_instance_ = (void*)new Object1_1411F7BE0;
    g_141D210D8 = (void*)new Object2_1411F7BE0;
    g_141D21100 = (void*)new Constructed_1411F8890;
    Instance_141D210F8::default_instance_ = (Object_1411F9DB0*)new Object4_1411F7BE0;
    Instance_141D210B8::default_instance_ = (Object_1411FA8F0*)new Object5_1411F7BE0;
    g_141D210E8 = (void*)new Object6_1411F7BE0;
    Instance_141D21108::default_instance_ = (Message_1411FB100*)new Object7_1411F7BE0;
    g_141D210D0 = (void*)new Object8_1411F7BE0;
    g_0000000141E786E0 = (void*)new Object9_1411F7BE0;
    Instance_141D210E0::default_instance_ = (Object_1411FCC70*)new Object10_1411F7BE0;
    g_141D210C8 = (void*)new Object11_1411F7BE0;
    SessionKey_default_instance_ = (void*)new Object12_1411F7BE0;
    ((Links1_1411F7BE0*)Instance_141D210F8::default_instance_)->InitAsDefaultInstance();
    ((Links2_1411F7BE0*)Instance_141D210B8::default_instance_)->InitAsDefaultInstance();
    ((Links3_1411F7BE0*)Instance_141D21108::default_instance_)->InitAsDefaultInstance();
    ((Links4_1411F7BE0*)g_0000000141E786E0)->InitAsDefaultInstance();
    ((Links5_1411F7BE0*)Instance_141D210E0::default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570(&sub_00000001411F79B0);
}
