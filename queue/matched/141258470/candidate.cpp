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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();   // 0x0000000141202B70
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x000000014126A2D0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x0000000141173F50
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fevent_view_types_2eproto();   // 0x00000001412568A0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fmessage_types_2eproto();   // 0x00000001412A63B0
void* sub_0000000141258090(void* pArg1, void* pArg2);   // 0x0000000141258090
struct Object1_141258470
{
    virtual void* sub_0000000141258BF0(unsigned int nFlags);   // 0x0000000141258BF0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object1_141258470()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object2_141258470
{
    virtual void* sub_00000001412591A0(unsigned int nFlags);   // 0x00000001412591A0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    char unk0x2c[4];

    Object2_141258470()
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
struct Object3_141258470
{
    virtual void* sub_0000000141259720(unsigned int nFlags);   // 0x0000000141259720
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object3_141258470()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object4_141258470
{
    virtual void* sub_0000000141259B60(unsigned int nFlags);   // 0x0000000141259B60
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object4_141258470()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object5_141258470
{
    virtual void* sub_000000014125A720(unsigned int nFlags);   // 0x000000014125A720
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object5_141258470()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object6_141258470
{
    virtual void* sub_000000014125AD10(unsigned int nFlags);   // 0x000000014125AD10
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    char unk0x2c[4];

    Object6_141258470()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        n28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object7_141258470
{
    virtual void* sub_000000014125B360(unsigned int nFlags);   // 0x000000014125B360
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object7_141258470()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object8_141258470
{
    virtual void* sub_000000014125BA90(unsigned int nFlags);   // 0x000000014125BA90
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object8_141258470()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object9_141258470
{
    virtual void* sub_000000014125BFF0(unsigned int nFlags);   // 0x000000014125BFF0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object9_141258470()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object10_141258470
{
    virtual void* sub_000000014125CA70(unsigned int nFlags);   // 0x000000014125CA70
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    char unk0x2c[4];
    void* p30;                                // 0x30

    Object10_141258470()
    {
        p08 = 0;
        p18 = 0;
        n20 = 0;
        n24 = 0;
        n28 = 0;
        nCachedSize = 0;
        p30 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
void sub_00000001412582A0();   // 0x00000001412582A0

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001417E6FC0[];   // 0x00000001417E6FC0
static struct Message* default_instance_;   // 0x0000000141E101B0
static void* g_0000000141E101A8;   // 0x0000000141E101A8
static struct Message* g_0000000141E101A0;   // 0x0000000141E101A0
// iblis: differs the unit has several default instances
static struct Message_141259BC0* g_0000000141E10170;   // 0x0000000141E10170
// iblis: differs the unit has several default instances
static struct Message* g_0000000141E10178;   // 0x0000000141E10178
// iblis: differs the unit has several default instances
static struct Message_14125AD70* g_0000000141E10198;   // 0x0000000141E10198
// iblis: differs the unit has several default instances
static struct Message_14125B3C0* g_0000000141E101B8;   // 0x0000000141E101B8
// iblis: differs the unit has several default instances
static struct Message14125BF50* g_0000000141E10188;   // 0x0000000141E10188
// iblis: differs the unit has several default instances
static struct Message_1411E8820* g_0000000141E10180;   // 0x0000000141E10180
// iblis: differs the unit has several default instances
static void* g_0000000141E10190;   // 0x0000000141E10190
static void* g_0000000141E0F8C8;   // 0x0000000141E0F8C8
static struct Deletable_0000000141202AD0* g_0000000141E0FE30;   // 0x0000000141E0FE30
// iblis: differs the unit has several default instances
static struct Deletable_0000000141202AD0* g_0000000141E0FE40;   // 0x0000000141E0FE40
// iblis: differs the unit has several default instances
static struct Deletable_0000000141256830* g_0000000141E10160;   // 0x0000000141E10160
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto();   // 0x0000000141258470

// Points the default instance at the default instances of its message fields.
struct Links1_141258470
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_141258470
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_141258470
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
        if (g_0000000141E0FE30 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0FE30;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_141258470
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FE40 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FE40;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_141258470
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
struct Links6_141258470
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
struct Links7_141258470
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
struct Links8_141258470
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8C8;
        if (g_0000000141E10160 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fevent_view_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E10160;
    }
};
extern bool g_0000000141F71A89;   // 0x0000000141F71A89

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x0000000141258470
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto()
{
    if (g_0000000141F71A89)
        return;
    g_0000000141F71A89 = true;
#line 293 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\whisper_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 294
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fevent_view_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fmessage_types_2eproto();
    sub_0000000140A808C0(g_00000001417E6FC0, 2391);
    InternalRegisterGeneratedFile("bgs/low/pb/client/whisper_service.proto", (void (*)(void*, void*))&sub_0000000141258090);
    default_instance_ = (Message*)new Object1_141258470;
    g_0000000141E101A8 = (void*)new Object2_141258470;
    g_0000000141E101A0 = (Message*)new Object3_141258470;
    g_0000000141E10170 = (Message_141259BC0*)new Object4_141258470;
    g_0000000141E10178 = (Message*)new Object5_141258470;
    g_0000000141E10198 = (Message_14125AD70*)new Object6_141258470;
    g_0000000141E101B8 = (Message_14125B3C0*)new Object7_141258470;
    g_0000000141E10188 = (Message14125BF50*)new Object8_141258470;
    g_0000000141E10180 = (Message_1411E8820*)new Object9_141258470;
    g_0000000141E10190 = (void*)new Object10_141258470;
    ((Links1_141258470*)default_instance_)->InitAsDefaultInstance();
    ((Links2_141258470*)g_0000000141E101A0)->InitAsDefaultInstance();
    ((Links3_141258470*)g_0000000141E10170)->InitAsDefaultInstance();
    ((Links4_141258470*)g_0000000141E10178)->InitAsDefaultInstance();
    ((Links5_141258470*)g_0000000141E10198)->InitAsDefaultInstance();
    ((Links6_141258470*)g_0000000141E101B8)->InitAsDefaultInstance();
    ((Links7_141258470*)g_0000000141E10188)->InitAsDefaultInstance();
    ((Links8_141258470*)g_0000000141E10180)->InitAsDefaultInstance();
    sub_0000000140A6C280((void (*)())&sub_00000001412582A0);
}
