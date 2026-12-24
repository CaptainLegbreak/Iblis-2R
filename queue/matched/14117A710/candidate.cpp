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
// Object_14117B190::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_000000014117A5F0;
namespace Instance_141D20C00
{
static Deletable_000000014117A5F0* default_instance_;   // 0x0000000141D20C00
}
// Object_14117B9B0::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_000000014117A5F0;
namespace Instance_141D20BF0
{
static Deletable_000000014117A5F0* default_instance_;   // 0x0000000141D20BF0
}
// Object_14117C220::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_000000014117A5F0;
namespace Instance_141D20BD8
{
static Deletable_000000014117A5F0* default_instance_;   // 0x0000000141D20BD8
}
// Object_14117CA80::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_000000014117A5F0;
namespace Instance_141D20BE0
{
static Deletable_000000014117A5F0* default_instance_;   // 0x0000000141D20BE0
}
// Object_14117D070::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_000000014117A5F0;
namespace Instance_141D20BF8
{
static Deletable_000000014117A5F0* default_instance_;   // 0x0000000141D20BF8
}
// Object_14117D640::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_000000014117A5F0;
namespace Instance_141D20BE8
{
static Deletable_000000014117A5F0* default_instance_;   // 0x0000000141D20BE8
}
// Object_14117F0C0::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_000000014117E290;
namespace Instance_141D20C18
{
static Deletable_000000014117E290* default_instance_;   // 0x0000000141D20C18
}

struct ProtoString_14132B2C0;
struct Deletable_000000014117A5F0;
struct Deletable_000000014117E290;
struct Object_14117B190;
struct Object_14117B9B0;
struct Object_14117C220;
struct Object_14117CA80;
struct Object_14117D070;
struct Object_14117D640;
struct Object_14117F0C0;
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();   // 0x000000014117E330
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x00000001410EFAA0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x00000001411E5930
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fmessage_types_2eproto();   // 0x0000000141221860
extern const char g_00000001416EE360[];   // 0x00000001416EE360
void* sub_000000014117A4A0(void* pArg1, void* pArg2);   // 0x000000014117A4A0
extern void* g_00000001416EECB8[];   // 0x00000001416EECB8
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// file-local here: the link knew that nobody takes the address of a default instance pointer
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern char g_00000001416EEDE8[];   // 0x00000001416EEDE8
extern char g_00000001416EEB88[];   // 0x00000001416EEB88
extern char g_00000001416EEC20[];   // 0x00000001416EEC20
extern char g_00000001416EEE80[];   // 0x00000001416EEE80
extern char g_00000001416EED50[];   // 0x00000001416EED50
static void* g_0000000141D206D8;   // 0x0000000141D206D8
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_000000014117A5F0();   // 0x000000014117A5F0

void sub_0000000140A06B30(const void* pEncoded, int nSize);   // 0x0000000140A06B30
void* sub_00000001409F0070();   // 0x00000001409F0070
void sub_00000001409F0110(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x00000001409F0110
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_00000001409F0070();
    sub_00000001409F0110(pFactory, szFile, pfnRegister);
}


struct Object1_14117A710
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object1_14117A710()
    {
        pVtbl = g_00000001416EECB8;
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

struct Object2_14117A710
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object2_14117A710()
    {
        pVtbl = g_00000001416EEDE8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_14117A710
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object3_14117A710()
    {
        pVtbl = g_00000001416EEB88;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_14117A710
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object4_14117A710()
    {
        pVtbl = g_00000001416EEC20;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_14117A710
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object5_14117A710()
    {
        pVtbl = g_00000001416EEE80;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_14117A710
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object6_14117A710()
    {
        pVtbl = g_00000001416EED50;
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
struct Links1_14117A710
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206D8;
        if (Instance_141D20C18::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D20C18::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_14117A710
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206D8;
        if (Instance_141D20C18::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D20C18::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_14117A710
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206D8;
        if (g_0000000141D206D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206D8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_14117A710
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206D8;
        if (g_0000000141D206D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206D8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_14117A710
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206D8;
        if (Instance_141D20C18::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D20C18::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_14117A710
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206D8;
        if (g_0000000141D206D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206D8;
    }
};

// 0x000000014117A710
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_listener_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 207 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\whisper_listener.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 208
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fmessage_types_2eproto();
    sub_0000000140A06B30(g_00000001416EE360, 1917);
    InternalRegisterGeneratedFile("bgs/low/pb/client/whisper_listener.proto", (void (*)(void*, void*))&sub_000000014117A4A0);
    Instance_141D20C00::default_instance_ = (Deletable_000000014117A5F0*)new Object1_14117A710;
    Instance_141D20BF0::default_instance_ = (Deletable_000000014117A5F0*)new Object2_14117A710;
    Instance_141D20BD8::default_instance_ = (Deletable_000000014117A5F0*)new Object3_14117A710;
    Instance_141D20BE0::default_instance_ = (Deletable_000000014117A5F0*)new Object4_14117A710;
    Instance_141D20BF8::default_instance_ = (Deletable_000000014117A5F0*)new Object5_14117A710;
    Instance_141D20BE8::default_instance_ = (Deletable_000000014117A5F0*)new Object6_14117A710;
    ((Links1_14117A710*)Instance_141D20C00::default_instance_)->InitAsDefaultInstance();
    ((Links2_14117A710*)Instance_141D20BF0::default_instance_)->InitAsDefaultInstance();
    ((Links3_14117A710*)Instance_141D20BD8::default_instance_)->InitAsDefaultInstance();
    ((Links4_14117A710*)Instance_141D20BE0::default_instance_)->InitAsDefaultInstance();
    ((Links5_14117A710*)Instance_141D20BF8::default_instance_)->InitAsDefaultInstance();
    ((Links6_14117A710*)Instance_141D20BE8::default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570(&sub_000000014117A5F0);
}
