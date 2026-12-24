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
// Message_1411CCED0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411CCED0;
namespace Instance_141E0FBA0
{
static Message_1411CCED0* default_instance_;   // 0x0000000141E0FBA0
}
// Message_141E0FBC8::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141E0FBC8;
namespace Instance_141E0FBC8
{
static Message_141E0FBC8* default_instance_;   // 0x0000000141E0FBC8
}

struct Message_1411CCED0;
struct ProtoString_1413B9650;
struct Message_141E0FBC8;
struct Deletable_00000001411C5270;
struct Constructed_1411CA020;
struct Message_1411CB960;
struct Constructed_1411CA020
{
    Constructed_1411CA020();   // 0x00000001411CA020
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x70];
};
struct Message_1411CB960
{
    Message_1411CB960();   // 0x00000001411CB960
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x80];
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();   // 0x00000001411C52E0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x000000014126A2D0
extern const char g_00000001417D3470[];   // 0x00000001417D3470
void* sub_00000001411C9610(void* pArg1, void* pArg2);   // 0x00000001411C9610
// file-local here: the link knew that nobody takes the address of a default instance pointer
static void* g_0000000141E0FBB0;   // 0x0000000141E0FBB0
extern char g_00000001417D3E60[];   // 0x00000001417D3E60
static void* g_0000000141E0FBE8;   // 0x0000000141E0FBE8
extern char g_00000001417D4430[];   // 0x00000001417D4430
static void* g_0000000141E0FBE0;   // 0x0000000141E0FBE0
extern char g_00000001417D4398[];   // 0x00000001417D4398
static void* g_0000000141E0FBB8;   // 0x0000000141E0FBB8
extern const char g_00000001417D41D0[];   // 0x00000001417D41D0
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
static void* VersionInfo_default_instance_;   // 0x0000000141E0FBC0
extern const char g_00000001417D4268[];   // 0x00000001417D4268
extern char g_00000001417D3F60[];   // 0x00000001417D3F60
static void* g_0000000141E0FBD0;   // 0x0000000141E0FBD0
extern const char g_00000001417D4300[];   // 0x00000001417D4300
static void* g_0000000141E0FBD8;   // 0x0000000141E0FBD8
extern char g_00000001417D3FF8[];   // 0x00000001417D3FF8
static void* g_0000000141E0FBA8;   // 0x0000000141E0FBA8
static Deletable_00000001411C5270* g_0000000141E0FB80;   // 0x0000000141E0FB80
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_00000001411C9820();   // 0x00000001411C9820
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto();   // 0x00000001411C99F0

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object3_1411C99F0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    char pad1C[0x4];
    Object3_1411C99F0()
    {
        pVtbl = g_00000001417D3E60;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_1411C99F0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object4_1411C99F0()
    {
        pVtbl = g_00000001417D4430;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n28 = 0;
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_1411C99F0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    int n20;
    char pad24[0x4];
    Object5_1411C99F0()
    {
        pVtbl = g_00000001417D4398;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_1411C99F0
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
    Object6_1411C99F0()
    {
        pVtbl = g_00000001417D41D0;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        n20 = 0;
        n24 = 0;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_1411C99F0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object7_1411C99F0()
    {
        pVtbl = g_00000001417D4268;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_1411C99F0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    char pad1C[0x4];
    Object8_1411C99F0()
    {
        pVtbl = g_00000001417D3F60;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_1411C99F0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object9_1411C99F0()
    {
        pVtbl = (char*)g_00000001417D4300;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_1411C99F0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object10_1411C99F0()
    {
        pVtbl = g_00000001417D3FF8;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1411C99F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1411C99F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (VersionInfo_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto();
        *(void**)((char*)this + 0x18) = (void*)VersionInfo_default_instance_;
    }
};

// 0x00000001411C99F0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 313 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\authentication_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 314
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A808C0(g_00000001417D3470, 2539);
    InternalRegisterGeneratedFile("bgs/low/pb/client/authentication_service.proto", (void (*)(void*, void*))&sub_00000001411C9610);
    g_0000000141E0FBB0 = (void*)new Constructed_1411CA020;
    Instance_141E0FBA0::default_instance_ = (Message_1411CCED0*)new Message_1411CB960;
    g_0000000141E0FBE8 = (void*)new Object3_1411C99F0;
    g_0000000141E0FBE0 = (void*)new Object4_1411C99F0;
    g_0000000141E0FBB8 = (void*)new Object5_1411C99F0;
    VersionInfo_default_instance_ = (void*)new Object6_1411C99F0;
    Instance_141E0FBC8::default_instance_ = (Message_141E0FBC8*)new Object7_1411C99F0;
    g_0000000141E0FBD0 = (void*)new Object8_1411C99F0;
    g_0000000141E0FBD8 = (void*)new Object9_1411C99F0;
    g_0000000141E0FBA8 = (void*)new Object10_1411C99F0;
    ((Links1_1411C99F0*)Instance_141E0FBA0::default_instance_)->InitAsDefaultInstance();
    ((Links2_1411C99F0*)Instance_141E0FBC8::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_00000001411C9820);
}
