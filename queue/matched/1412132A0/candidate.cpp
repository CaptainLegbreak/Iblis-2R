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
void sub_00000001409F2240();   // 0x00000001409F2240

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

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

#include <cstddef>
#include <cstring>

struct ProtoString_14132B2C0;
#define GOOGLE_CHECK(EXPRESSION) \
    (EXPRESSION) ? (void)0 : LogFinisher_ProtoMerge() = LogMessage_ProtoMerge(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

// Whether the protobuf library has started, and whether its start-up has finished.
extern bool g_0000000141CFAF16;   // 0x0000000141CFAF16
extern bool g_0000000141CFAF15;   // 0x0000000141CFAF15
namespace google { namespace protobuf { namespace internal {
inline bool IsStartupProtobufLibraryStarted() { return g_0000000141CFAF16; }
inline bool IsStartupProtobufLibraryComplete() { return g_0000000141CFAF15; }
} } }

void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_0000000140A06B30(const void* pEncoded, int nSize);   // 0x0000000140A06B30
void* sub_00000001409F0070();   // 0x00000001409F0070
void sub_00000001409F0110(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x00000001409F0110
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_00000001409F0070();
    sub_00000001409F0110(pFactory, szFile, pfnRegister);
}
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fchannel_id_2eproto();   // 0x00000001411EBF20
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();   // 0x0000000141112C40
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();   // 0x0000000141140B80
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x00000001410EFAA0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();   // 0x000000014121F9A0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x00000001411E5930
void* sub_0000000141212EB0(void* pArg1, void* pArg2);   // 0x0000000141212EB0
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
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct Object1_1412132A0
{
    virtual void* sub_0000000141213A00(unsigned int nFlags);   // 0x0000000141213A00
    ExtensionSet_ProtoMerge tExtensions;                // 0x08
    void* p30;                                // 0x30
    unsigned int nHasBits;                           // 0x38
    int nCachedSize;                        // 0x3C
    void* p40;                                // 0x40
    int n48;                                // 0x48
    int n4C;                                // 0x4C
    int n50;                                // 0x50
    char unk0x54[4];

    Object1_1412132A0()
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
struct Object_141214040
{
    char aData[0x48];

    Object_141214040();   // 0x0000000141214040
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object2_1412132A0
{
    virtual void* sub_00000001412150C0(unsigned int nFlags);   // 0x00000001412150C0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    char unk0x2c[4];

    Object2_1412132A0()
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
struct Object3_1412132A0
{
    virtual void* sub_0000000141215A50(unsigned int nFlags);   // 0x0000000141215A50
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char unk0x34[4];

    Object3_1412132A0()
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
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    char aData[0x28];

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object_1412166F0
{
    char aData[0x98];

    Object_1412166F0();   // 0x00000001412166F0
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct Object5_1412132A0
{
    virtual void* sub_0000000141217C70(unsigned int nFlags);   // 0x0000000141217C70
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object5_1412132A0()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = pEmpty;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object6_1412132A0
{
    virtual void* sub_0000000141218170(unsigned int nFlags);   // 0x0000000141218170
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

    Object6_1412132A0()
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
struct Object7_1412132A0
{
    virtual void* sub_0000000141218CC0(unsigned int nFlags);   // 0x0000000141218CC0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object7_1412132A0()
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
struct Object8_1412132A0
{
    virtual void* sub_0000000141219600(unsigned int nFlags);   // 0x0000000141219600
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object8_1412132A0()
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
void sub_0000000141213090();   // 0x0000000141213090

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_0000000141701F60[];   // 0x0000000141701F60
static void* default_instance_;   // 0x0000000141D21210
static struct Owner_141215050* g_0000000141D21220;   // 0x0000000141D21220
// iblis: differs the unit has several default instances
static struct Object_1412159B0* g_0000000141D211F0;   // 0x0000000141D211F0
// iblis: differs the unit has several default instances
static void* g_0000000141D211F8;   // 0x0000000141D211F8
// iblis: differs the unit has several default instances
static struct ProtoString_14132B2C0* g_0000000141D211E8;   // 0x0000000141D211E8
static void* g_141D21208;   // 0x0000000141D21208
static void* MemberAccountInfo_default_instance_;   // 0x0000000141D211E0
static struct IProvider* g_0000000141D21218;   // 0x0000000141D21218
// iblis: differs the unit has several default instances
static struct Message14129E0B0* g_0000000141D211D8;   // 0x0000000141D211D8
// iblis: differs the unit has several default instances
static struct Message14129E920* g_0000000141D21200;   // 0x0000000141D21200
// iblis: differs the unit has several default instances
static struct Deletable_0000000141112BA0* g_0000000141D20758;   // 0x0000000141D20758
static struct Deletable_0000000141140B10* g_0000000141D20958;   // 0x0000000141D20958
static struct Deletable_0000000141140B10* g_0000000141D20950;   // 0x0000000141D20950
// iblis: differs the unit has several default instances
static void* g_0000000141D206D8;   // 0x0000000141D206D8
static void* g_0000000141D206E8;   // 0x0000000141D206E8
static struct Deletable_00000001411E57C0* g_0000000141D21030;   // 0x0000000141D21030
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto();   // 0x00000001412132A0

// Points the default instance at the default instances of its message fields.
struct Links1_1412132A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20758 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141D20758;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1412132A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
        if (g_141D21208 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_141D21208;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1412132A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D211F0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D211F0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_1412132A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (MemberAccountInfo_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x50) = (void*)MemberAccountInfo_default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_1412132A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20950 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20950;
        if (g_0000000141D21218 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D21218;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_1412132A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206D8;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
        if (g_0000000141D21030 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141D21030;
    }
};
extern bool g_0000000141E82886;   // 0x0000000141E82886

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x00000001412132A0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto()
{
    if (g_0000000141E82886)
        return;
    g_0000000141E82886 = true;
#line 291 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\channel_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 292
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fchannel_id_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A06B30(g_0000000141701F60, 1889);
    InternalRegisterGeneratedFile("bgs/low/pb/client/channel_types.proto", (void (*)(void*, void*))&sub_0000000141212EB0);
    default_instance_ = (void*)new Object1_1412132A0;
    g_0000000141D21220 = (Owner_141215050*)new Object_141214040;
    g_0000000141D211F0 = (Object_1412159B0*)new Object2_1412132A0;
    g_0000000141D211F8 = (void*)new Object3_1412132A0;
    g_0000000141D211E8 = (ProtoString_14132B2C0*)new String_1400357E0("default", 7);
    g_141D21208 = (void*)new Object_1412166F0;
    MemberAccountInfo_default_instance_ = (void*)new Object5_1412132A0;
    g_0000000141D21218 = (IProvider*)new Object6_1412132A0;
    g_0000000141D211D8 = (Message14129E0B0*)new Object7_1412132A0;
    g_0000000141D21200 = (Message14129E920*)new Object8_1412132A0;
    ((Links1_1412132A0*)g_0000000141D21220)->InitAsDefaultInstance();
    ((Links2_1412132A0*)g_0000000141D211F0)->InitAsDefaultInstance();
    ((Links3_1412132A0*)g_0000000141D211F8)->InitAsDefaultInstance();
    ((Links4_1412132A0*)g_0000000141D21218)->InitAsDefaultInstance();
    ((Links5_1412132A0*)g_0000000141D211D8)->InitAsDefaultInstance();
    ((Links6_1412132A0*)g_0000000141D21200)->InitAsDefaultInstance();
    sub_00000001409F2570((void (*)())&sub_0000000141213090);
}
