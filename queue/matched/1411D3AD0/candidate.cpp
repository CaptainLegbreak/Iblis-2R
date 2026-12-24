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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();   // 0x000000014117E330
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x00000001411E5930
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x00000001410EFAA0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fevent_view_types_2eproto();   // 0x00000001411D1F00
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fmessage_types_2eproto();   // 0x0000000141221860
void* sub_00000001411D36F0(void* pArg1, void* pArg2);   // 0x00000001411D36F0
struct Object1_1411D3AD0
{
    virtual void* sub_00000001411D4250(unsigned int nFlags);   // 0x00000001411D4250
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object1_1411D3AD0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object2_1411D3AD0
{
    virtual void* sub_00000001411D4800(unsigned int nFlags);   // 0x00000001411D4800
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    char unk0x2c[4];

    Object2_1411D3AD0()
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
struct Object3_1411D3AD0
{
    virtual void* sub_00000001411D4D80(unsigned int nFlags);   // 0x00000001411D4D80
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object3_1411D3AD0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object4_1411D3AD0
{
    virtual void* sub_00000001411D51C0(unsigned int nFlags);   // 0x00000001411D51C0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object4_1411D3AD0()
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
struct Object5_1411D3AD0
{
    virtual void* sub_00000001411D5D80(unsigned int nFlags);   // 0x00000001411D5D80
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object5_1411D3AD0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object6_1411D3AD0
{
    virtual void* sub_00000001411D6370(unsigned int nFlags);   // 0x00000001411D6370
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    char unk0x2c[4];

    Object6_1411D3AD0()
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
struct Object7_1411D3AD0
{
    virtual void* sub_00000001411D69C0(unsigned int nFlags);   // 0x00000001411D69C0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object7_1411D3AD0()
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
struct Object8_1411D3AD0
{
    virtual void* sub_00000001411D70F0(unsigned int nFlags);   // 0x00000001411D70F0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object8_1411D3AD0()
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
struct Object9_1411D3AD0
{
    virtual void* sub_00000001411D7650(unsigned int nFlags);   // 0x00000001411D7650
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object9_1411D3AD0()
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
struct Object10_1411D3AD0
{
    virtual void* sub_00000001411D80D0(unsigned int nFlags);   // 0x00000001411D80D0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    char unk0x2c[4];
    void* p30;                                // 0x30

    Object10_1411D3AD0()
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
void sub_00000001411D3900();   // 0x00000001411D3900

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001416F9A30[];   // 0x00000001416F9A30
static struct Message* default_instance_;   // 0x0000000141D20F78
static void* g_0000000141D20F88;   // 0x0000000141D20F88
static struct Message* g_0000000141D20F90;   // 0x0000000141D20F90
// iblis: differs the unit has several default instances
static struct Message_1411D5220* g_0000000141D20F48;   // 0x0000000141D20F48
// iblis: differs the unit has several default instances
static struct Message* g_0000000141D20F50;   // 0x0000000141D20F50
// iblis: differs the unit has several default instances
static struct Message_1411D63D0* g_0000000141D20F60;   // 0x0000000141D20F60
// iblis: differs the unit has several default instances
static struct Message_1411D6A20* g_0000000141D20F80;   // 0x0000000141D20F80
// iblis: differs the unit has several default instances
static struct Message14125BF50* g_0000000141D20F70;   // 0x0000000141D20F70
// iblis: differs the unit has several default instances
static struct Message_141163FE0* g_0000000141D20F58;   // 0x0000000141D20F58
// iblis: differs the unit has several default instances
static void* g_0000000141D20F68;   // 0x0000000141D20F68
static void* g_0000000141D206D8;   // 0x0000000141D206D8
static struct Deletable_000000014117E290* g_0000000141D20C08;   // 0x0000000141D20C08
// iblis: differs the unit has several default instances
static struct Deletable_000000014117E290* g_0000000141D20C18;   // 0x0000000141D20C18
// iblis: differs the unit has several default instances
static struct Deletable_00000001411D1E90* g_0000000141D20F40;   // 0x0000000141D20F40
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto();   // 0x00000001411D3AD0

// Points the default instance at the default instances of its message fields.
struct Links1_1411D3AD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206D8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1411D3AD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206D8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1411D3AD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206D8;
        if (g_0000000141D20C08 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D20C08;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_1411D3AD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20C18 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20C18;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_1411D3AD0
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
struct Links6_1411D3AD0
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
struct Links7_1411D3AD0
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
struct Links8_1411D3AD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206D8;
        if (g_0000000141D206D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206D8;
        if (g_0000000141D20F40 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fevent_view_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141D20F40;
    }
};
extern bool g_0000000141E82839;   // 0x0000000141E82839

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x00000001411D3AD0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto()
{
    if (g_0000000141E82839)
        return;
    g_0000000141E82839 = true;
#line 293 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\whisper_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 294
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fevent_view_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fmessage_types_2eproto();
    sub_0000000140A06B30(g_00000001416F9A30, 2391);
    InternalRegisterGeneratedFile("bgs/low/pb/client/whisper_service.proto", (void (*)(void*, void*))&sub_00000001411D36F0);
    default_instance_ = (Message*)new Object1_1411D3AD0;
    g_0000000141D20F88 = (void*)new Object2_1411D3AD0;
    g_0000000141D20F90 = (Message*)new Object3_1411D3AD0;
    g_0000000141D20F48 = (Message_1411D5220*)new Object4_1411D3AD0;
    g_0000000141D20F50 = (Message*)new Object5_1411D3AD0;
    g_0000000141D20F60 = (Message_1411D63D0*)new Object6_1411D3AD0;
    g_0000000141D20F80 = (Message_1411D6A20*)new Object7_1411D3AD0;
    g_0000000141D20F70 = (Message14125BF50*)new Object8_1411D3AD0;
    g_0000000141D20F58 = (Message_141163FE0*)new Object9_1411D3AD0;
    g_0000000141D20F68 = (void*)new Object10_1411D3AD0;
    ((Links1_1411D3AD0*)default_instance_)->InitAsDefaultInstance();
    ((Links2_1411D3AD0*)g_0000000141D20F90)->InitAsDefaultInstance();
    ((Links3_1411D3AD0*)g_0000000141D20F48)->InitAsDefaultInstance();
    ((Links4_1411D3AD0*)g_0000000141D20F50)->InitAsDefaultInstance();
    ((Links5_1411D3AD0*)g_0000000141D20F60)->InitAsDefaultInstance();
    ((Links6_1411D3AD0*)g_0000000141D20F80)->InitAsDefaultInstance();
    ((Links7_1411D3AD0*)g_0000000141D20F70)->InitAsDefaultInstance();
    ((Links8_1411D3AD0*)g_0000000141D20F58)->InitAsDefaultInstance();
    sub_00000001409F2570((void (*)())&sub_00000001411D3900);
}
