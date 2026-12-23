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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x0000000141173F50
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fembed_types_2eproto();   // 0x00000001412A86C0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x000000014126A2D0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fevent_view_types_2eproto();   // 0x00000001412568A0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fmessage_types_2eproto();   // 0x00000001412A63B0
void* sub_0000000141202A20(void* p1, void* p2);   // 0x0000000141202A20
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
// file-local: the link knew that no pointer reaches it
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct Object1_141202B70
{
    virtual void* sub_0000000141203010(unsigned int nFlags);   // 0x0000000141203010
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    char unk0x44[4];
    void* p48;                                // 0x48
    void* p50;                                // 0x50
    int n58;                                // 0x58
    char unk0x5c[4];

    Object1_141202B70()
    {
        p08 = 0;
        p30 = 0;
        n38 = 0;
        n3C = 0;
        n40 = 0;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p28 = pEmpty;
        p18 = 0;
        p20 = 0;
        p48 = 0;
        n58 = 0;
        p50 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object2_141202B70
{
    virtual void* sub_00000001412045D0(unsigned int nFlags);   // 0x00000001412045D0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object2_141202B70()
    {
        p08 = 0;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p28 = pEmpty;
        p18 = 0;
        p20 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object3_141202B70
{
    virtual void* sub_0000000141205140(unsigned int nFlags);   // 0x0000000141205140
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object3_141202B70()
    {
        p08 = 0;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p20 = pEmpty;
        p18 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
void sub_0000000141202AD0();   // 0x0000000141202AD0

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001417DC780[];   // 0x00000001417DC780
static struct Deletable_0000000141202AD0* default_instance_;   // 0x0000000141E0FE40
static struct Deletable_0000000141202AD0* g_0000000141E0FE38;   // 0x0000000141E0FE38
// iblis: differs the unit has several default instances
static struct Deletable_0000000141202AD0* g_0000000141E0FE30;   // 0x0000000141E0FE30
// iblis: differs the unit has several default instances
static void* g_0000000141E0F8C8;   // 0x0000000141E0F8C8
static void* g_0000000141DDCE70;   // 0x0000000141E10490
static struct Deletable_0000000141256830* g_0000000141E10168;   // 0x0000000141E10168
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();   // 0x0000000141202B70

// Points the default instance at the default instances of its message fields.
struct Links1_141202B70
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8C8;
        if (g_0000000141DDCE70 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fmessage_types_2eproto();
        *(void**)((char*)this + 0x50) = (void*)g_0000000141DDCE70;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_141202B70
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
        if (g_0000000141E10168 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fevent_view_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E10168;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_141202B70
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
    }
};
extern bool g_0000000141F71A6A;   // 0x0000000141F71A6A

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x0000000141202B70
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto()
{
    if (g_0000000141F71A6A)
        return;
    g_0000000141F71A6A = true;
#line 140 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\whisper_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 141
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fembed_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fevent_view_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fmessage_types_2eproto();
    sub_0000000140A808C0(g_00000001417DC780, 763);
    InternalRegisterGeneratedFile("bgs/low/pb/client/whisper_types.proto", (void (*)(void*, void*))&sub_0000000141202A20);
    default_instance_ = (Deletable_0000000141202AD0*)new Object1_141202B70;
    g_0000000141E0FE38 = (Deletable_0000000141202AD0*)new Object2_141202B70;
    g_0000000141E0FE30 = (Deletable_0000000141202AD0*)new Object3_141202B70;
    ((Links1_141202B70*)default_instance_)->InitAsDefaultInstance();
    ((Links2_141202B70*)g_0000000141E0FE38)->InitAsDefaultInstance();
    ((Links3_141202B70*)g_0000000141E0FE30)->InitAsDefaultInstance();
    sub_0000000140A6C280((void (*)())&sub_0000000141202AD0);
}
