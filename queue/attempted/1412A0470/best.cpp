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
void sub_000000014005F130(void* pOwner, void* pData, __int64 nCount);   // 0x000000014005F130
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
        sub_000000014005F130((void*)&message_, (void*)szText, (__int64)(N - 1));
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
// Object_1412A18B0::default_instance_, file-local here: the link knew that nobody takes its address
struct Msg_00000001412A2150;
namespace Instance_141E10460
{
static Msg_00000001412A2150* default_instance_;   // 0x0000000141E10460
}
// Message_1411C2890::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E10468
{
static Message* default_instance_;   // 0x0000000141E10468
}
// Object_1412A3050::default_instance_, file-local here: the link knew that nobody takes its address
struct Defaults_1412A38D0;
namespace Instance_141E10450
{
static Defaults_1412A38D0* default_instance_;   // 0x0000000141E10450
}

struct ProtoString_1413B9650;
struct Msg_00000001412A2150;
struct Message;
struct Defaults_1412A38D0;
struct Object_1412A18B0;
struct Message_1411C2890;
struct Object_1412A3050;
void sub_0000000141173F50();   // 0x0000000141173F50
extern const char g_00000001417F0630[];   // 0x00000001417F0630
void* sub_00000001412A01D0(void* pArg1, void* pArg2);   // 0x00000001412A01D0
extern void* g_00000001417F0ED0[];   // 0x00000001417F0ED0
// file-local here: the link knew that nobody takes the address of a default instance pointer
static void* g_141E10470;   // 0x0000000141E10470
extern const char g_00000001417F0D68[];   // 0x00000001417F0D68
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_00000001417F1000[];   // 0x00000001417F1000
extern const char g_00000001417F0F68[];   // 0x00000001417F0F68
extern const char g_00000001417F0E00[];   // 0x00000001417F0E00
static void* g_141E10458;   // 0x0000000141E10458
extern const char g_00000001417F0CD0[];   // 0x00000001417F0CD0
static void* g_141E10478;   // 0x0000000141E10478
static void* g_0000000141F67C98;   // 0x0000000141F67C98
static void* g_0000000141E0F8E0;   // 0x0000000141E0F8E0
static void* g_0000000141E0F888;   // 0x0000000141E0F888
static void* g_0000000141E0F878;   // 0x0000000141E0F878
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_00000001412A0320();   // 0x00000001412A0320
void protobuf_AddDesc_1412A0470();   // 0x00000001412A0470

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object1_1412A0470
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    short n18;
    char pad1A[0x6];
    Object1_1412A0470()
    {
        pVtbl = g_00000001417F0ED0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n18 = 257;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_1412A0470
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
    bool n44;
    char pad45[0x3];
    void* p48;
    void* p50;
    void* p58;
    Object2_1412A0470()
    {
        pVtbl = g_00000001417F0D68;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p58 = (void*)pEmpty;
        p18 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        n40 = 0;
        p38 = nullptr;
        p48 = nullptr;
        p50 = nullptr;
        n44 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_1412A0470
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object3_1412A0470()
    {
        pVtbl = g_00000001417F1000;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p18 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_1412A0470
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
    Object4_1412A0470()
    {
        pVtbl = g_00000001417F0F68;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = nullptr;
        p18 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        n38 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_1412A0470
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object5_1412A0470()
    {
        pVtbl = g_00000001417F0E00;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        p20 = (void*)pEmpty;
        n28 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_1412A0470
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    char pad18[0x8];
    int n20;
    char pad24[0x4];
    Object6_1412A0470()
    {
        pVtbl = g_00000001417F0CD0;
        p08 = nullptr;
        sub_0000000140713320();
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_1412A0470
{
    char a00[16];
    unsigned aHasBits[1];
    int nCachedSize;
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1412A0470
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F888 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141E0F888;
        if (g_0000000141E0F878 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x48) = (void*)g_0000000141E0F878;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1412A0470
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1412A0470
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_141E10458 == nullptr)
            protobuf_AddDesc_1412A0470();
        *(void**)((char*)this + 0x18) = (void*)g_141E10458;
        if (g_141E10478 == nullptr)
            protobuf_AddDesc_1412A0470();
        *(void**)((char*)this + 0x30) = (void*)g_141E10478;
        if (g_0000000141E0F8E0 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)g_0000000141F67C98 + 0x0) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_1412A0470
{
    __forceinline void InitAsDefaultInstance()
    {
        *(void**)((char*)this + 0x10) = (void*)g_0000000141DEAF58;
        *(int*)((char*)g_0000000141F67C98 + 0x8) = 0;
    }
};

// 0x00000001412A0470
void protobuf_AddDesc_1412A0470()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 237 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\session_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 238
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    sub_0000000141173F50();
    sub_0000000140A808C0(g_00000001417F0630, 1653);
    InternalRegisterGeneratedFile("bgs/low/pb/client/session_types.proto", (void (*)(void*, void*))&sub_00000001412A01D0);
    g_141E10470 = (void*)new Object1_1412A0470;
    Instance_141E10460::default_instance_ = (Msg_00000001412A2150*)new Object2_1412A0470;
    Instance_141E10468::default_instance_ = (Message*)new Object3_1412A0470;
    Instance_141E10450::default_instance_ = (Defaults_1412A38D0*)new Object4_1412A0470;
    g_141E10458 = (void*)new Object5_1412A0470;
    g_141E10478 = (void*)new Object6_1412A0470;
    g_0000000141F67C98 = (void*)new Object7_1412A0470();
    ((Links1_1412A0470*)Instance_141E10460::default_instance_)->InitAsDefaultInstance();
    ((Links2_1412A0470*)Instance_141E10468::default_instance_)->InitAsDefaultInstance();
    ((Links3_1412A0470*)Instance_141E10450::default_instance_)->InitAsDefaultInstance();
    ((Links4_1412A0470*)g_0000000141F67C98)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_00000001412A0320);
}
