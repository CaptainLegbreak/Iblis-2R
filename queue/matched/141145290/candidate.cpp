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
// Message_141148770::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141148770;
namespace Instance_141D20978
{
static Message_141148770* default_instance_;   // 0x0000000141D20978
}
// Message_141D209B0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141D209B0;
namespace Instance_141D209B0
{
static Message_141D209B0* default_instance_;   // 0x0000000141D209B0
}

struct Message_141148770;
struct ProtoString_14132B2C0;
struct Message_141D209B0;
struct Deletable_0000000141140B10;
struct Constructed_1411458C0;
struct Message_141147200;
struct Constructed_1411458C0
{
    Constructed_1411458C0();   // 0x00000001411458C0
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x70];
};
struct Message_141147200
{
    Message_141147200();   // 0x0000000141147200
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x80];
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();   // 0x0000000141140B80
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x00000001411E5930
extern const char g_00000001416E5DD0[];   // 0x00000001416E5DD0
void* sub_0000000141144EB0(void* pArg1, void* pArg2);   // 0x0000000141144EB0
// file-local here: the link knew that nobody takes the address of a default instance pointer
static void* g_0000000141D20998;   // 0x0000000141D20998
extern char g_00000001416E6A68[];   // 0x00000001416E6A68
static void* g_0000000141D20988;   // 0x0000000141D20988
extern char g_00000001416E6D10[];   // 0x00000001416E6D10
static void* g_0000000141D20980;   // 0x0000000141D20980
extern char g_00000001416E6DA8[];   // 0x00000001416E6DA8
static void* g_0000000141D209A0;   // 0x0000000141D209A0
extern const char g_00000001416E6BD0[];   // 0x00000001416E6BD0
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
static void* VersionInfo_default_instance_;   // 0x0000000141D209A8
extern const char g_00000001416E6C68[];   // 0x00000001416E6C68
extern char g_00000001416E68A0[];   // 0x00000001416E68A0
static void* g_0000000141D209C0;   // 0x0000000141D209C0
extern const char g_00000001416E6E40[];   // 0x00000001416E6E40
static void* g_0000000141D209B8;   // 0x0000000141D209B8
extern char g_00000001416E6938[];   // 0x00000001416E6938
static void* g_0000000141D20990;   // 0x0000000141D20990
static Deletable_0000000141140B10* g_0000000141D20958;   // 0x0000000141D20958
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_00000001411450C0();   // 0x00000001411450C0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto();   // 0x0000000141145290

void sub_0000000140A06B30(const void* pEncoded, int nSize);   // 0x0000000140A06B30
void* sub_00000001409F0070();   // 0x00000001409F0070
void sub_00000001409F0110(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x00000001409F0110
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_00000001409F0070();
    sub_00000001409F0110(pFactory, szFile, pfnRegister);
}


struct Object3_141145290
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    char pad1C[0x4];
    Object3_141145290()
    {
        pVtbl = g_00000001416E6A68;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_141145290
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object4_141145290()
    {
        pVtbl = g_00000001416E6D10;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n28 = 0;
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_141145290
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    int n20;
    char pad24[0x4];
    Object5_141145290()
    {
        pVtbl = g_00000001416E6DA8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_141145290
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    int n20;
    bool n24;
    char pad25[0x3];
    void* p28;
    Object6_141145290()
    {
        pVtbl = g_00000001416E6BD0;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        n20 = 0;
        n24 = 0;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_141145290
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object7_141145290()
    {
        pVtbl = g_00000001416E6C68;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_141145290
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    char pad1C[0x4];
    Object8_141145290()
    {
        pVtbl = g_00000001416E68A0;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_141145290
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object9_141145290()
    {
        pVtbl = (char*)g_00000001416E6E40;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_141145290
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object10_141145290()
    {
        pVtbl = g_00000001416E6938;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_141145290
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_141145290
{
    __forceinline void InitAsDefaultInstance()
    {
        if (VersionInfo_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto();
        *(void**)((char*)this + 0x18) = (void*)VersionInfo_default_instance_;
    }
};

// 0x0000000141145290
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 313 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\authentication_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 314
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A06B30(g_00000001416E5DD0, 2539);
    InternalRegisterGeneratedFile("bgs/low/pb/client/authentication_service.proto", (void (*)(void*, void*))&sub_0000000141144EB0);
    g_0000000141D20998 = (void*)new Constructed_1411458C0;
    Instance_141D20978::default_instance_ = (Message_141148770*)new Message_141147200;
    g_0000000141D20988 = (void*)new Object3_141145290;
    g_0000000141D20980 = (void*)new Object4_141145290;
    g_0000000141D209A0 = (void*)new Object5_141145290;
    VersionInfo_default_instance_ = (void*)new Object6_141145290;
    Instance_141D209B0::default_instance_ = (Message_141D209B0*)new Object7_141145290;
    g_0000000141D209C0 = (void*)new Object8_141145290;
    g_0000000141D209B8 = (void*)new Object9_141145290;
    g_0000000141D20990 = (void*)new Object10_141145290;
    ((Links1_141145290*)Instance_141D20978::default_instance_)->InitAsDefaultInstance();
    ((Links2_141145290*)Instance_141D209B0::default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570(&sub_00000001411450C0);
}
