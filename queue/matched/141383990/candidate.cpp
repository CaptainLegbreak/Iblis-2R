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
// Message_141386310::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_00000001413838D0;
namespace Instance_141D21790
{
static Deletable_00000001413838D0* default_instance_;   // 0x0000000141D21790
}

struct Deletable_00000001413838D0;
struct Message_1413858D0;
struct D2Message141415760Strc;
struct ProtoString_14132B2C0;
struct Constructed_1413858D0;
struct Message_141386310;
struct Constructed_141386940;
struct Constructed_1413858D0
{
    Constructed_1413858D0();   // 0x00000001413858D0
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x68];
};
struct Constructed_141386940
{
    Constructed_141386940();   // 0x0000000141386940
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x48];
};
void protobuf_AddDesc_rpc_external_2fheader_2eproto();   // 0x000000014132E770
extern const char g_000000014171FA08[];   // 0x000000014171FA08
// file-local here: the link knew that nobody takes the address of a default instance pointer
static Deletable_00000001413838D0* g_0000000141D21788;   // 0x0000000141D21788
extern void* g_000000014171F948[];   // 0x000000014171F948
static Deletable_00000001413838D0* g_0000000141D21778;   // 0x0000000141D21778
extern const char g_000000014171F888[];   // 0x000000014171F888
static Deletable_00000001413838D0* g_0000000141D21770;   // 0x0000000141D21770
static Deletable_00000001413838D0* g_0000000141D21760;   // 0x0000000141D21760
extern const char g_000000014171F828[];   // 0x000000014171F828
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
static Deletable_00000001413838D0* g_0000000141D21768;   // 0x0000000141D21768
extern const char g_000000014171F8E8[];   // 0x000000014171F8E8
static Deletable_00000001413838D0* g_0000000141D21780;   // 0x0000000141D21780
extern const char g_000000014171F7C8[];   // 0x000000014171F7C8
static Deletable_00000001413838D0* g_0000000141D21758;   // 0x0000000141D21758
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_00000001413838D0();   // 0x00000001413838D0
void protobuf_AddDesc_rpc_external_2fv1_2fgame_proxy_2eproto();   // 0x0000000141383990

// A string with a 16-byte inline buffer.
struct LiteString_141383990
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_141383990()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full)
    {
        *pData = 0;
    }
};

struct Object1_141383990
{
    const void* pVtbl;
    LiteString_141383990 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    void* p48;
    Object1_141383990()
        : pVtbl(g_000000014171FA08)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_141383990
{
    const void* pVtbl;
    LiteString_141383990 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    void* p40;
    void* p48;
    Object2_141383990()
        : pVtbl(g_000000014171F948)
    {
        
        nCachedSize = 0;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_141383990
{
    const void* pVtbl;
    LiteString_141383990 tText08;
    unsigned aHasBits[1];
    int n34;
    int n38;
    int n3C;
    int n40;
    int n44;
    bool n48;
    char pad49[0x3];
    int n4C;
    int n50;
    char pad54[0x4];
    Object3_141383990()
        : pVtbl(g_000000014171F888)
    {
        
        n34 = 0;
        n38 = 0;
        n3C = 0;
        n40 = 0;
        n44 = 0;
        n48 = 0;
        n4C = 0;
        n50 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_141383990
{
    const void* pVtbl;
    LiteString_141383990 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object6_141383990()
        : pVtbl(g_000000014171F828)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_141383990
{
    const void* pVtbl;
    LiteString_141383990 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object7_141383990()
        : pVtbl(g_000000014171F8E8)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_141383990
{
    const void* pVtbl;
    LiteString_141383990 tText08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p38;
    Object8_141383990()
        : pVtbl(g_000000014171F7C8)
    {
        
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        p38 = (void*)pEmpty;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_141383990
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D21770 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fgame_proxy_2eproto();
        *(void**)((char*)this + 0x60) = (void*)g_0000000141D21770;
    }
};

// 0x0000000141383990
void protobuf_AddDesc_rpc_external_2fv1_2fgame_proxy_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 42 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\game_proxy.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 43
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_rpc_external_2fheader_2eproto();
    g_0000000141D21788 = (Deletable_00000001413838D0*)new Object1_141383990;
    g_0000000141D21778 = (Deletable_00000001413838D0*)new Object2_141383990;
    g_0000000141D21770 = (Deletable_00000001413838D0*)new Object3_141383990;
    Instance_141D21790::default_instance_ = (Deletable_00000001413838D0*)new Constructed_1413858D0;
    g_0000000141D21760 = (Deletable_00000001413838D0*)new Constructed_141386940;
    g_0000000141D21768 = (Deletable_00000001413838D0*)new Object6_141383990;
    g_0000000141D21780 = (Deletable_00000001413838D0*)new Object7_141383990;
    g_0000000141D21758 = (Deletable_00000001413838D0*)new Object8_141383990;
    ((Links1_141383990*)Instance_141D21790::default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570(&sub_00000001413838D0);
}
