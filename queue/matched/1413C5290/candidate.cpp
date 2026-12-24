// The generated registration of one protobuf file: checks that the library is starting up, 
// builds the default instances and links them. Written by a generator from the disassembly.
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
// Message_1413C7F30::default_instance_, file-local here: the link knew that nobody takes its address
namespace Instance_141E106B8
{
static void* default_instance_;   // 0x0000000141E106B8
}
// Message_1413C9780::default_instance_, file-local here: the link knew that nobody takes its address
struct IProvider;
namespace Instance_141E106C0
{
static IProvider* default_instance_;   // 0x0000000141E106C0
}
// Object_1413CE500::default_instance_, file-local here: the link knew that nobody takes its address
struct IProvider;
namespace Instance_141E10670
{
static IProvider* default_instance_;   // 0x0000000141E10670
}
// Message_141E106E0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1413D0F70;
namespace Instance_141E106E0
{
static Message_1413D0F70* default_instance_;   // 0x0000000141E106E0
}

struct ProtoString_1413B9650;
struct Message_1413C50E0;
struct IProvider;
struct Message_13CB7D0;
struct D2Message1413CD780Strc;
struct Message_1413D0F70;
struct Message_1413C7F30;
struct Message_1413C87B0;
struct Message_1413C9780;
struct Constructed_1413CB7D0;
struct Constructed_1413CD780;
struct Object_1413CE500;
struct Object_1413CF4D0;
struct Object_1413CFF30;
struct Object_1413D04C0;
struct Object_1413D0EA0;
struct Message_141E106E0;
struct Message_1413C87B0
{
    void SharedCtor();   // 0x00000001413C87B0
};
struct Constructed_1413CB7D0
{
    Constructed_1413CB7D0();   // 0x00000001413CB7D0
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0xC8];
};
struct Constructed_1413CD780
{
    Constructed_1413CD780();   // 0x00000001413CD780
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x48];
};
struct Object_1413CF4D0
{
    Object_1413CF4D0();   // 0x00000001413CF4D0
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x60];
};
struct Object_1413CFF30
{
    Object_1413CFF30();   // 0x00000001413CFF30
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x50];
};
struct Object_1413D04C0
{
    Object_1413D04C0();   // 0x00000001413D04C0
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x60];
};
struct Object_1413D0EA0
{
    Object_1413D0EA0();   // 0x00000001413D0EA0
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x58];
};
void protobuf_AddDesc_rpc_external_2fheader_2eproto();   // 0x00000001413BCB00
void protobuf_AddDesc_rpc_external_2fv1_2fgame_version_2eproto();   // 0x00000001413FEA80
extern const char g_0000000141806440[];   // 0x0000000141806440
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// file-local here: the link knew that nobody takes the address of a default instance pointer
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
static Message_1413C50E0* g_0000000141E10680;   // 0x0000000141E10680
extern void* g_0000000141806860[];   // 0x0000000141806860
static Message_1413C50E0* g_0000000141E106E8;   // 0x0000000141E106E8
extern const char g_00000001418064A0[];   // 0x00000001418064A0
static Message_1413C50E0* g_0000000141E106A8;   // 0x0000000141E106A8
extern const char g_00000001418062C0[];   // 0x00000001418062C0
extern const char g_0000000141806320[];   // 0x0000000141806320
extern const char g_00000001418066E0[];   // 0x00000001418066E0
static Message_1413C50E0* g_0000000141E10698;   // 0x0000000141E10698
extern const char g_0000000141806620[];   // 0x0000000141806620
static Message_1413C50E0* g_0000000141E106D0;   // 0x0000000141E106D0
extern const char g_0000000141806740[];   // 0x0000000141806740
static Message_1413C50E0* g_0000000141E106F8;   // 0x0000000141E106F8
static IProvider* AuthSessionResponse_default_instance_;   // 0x0000000141E106B0
static IProvider* SessionUpdateRequest_default_instance_;   // 0x0000000141E10678
extern const char g_00000001418063E0[];   // 0x00000001418063E0
extern const char g_00000001418068C0[];   // 0x00000001418068C0
static IProvider* g_0000000141E106F0;   // 0x0000000141E106F0
extern const char g_0000000141806260[];   // 0x0000000141806260
static IProvider* g_0000000141E10690;   // 0x0000000141E10690
extern const char g_0000000141806800[];   // 0x0000000141806800
static IProvider* g_0000000141E106C8;   // 0x0000000141E106C8
extern const char g_0000000141806500[];   // 0x0000000141806500
static IProvider* g_0000000141E106D8;   // 0x0000000141E106D8
static IProvider* g_0000000141E10688;   // 0x0000000141E10688
static IProvider* g_0000000141E10700;   // 0x0000000141E10700
static Message_1413C50E0* g_0000000141E106A0;   // 0x0000000141E106A0
static IProvider* g_0000000141E108A0;   // 0x0000000141E108A0
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_00000001413C50E0();   // 0x00000001413C50E0
void protobuf_AddDesc_rpc_external_2fv1_2fd2r_connection_2eproto();   // 0x00000001413C5290

// A string with a 16-byte inline buffer.
struct LiteString_1413C5290
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1413C5290()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full)
    {
        *pData = 0;
    }
};

struct Object1_1413C5290
{
    const void* pVtbl;
    LiteString_1413C5290 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    void* p48;
    int n50;
    char pad54[0x4];
    Object1_1413C5290()
        : pVtbl(g_0000000141806440)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        p40 = (void*)pEmpty;
        p48 = (void*)pEmpty;
        n50 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_1413C5290
{
    const void* pVtbl;
    LiteString_1413C5290 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    int n48;
    char pad4C[0x4];
    Object2_1413C5290()
        : pVtbl(g_0000000141806860)
    {
        
        p38 = nullptr;
        p40 = nullptr;
        n48 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_1413C5290
{
    const void* pVtbl;
    LiteString_1413C5290 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    void* p48;
    void* p50;
    Object3_1413C5290()
        : pVtbl(g_00000001418064A0)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        p50 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_1413C5290
{
    const void* pVtbl;
    LiteString_1413C5290 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    void* p48;
    void* p50;
    void* p58;
    int n60;
    char pad64[0x4];
    Object4_1413C5290()
        : pVtbl(g_00000001418062C0)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        p48 = (void*)pEmpty;
        p40 = nullptr;
        p50 = nullptr;
        p58 = nullptr;
        n60 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_1413C5290
{
    const void* pVtbl;
    LiteString_1413C5290 tText08;
    char pad30[0x38];
    void* p68;
    void* p70;
    int n78;
    char pad7C[0x24];
    Object5_1413C5290()
        : pVtbl(g_0000000141806320)
    {
        
        p68 = nullptr;
        p70 = nullptr;
        n78 = 0;
        ((Message_1413C87B0*)this)->SharedCtor();
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_1413C5290
{
    const void* pVtbl;
    LiteString_1413C5290 tText08;
    unsigned aHasBits[1];
    int n34;
    int n38;
    int n3C;
    void* p40;
    Object6_1413C5290()
        : pVtbl(g_00000001418066E0)
    {
        
        n34 = 0;
        n38 = 0;
        n3C = 0;
        p40 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_1413C5290
{
    const void* pVtbl;
    LiteString_1413C5290 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    int n40;
    char pad44[0x4];
    Object7_1413C5290()
        : pVtbl(g_0000000141806620)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        n40 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_1413C5290
{
    const void* pVtbl;
    LiteString_1413C5290 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    Object8_1413C5290()
        : pVtbl(g_0000000141806740)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        p40 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object11_1413C5290
{
    const void* pVtbl;
    LiteString_1413C5290 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object11_1413C5290()
        : pVtbl(g_00000001418063E0)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object12_1413C5290
{
    const void* pVtbl;
    LiteString_1413C5290 tText08;
    unsigned aHasBits[1];
    int n34;
    int n38;
    char pad3C[0x4];
    Object12_1413C5290()
        : pVtbl(g_00000001418068C0)
    {
        
        n34 = 0;
        n38 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object13_1413C5290
{
    const void* pVtbl;
    LiteString_1413C5290 tText08;
    unsigned aHasBits[1];
    int n34;
    int n38;
    char pad3C[0x4];
    Object13_1413C5290()
        : pVtbl(g_0000000141806260)
    {
        
        n34 = 0;
        n38 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object14_1413C5290
{
    const void* pVtbl;
    LiteString_1413C5290 tText08;
    unsigned aHasBits[1];
    int n34;
    int n38;
    char pad3C[0x4];
    Object14_1413C5290()
        : pVtbl(g_0000000141806800)
    {
        
        n34 = 0;
        n38 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object15_1413C5290
{
    const void* pVtbl;
    LiteString_1413C5290 tText08;
    unsigned aHasBits[1];
    int n34;
    int n38;
    char pad3C[0x4];
    Object15_1413C5290()
        : pVtbl(g_0000000141806500)
    {
        
        n34 = 0;
        n38 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1413C5290
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E106A8 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fd2r_connection_2eproto();
        *(void**)((char*)this + 0x58) = (void*)g_0000000141E106A8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1413C5290
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141E106B8::default_instance_ == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fd2r_connection_2eproto();
        *(void**)((char*)this + 0x40) = (void*)Instance_141E106B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1413C5290
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10698 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fd2r_connection_2eproto();
        *(void**)((char*)this + 0x70) = (void*)g_0000000141E10698;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_1413C5290
{
    __forceinline void InitAsDefaultInstance()
    {
        if (AuthSessionResponse_default_instance_ == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fd2r_connection_2eproto();
        *(void**)((char*)this + 0x40) = (void*)AuthSessionResponse_default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_1413C5290
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10680 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fd2r_connection_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141E10680;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_1413C5290
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E108A0 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fgame_version_2eproto();
        *(void**)((char*)this + 0x48) = (void*)g_0000000141E108A0;
    }
};

// 0x00000001413C5290
void protobuf_AddDesc_rpc_external_2fv1_2fd2r_connection_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 53 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\d2r_connection.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 54
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_rpc_external_2fheader_2eproto();
    protobuf_AddDesc_rpc_external_2fv1_2fgame_version_2eproto();
    g_0000000141E10680 = (Message_1413C50E0*)new Object1_1413C5290;
    g_0000000141E106E8 = (Message_1413C50E0*)new Object2_1413C5290;
    g_0000000141E106A8 = (Message_1413C50E0*)new Object3_1413C5290;
    Instance_141E106B8::default_instance_ = (void*)new Object4_1413C5290;
    Instance_141E106C0::default_instance_ = (IProvider*)new Object5_1413C5290;
    g_0000000141E10698 = (Message_1413C50E0*)new Object6_1413C5290;
    g_0000000141E106D0 = (Message_1413C50E0*)new Object7_1413C5290;
    g_0000000141E106F8 = (Message_1413C50E0*)new Object8_1413C5290;
    AuthSessionResponse_default_instance_ = (IProvider*)new Constructed_1413CB7D0;
    SessionUpdateRequest_default_instance_ = (IProvider*)new Constructed_1413CD780;
    Instance_141E10670::default_instance_ = (IProvider*)new Object11_1413C5290;
    g_0000000141E106F0 = (IProvider*)new Object12_1413C5290;
    g_0000000141E10690 = (IProvider*)new Object13_1413C5290;
    g_0000000141E106C8 = (IProvider*)new Object14_1413C5290;
    g_0000000141E106D8 = (IProvider*)new Object15_1413C5290;
    g_0000000141E10688 = (IProvider*)new Object_1413CF4D0;
    g_0000000141E10700 = (IProvider*)new Object_1413CFF30;
    g_0000000141E106A0 = (Message_1413C50E0*)new Object_1413D04C0;
    Instance_141E106E0::default_instance_ = (Message_1413D0F70*)new Object_1413D0EA0;
    ((Links1_1413C5290*)Instance_141E106B8::default_instance_)->InitAsDefaultInstance();
    ((Links2_1413C5290*)Instance_141E106C0::default_instance_)->InitAsDefaultInstance();
    ((Links3_1413C5290*)AuthSessionResponse_default_instance_)->InitAsDefaultInstance();
    ((Links4_1413C5290*)SessionUpdateRequest_default_instance_)->InitAsDefaultInstance();
    ((Links5_1413C5290*)Instance_141E10670::default_instance_)->InitAsDefaultInstance();
    ((Links6_1413C5290*)Instance_141E106E0::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_00000001413C50E0);
}
