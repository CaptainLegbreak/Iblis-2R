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
// Object_1411FF9D0::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_00000001411FEE30;
namespace Instance_141E0FE10
{
static Deletable_00000001411FEE30* default_instance_;   // 0x0000000141E0FE10
}
// Object_1412001F0::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_00000001411FEE30;
namespace Instance_141E0FE08
{
static Deletable_00000001411FEE30* default_instance_;   // 0x0000000141E0FE08
}
// Object_141200A60::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_00000001411FEE30;
namespace Instance_141E0FE20
{
static Deletable_00000001411FEE30* default_instance_;   // 0x0000000141E0FE20
}
// Object_1412012C0::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_00000001411FEE30;
namespace Instance_141E0FE18
{
static Deletable_00000001411FEE30* default_instance_;   // 0x0000000141E0FE18
}
// Object_1412018B0::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_00000001411FEE30;
namespace Instance_141E0FE00
{
static Deletable_00000001411FEE30* default_instance_;   // 0x0000000141E0FE00
}
// Object_141201E80::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_00000001411FEE30;
namespace Instance_141E0FE28
{
static Deletable_00000001411FEE30* default_instance_;   // 0x0000000141E0FE28
}
// Object_141203900::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_0000000141202AD0;
namespace Instance_141E0FE40
{
static Deletable_0000000141202AD0* default_instance_;   // 0x0000000141E0FE40
}

struct ProtoString_1413B9650;
struct Deletable_00000001411FEE30;
struct Deletable_0000000141202AD0;
struct Object_1411FF9D0;
struct Object_1412001F0;
struct Object_141200A60;
struct Object_1412012C0;
struct Object_1412018B0;
struct Object_141201E80;
struct Object_141203900;
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();   // 0x0000000141202B70
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x0000000141173F50
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x000000014126A2D0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fmessage_types_2eproto();   // 0x00000001412A63B0
extern const char g_00000001417DB960[];   // 0x00000001417DB960
void* sub_00000001411FECE0(void* pArg1, void* pArg2);   // 0x00000001411FECE0
extern void* g_00000001417DC188[];   // 0x00000001417DC188
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// file-local here: the link knew that nobody takes the address of a default instance pointer
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern char g_00000001417DC350[];   // 0x00000001417DC350
extern char g_00000001417DC2B8[];   // 0x00000001417DC2B8
extern char g_00000001417DC220[];   // 0x00000001417DC220
extern char g_00000001417DC3E8[];   // 0x00000001417DC3E8
extern char g_00000001417DC480[];   // 0x00000001417DC480
static void* g_0000000141E0F8C8;   // 0x0000000141E0F8C8
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_00000001411FEE30();   // 0x00000001411FEE30

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object1_1411FEF50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object1_1411FEF50()
    {
        pVtbl = g_00000001417DC188;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p28 = (void*)pEmpty;
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_1411FEF50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object2_1411FEF50()
    {
        pVtbl = g_00000001417DC350;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_1411FEF50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object3_1411FEF50()
    {
        pVtbl = g_00000001417DC2B8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_1411FEF50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object4_1411FEF50()
    {
        pVtbl = g_00000001417DC220;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_1411FEF50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object5_1411FEF50()
    {
        pVtbl = g_00000001417DC3E8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_1411FEF50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object6_1411FEF50()
    {
        pVtbl = g_00000001417DC480;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1411FEF50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
        if (Instance_141E0FE40::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0FE40::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1411FEF50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
        if (Instance_141E0FE40::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0FE40::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1411FEF50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8C8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_1411FEF50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8C8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_1411FEF50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
        if (Instance_141E0FE40::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0FE40::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_1411FEF50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8C8;
    }
};

// 0x00000001411FEF50
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_listener_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 207 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\whisper_listener.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 208
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fmessage_types_2eproto();
    sub_0000000140A808C0(g_00000001417DB960, 1917);
    InternalRegisterGeneratedFile("bgs/low/pb/client/whisper_listener.proto", (void (*)(void*, void*))&sub_00000001411FECE0);
    Instance_141E0FE10::default_instance_ = (Deletable_00000001411FEE30*)new Object1_1411FEF50;
    Instance_141E0FE08::default_instance_ = (Deletable_00000001411FEE30*)new Object2_1411FEF50;
    Instance_141E0FE20::default_instance_ = (Deletable_00000001411FEE30*)new Object3_1411FEF50;
    Instance_141E0FE18::default_instance_ = (Deletable_00000001411FEE30*)new Object4_1411FEF50;
    Instance_141E0FE00::default_instance_ = (Deletable_00000001411FEE30*)new Object5_1411FEF50;
    Instance_141E0FE28::default_instance_ = (Deletable_00000001411FEE30*)new Object6_1411FEF50;
    ((Links1_1411FEF50*)Instance_141E0FE10::default_instance_)->InitAsDefaultInstance();
    ((Links2_1411FEF50*)Instance_141E0FE08::default_instance_)->InitAsDefaultInstance();
    ((Links3_1411FEF50*)Instance_141E0FE20::default_instance_)->InitAsDefaultInstance();
    ((Links4_1411FEF50*)Instance_141E0FE18::default_instance_)->InitAsDefaultInstance();
    ((Links5_1411FEF50*)Instance_141E0FE00::default_instance_)->InitAsDefaultInstance();
    ((Links6_1411FEF50*)Instance_141E0FE28::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_00000001411FEE30);
}
