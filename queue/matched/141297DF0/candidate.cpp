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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fchannel_id_2eproto();   // 0x00000001412708C0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();   // 0x0000000141197300
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();   // 0x00000001411C52E0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x0000000141173F50
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();   // 0x00000001412A44F0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x000000014126A2D0
void* sub_0000000141297A00(void* pArg1, void* pArg2);   // 0x0000000141297A00
#ifndef EXTENSIONS_DEFINED
#define EXTENSIONS_DEFINED
// google::protobuf::internal::ExtensionSet: an empty tree whose links point at itself.
struct ExtensionSet_ProtoMerge
{
    void* pRoot;                            // 0x00
    void* pFirst;                           // 0x08
    void* pLast;                            // 0x10
    bool bRed;                              // 0x18
    char unk0x19[7];
    void* nSize;                            // 0x20

    __forceinline ExtensionSet_ProtoMerge()
    {
        pRoot = nullptr;
        pFirst = this;
        pLast = this;
        bRed = false;
        nSize = nullptr;
    }
};
#endif
// file-local: the link knew that no pointer reaches it
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct Object1_141297DF0
{
    virtual void* sub_0000000141298550(unsigned int nFlags);   // 0x0000000141298550
    ExtensionSet_ProtoMerge tExtensions;                // 0x08
    void* p30;                                // 0x30
    unsigned int nHasBits;                           // 0x38
    int nCachedSize;                        // 0x3C
    void* p40;                                // 0x40
    int n48;                                // 0x48
    int n4C;                                // 0x4C
    int n50;                                // 0x50
    char unk0x54[4];

    Object1_141297DF0()
    {
        p30 = 0;
        p40 = 0;
        n48 = 0;
        n4C = 0;
        n50 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object_141298B90
{
    char aData[0x48];

    Object_141298B90();   // 0x0000000141298B90
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object2_141297DF0
{
    virtual void* sub_0000000141299C10(unsigned int nFlags);   // 0x0000000141299C10
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    char unk0x2c[4];

    Object2_141297DF0()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = 0;
        n28 = 0;
        p20 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object3_141297DF0
{
    virtual void* sub_000000014129A5A0(unsigned int nFlags);   // 0x000000014129A5A0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char unk0x34[4];

    Object3_141297DF0()
    {
        p08 = 0;
        p20 = 0;
        n28 = 0;
        n2C = 0;
        n30 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140035890
{
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
    char aData[0x28];

    __forceinline String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object_14129B240
{
    char aData[0x98];

    Object_14129B240();   // 0x000000014129B240
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct Object5_141297DF0
{
    virtual void* sub_000000014129C7C0(unsigned int nFlags);   // 0x000000014129C7C0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object5_141297DF0()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = pEmpty;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object6_141297DF0
{
    virtual void* sub_000000014129CCC0(unsigned int nFlags);   // 0x000000014129CCC0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    char unk0x2c[4];
    void* p30;                                // 0x30
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    char unk0x40[8];
    void* p48;                                // 0x48
    void* p50;                                // 0x50

    Object6_141297DF0()
    {
        p08 = 0;
        p18 = 0;
        n20 = 0;
        n24 = 0;
        n28 = 0;
        p30 = 0;
        n38 = 0;
        n3C = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p48 = 0;
        p50 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object7_141297DF0
{
    virtual void* sub_000000014129D810(unsigned int nFlags);   // 0x000000014129D810
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object7_141297DF0()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = 0;
        p20 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object8_141297DF0
{
    virtual void* sub_000000014129E150(unsigned int nFlags);   // 0x000000014129E150
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object8_141297DF0()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = 0;
        p20 = 0;
        p28 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
void sub_0000000141297BE0();   // 0x0000000141297BE0

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001417EF590[];   // 0x00000001417EF590
static void* default_instance_;   // 0x0000000141E10428
static struct Owner_141299BA0* g_0000000141E10418;   // 0x0000000141E10418
// iblis: differs the unit has several default instances
static struct Object_14129A500* g_0000000141E10438;   // 0x0000000141E10438
// iblis: differs the unit has several default instances
static void* g_0000000141E10440;   // 0x0000000141E10440
// iblis: differs the unit has several default instances
static struct ProtoString_1413B9650* g_0000000141E10408;   // 0x0000000141E10408
static void* g_141E10420;   // 0x0000000141E10420
static void* MemberAccountInfo_default_instance_;   // 0x0000000141E10410
static struct IProvider* g_0000000141E10430;   // 0x0000000141E10430
// iblis: differs the unit has several default instances
static struct Message14129E0B0* g_0000000141E10400;   // 0x0000000141E10400
// iblis: differs the unit has several default instances
static struct Message14129E920* g_0000000141E10448;   // 0x0000000141E10448
// iblis: differs the unit has several default instances
static struct Deletable_0000000141197260* g_0000000141E0F980;   // 0x0000000141E0F980
static struct Deletable_00000001411C5270* g_0000000141E0FB80;   // 0x0000000141E0FB80
static struct Deletable_00000001411C5270* g_0000000141E0FB78;   // 0x0000000141E0FB78
// iblis: differs the unit has several default instances
static void* g_0000000141E0F8C8;   // 0x0000000141E0F8C8
static void* g_0000000141E0F8E0;   // 0x0000000141E0F8E0
static struct Deletable_000000014126A160* g_0000000141E10248;   // 0x0000000141E10248
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto();   // 0x0000000141297DF0

// Points the default instance at the default instances of its message fields.
struct Links1_141297DF0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F980 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141E0F980;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_141297DF0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
        if (g_141E10420 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_141E10420;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_141297DF0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10438 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E10438;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_141297DF0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (MemberAccountInfo_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x50) = (void*)MemberAccountInfo_default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_141297DF0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB78 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB78;
        if (g_0000000141E10430 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E10430;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_141297DF0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E10248 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E10248;
    }
};
extern bool g_0000000141F71AD5;   // 0x0000000141F71AD5

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x0000000141297DF0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto()
{
    if (g_0000000141F71AD5)
        return;
    g_0000000141F71AD5 = true;
#line 291 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\channel_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 292
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fchannel_id_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A808C0(g_00000001417EF590, 1889);
    InternalRegisterGeneratedFile("bgs/low/pb/client/channel_types.proto", (void (*)(void*, void*))&sub_0000000141297A00);
    default_instance_ = (void*)new Object1_141297DF0;
    g_0000000141E10418 = (Owner_141299BA0*)new Object_141298B90;
    g_0000000141E10438 = (Object_14129A500*)new Object2_141297DF0;
    g_0000000141E10440 = (void*)new Object3_141297DF0;
    g_0000000141E10408 = (ProtoString_1413B9650*)new String_140035890("default", 7);
    g_141E10420 = (void*)new Object_14129B240;
    MemberAccountInfo_default_instance_ = (void*)new Object5_141297DF0;
    g_0000000141E10430 = (IProvider*)new Object6_141297DF0;
    g_0000000141E10400 = (Message14129E0B0*)new Object7_141297DF0;
    g_0000000141E10448 = (Message14129E920*)new Object8_141297DF0;
    ((Links1_141297DF0*)g_0000000141E10418)->InitAsDefaultInstance();
    ((Links2_141297DF0*)g_0000000141E10438)->InitAsDefaultInstance();
    ((Links3_141297DF0*)g_0000000141E10440)->InitAsDefaultInstance();
    ((Links4_141297DF0*)g_0000000141E10430)->InitAsDefaultInstance();
    ((Links5_141297DF0*)g_0000000141E10400)->InitAsDefaultInstance();
    ((Links6_141297DF0*)g_0000000141E10448)->InitAsDefaultInstance();
    sub_0000000140A6C280((void (*)())&sub_0000000141297BE0);
}
