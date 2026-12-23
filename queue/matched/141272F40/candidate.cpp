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
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
void sub_0000000140A6BF50();   // 0x0000000140A6BF50

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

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
        sub_000000014005F130((String_140035890*)((void*)&message_), (const char*)((void*)szText), (__int64)(N - 1));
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

#include <cstddef>
#include <cstring>

struct ProtoString_1413B9650;
#define GOOGLE_CHECK(EXPRESSION) \
    (EXPRESSION) ? (void)0 : LogFinisher_ProtoMerge() = LogMessage_ProtoMerge(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

// Whether the protobuf library has started, and whether its start-up has finished.
extern bool g_0000000141DEAADA;   // 0x0000000141DEAADA
extern bool g_0000000141DEAADB;   // 0x0000000141DEAADB
namespace google { namespace protobuf { namespace internal {
inline bool IsStartupProtobufLibraryStarted() { return g_0000000141DEAADA; }
inline bool IsStartupProtobufLibraryComplete() { return g_0000000141DEAADB; }
} } }

void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fcontent_handle_types_2eproto();   // 0x0000000141226AF0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x000000014126A2D0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsemantic_version_2eproto();   // 0x0000000141208C40
void* sub_0000000141272AA0(void* p1, void* p2);   // 0x0000000141272AA0
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
// file-local: the link knew that no pointer reaches it
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct Object1_141272F40
{
    virtual void* sub_0000000141273770(unsigned int nFlags);   // 0x0000000141273770
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object1_141272F40()
    {
        p08 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p18 = g_0000000141DEAF58;
        p20 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object2_141272F40
{
    virtual void* sub_0000000141274030(unsigned int nFlags);   // 0x0000000141274030
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    bool b28;                                // 0x28
    char unk0x29[3];
    int n2C;                                // 0x2C
    void* p30;                                // 0x30

    Object2_141272F40()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        b28 = 1;
        n2C = 0;
        p30 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object3_141272F40
{
    virtual void* sub_0000000141274E40(unsigned int nFlags);   // 0x0000000141274E40
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    char unk0x2c[4];

    Object3_141272F40()
    {
        p08 = 0;
        p18 = 0;
        n20 = 0;
        n24 = 0;
        n28 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object_141275290
{
    char aData[0x60];

    Object_141275290();   // 0x0000000141275290
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object4_141272F40
{
    virtual void* sub_00000001412765B0(unsigned int nFlags);   // 0x00000001412765B0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C

    Object4_141272F40()
    {
        p08 = 0;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object5_141272F40
{
    virtual void* sub_0000000141276A90(unsigned int nFlags);   // 0x0000000141276A90
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    char unk0x28[8];
    void* p30;                                // 0x30
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    char unk0x44[4];
    void* p48;                                // 0x48
    int n50;                                // 0x50
    int n54;                                // 0x54
    int n58;                                // 0x58
    char unk0x5c[4];
    void* p60;                                // 0x60
    int n68;                                // 0x68
    int n6C;                                // 0x6C
    int n70;                                // 0x70
    char unk0x74[4];

    Object5_141272F40()
    {
        p08 = 0;
        p18 = 0;
        n20 = 0;
        n24 = 0;
        p30 = 0;
        n38 = 0;
        n3C = 0;
        n40 = 0;
        p48 = 0;
        n50 = 0;
        n54 = 0;
        n58 = 0;
        p60 = 0;
        n68 = 0;
        n6C = 0;
        n70 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object6_141272F40
{
    virtual void* sub_00000001412775D0(unsigned int nFlags);   // 0x00000001412775D0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    char unk0x28[8];

    Object6_141272F40()
    {
        p08 = 0;
        p18 = 0;
        n20 = 0;
        n24 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object7_141272F40
{
    virtual void* sub_0000000141277BC0(unsigned int nFlags);   // 0x0000000141277BC0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    bool b38;                                // 0x38
    char unk0x39[7];

    Object7_141272F40()
    {
        p08 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p20 = g_0000000141DEAF58;
        p30 = g_0000000141DEAF58;
        p18 = 0;
        b38 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object8_141272F40
{
    virtual void* sub_00000001412786E0(unsigned int nFlags);   // 0x00000001412786E0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object8_141272F40()
    {
        p08 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p20 = g_0000000141DEAF58;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object9_141272F40
{
    virtual void* sub_0000000141278D20(unsigned int nFlags);   // 0x0000000141278D20
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    char unk0x1c[4];

    Object9_141272F40()
    {
        p08 = 0;
        nCachedSize = 0;
        n18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object10_141272F40
{
    virtual void* sub_0000000141279060(unsigned int nFlags);   // 0x0000000141279060
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    char unk0x24[4];

    Object10_141272F40()
    {
        p08 = 0;
        sub_0000000140713320();
        nCachedSize = 0;
        p18 = g_0000000141DEAF58;
        n20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object11_141272F40
{
    virtual void* sub_0000000141279360(unsigned int nFlags);   // 0x0000000141279360
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14

    Object11_141272F40()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
void sub_0000000141272D20();   // 0x0000000141272D20

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001417EA830[];   // 0x00000001417EA830
static void* default_instance_;   // 0x0000000141E102B8
static struct Owner_141274DA0* g_0000000141E10298;   // 0x0000000141E10298
// iblis: differs the unit has several default instances
static void* g_0000000141E10280;   // 0x0000000141E10280
static struct Parent_1412764C0* g_0000000141E10278;   // 0x0000000141E10278
// iblis: differs the unit has several default instances
static void* g_0000000141E102D0;   // 0x0000000141E102D0
static void* g_0000000141E102A8;   // 0x0000000141E102A8
static void* g_0000000141E102A0;   // 0x0000000141E102A0
static struct Defaults_141278670* g_0000000141E10290;   // 0x0000000141E10290
// iblis: differs the unit has several default instances
static void* g_0000000141E102C8;   // 0x0000000141E102C8
static void* g_0000000141E10288;   // 0x0000000141E10288
static void* g_0000000141E102B0;   // 0x0000000141E102B0
static void* g_0000000141E102C0;   // 0x0000000141E102C0
static void* g_0000000141DDCE70;   // 0x0000000141E0FE58
static struct Deletable_000000014126A160* g_0000000141E10248;   // 0x0000000141E10248
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();   // 0x0000000141272F40

// Points the default instance at the default instances of its message fields.
struct Links1_141272F40
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141DDCE70 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsemantic_version_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141DDCE70;
        if (g_0000000141DDCE70 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsemantic_version_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141DDCE70;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_141272F40
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10248 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E10248;
        if (g_0000000141E102A8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E102A8;
        if (default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        *(void**)((char*)this + 0x30) = (void*)default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_141272F40
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10248 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E10248;
        if (g_0000000141E10248 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E10248;
        if (g_0000000141E102A0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E102A0;
        if (g_0000000141E10280 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141E10280;
        if (g_0000000141E10280 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        *(void**)((char*)this + 0x48) = (void*)g_0000000141E10280;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_141272F40
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10248 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E10248;
    }
};
extern bool g_0000000141F71A8F;   // 0x0000000141F71A8F

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x0000000141272F40
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto()
{
    if (g_0000000141F71A8F)
        return;
    g_0000000141F71A8F = true;
#line 355 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\connection_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 356
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fcontent_handle_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsemantic_version_2eproto();
    sub_0000000140A808C0(g_00000001417EA830, 2822);
    InternalRegisterGeneratedFile("bgs/low/pb/client/connection_service.proto", (void (*)(void*, void*))&sub_0000000141272AA0);
    default_instance_ = (void*)new Object1_141272F40;
    g_0000000141E10298 = (Owner_141274DA0*)new Object2_141272F40;
    g_0000000141E10280 = (void*)new Object3_141272F40;
    g_0000000141E10278 = (Parent_1412764C0*)new Object_141275290;
    g_0000000141E102D0 = (void*)new Object4_141272F40;
    g_0000000141E102A8 = (void*)new Object5_141272F40;
    g_0000000141E102A0 = (void*)new Object6_141272F40;
    g_0000000141E10290 = (Defaults_141278670*)new Object7_141272F40;
    g_0000000141E102C8 = (void*)new Object8_141272F40;
    g_0000000141E10288 = (void*)new Object9_141272F40;
    g_0000000141E102B0 = (void*)new Object10_141272F40;
    g_0000000141E102C0 = (void*)new Object11_141272F40;
    ((Links1_141272F40*)default_instance_)->InitAsDefaultInstance();
    ((Links2_141272F40*)g_0000000141E10298)->InitAsDefaultInstance();
    ((Links3_141272F40*)g_0000000141E10278)->InitAsDefaultInstance();
    ((Links4_141272F40*)g_0000000141E10290)->InitAsDefaultInstance();
    sub_0000000140A6C280((void (*)())&sub_0000000141272D20);
}
