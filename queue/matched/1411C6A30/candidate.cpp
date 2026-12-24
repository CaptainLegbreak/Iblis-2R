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
// Message_1411ACCC0::default_instance_, file-local here: the link knew that nobody takes its address
struct Default_1411ACBE0;
namespace Instance_141E0FB88
{
static Default_1411ACBE0* default_instance_;   // 0x0000000141E0FB88
}

struct ProtoString_1413B9650;
struct Default_1411ACBE0;
struct Plain_1411C6960;
struct Message_1411ACCC0;
extern const char g_00000001417D2FC0[];   // 0x00000001417D2FC0
void* sub_00000001411C68B0(void* p1, void* p2);   // 0x00000001411C68B0
extern void* g_00000001417D31F8[];   // 0x00000001417D31F8
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// file-local here: the link knew that nobody takes the address of a default instance pointer
static Default_1411ACBE0* g_0000000141E0FB90;   // 0x0000000141E0FB90
static Plain_1411C6960* g_0000000141F66990;   // 0x0000000141F66990
extern const char g_00000001417D3290[];   // 0x00000001417D3290
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417D3328[];   // 0x00000001417D3328
static Default_1411ACBE0* g_0000000141E0FB98;   // 0x0000000141E0FB98
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_00000001411C6960();   // 0x00000001411C6960
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fattribute_types_2eproto();   // 0x00000001411C6A30

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object1_1411C6A30
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    char pad18[0x8];
    int n20;
    char pad24[0x4];
    Object1_1411C6A30()
    {
        pVtbl = (const char*)g_00000001417D31F8;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_1411C6A30
{
    char a00[16];
    char a10[16];
    char a20[16];
    Object2_1411C6A30()
    {
        memset(a00, 0, sizeof(a00));
        memset(a10, 0, sizeof(a10));
        memset(a20, 0, sizeof(a20));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_1411C6A30
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object3_1411C6A30()
    {
        pVtbl = g_00000001417D3290;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_1411C6A30
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    int n30;
    char pad34[0x4];
    Object4_1411C6A30()
    {
        pVtbl = g_00000001417D3328;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n30 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1411C6A30
{
    __forceinline void InitAsDefaultInstance()
    {
        *(void**)((char*)this + 0x18) = (void*)g_0000000141DEAF58;
        *(void**)((char*)this + 0x20) = (void*)g_0000000141DEAF58;
        *(bool*)((char*)g_0000000141F66990 + 0x0) = 0;
        *(void**)((char*)g_0000000141F66990 + 0x8) = nullptr;
        *(void**)((char*)g_0000000141F66990 + 0x10) = nullptr;
        *(void**)((char*)g_0000000141F66990 + 0x28) = nullptr;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1411C6A30
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB90 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fattribute_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0FB90;
    }
};

// 0x00000001411C6A30
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fattribute_types_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 151 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\attribute_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 152
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    sub_0000000140A808C0(g_00000001417D2FC0, 505);
    InternalRegisterGeneratedFile("bgs/low/pb/client/api/client/v2/attribute_types.proto", (void (*)(void*, void*))&sub_00000001411C68B0);
    g_0000000141E0FB90 = (Default_1411ACBE0*)new Object1_1411C6A30;
    g_0000000141F66990 = (Plain_1411C6960*)new Object2_1411C6A30;
    Instance_141E0FB88::default_instance_ = (Default_1411ACBE0*)new Object3_1411C6A30;
    g_0000000141E0FB98 = (Default_1411ACBE0*)new Object4_1411C6A30;
    ((Links1_1411C6A30*)g_0000000141F66990)->InitAsDefaultInstance();
    ((Links2_1411C6A30*)Instance_141E0FB88::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_00000001411C6960);
}
