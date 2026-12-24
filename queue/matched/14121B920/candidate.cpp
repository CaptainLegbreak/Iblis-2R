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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x00000001410EFAA0
void* sub_000000014121B680(void* pArg1, void* pArg2);   // 0x000000014121B680
// file-local: the link knew that no pointer reaches it
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct Object1_14121B920
{
    virtual void* sub_000000014121BF40(unsigned int nFlags);   // 0x000000014121BF40
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    bool b18;                                // 0x18
    bool b19;                                // 0x19
    char unk0x1a[6];

    Object1_14121B920()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        b18 = true;
        b19 = true;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct Object2_14121B920
{
    virtual void* sub_000000014121C370(unsigned int nFlags);   // 0x000000014121C370
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    void* p38;                                // 0x38
    int n40;                                // 0x40
    bool b44;                                // 0x44
    char unk0x45[3];
    void* p48;                                // 0x48
    void* p50;                                // 0x50
    void* p58;                                // 0x58

    Object2_14121B920()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p20 = pEmpty;
        p58 = pEmpty;
        p18 = 0;
        p28 = 0;
        p30 = 0;
        n40 = 0;
        p38 = 0;
        p48 = 0;
        p50 = 0;
        b44 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object3_14121B920
{
    virtual void* sub_000000014121D6A0(unsigned int nFlags);   // 0x000000014121D6A0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object3_14121B920()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p20 = pEmpty;
        p18 = 0;
        p28 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object4_14121B920
{
    virtual void* sub_000000014121DC70(unsigned int nFlags);   // 0x000000014121DC70
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    int n38;                                // 0x38
    char unk0x3c[4];

    Object4_14121B920()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p20 = 0;
        p18 = 0;
        p28 = 0;
        p30 = 0;
        n38 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object5_14121B920
{
    virtual void* sub_000000014121EDF0(unsigned int nFlags);   // 0x000000014121EDF0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    char unk0x2c[4];

    Object5_14121B920()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = pEmpty;
        p20 = pEmpty;
        n28 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object6_14121B920
{
    virtual void* sub_000000014121F140(unsigned int nFlags);   // 0x000000014121F140
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    char unk0x18[8];
    unsigned int aOneofCase[1];                      // 0x20
    char unk0x24[4];

    Object6_14121B920()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        aOneofCase[0] = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
// a message's oneof defaults: value-initialised
struct Object7_14121B920
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10

    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
void sub_000000014121B7D0();   // 0x000000014121B7D0

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_0000000141703020[];   // 0x0000000141703020
static void* g_141D21250;   // 0x0000000141D21250
static struct Msg_000000014121D600* default_instance_;   // 0x0000000141D21248
static struct Message* g_0000000141D21240;   // 0x0000000141D21240
// iblis: differs the unit has several default instances
static struct Defaults_14121ED80* g_0000000141D21230;   // 0x0000000141D21230
// iblis: differs the unit has several default instances
static void* g_141D21238;   // 0x0000000141D21238
static void* g_141D21228;   // 0x0000000141D21228
static void* g_0000000141E78A28;   // 0x0000000141E78A28
static void* g_0000000141D206E8;   // 0x0000000141D206E8
static void* g_0000000141D20628;   // 0x0000000141D20628
static void* g_0000000141D20620;   // 0x0000000141D20620
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto();   // 0x000000014121B920

// Points the default instance at the default instances of its message fields.
struct Links1_14121B920
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (g_0000000141D20628 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141D20628;
        if (g_0000000141D20620 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x48) = (void*)g_0000000141D20620;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_14121B920
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_14121B920
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_141D21238 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_141D21238;
        if (g_141D21228 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_141D21228;
    }
};

// Points the message's oneof defaults at the default instances of its fields.
struct Links4_14121B920
{
    __forceinline static void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)g_0000000141E78A28 + 0x0) = (void*)g_0000000141D206E8;
        *(void**)((char*)g_0000000141E78A28 + 0x10) = (void*)g_0000000141CFBD30;
        *(int*)((char*)g_0000000141E78A28 + 0x8) = 0;
    }
};
extern bool g_0000000141E82888;   // 0x0000000141E82888

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x000000014121B920
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto()
{
    if (g_0000000141E82888)
        return;
    g_0000000141E82888 = true;
#line 237 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\session_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 238
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
    sub_0000000140A06B30(g_0000000141703020, 1653);
    InternalRegisterGeneratedFile("bgs/low/pb/client/session_types.proto", (void (*)(void*, void*))&sub_000000014121B680);
    g_141D21250 = (void*)new Object1_14121B920;
    default_instance_ = (Msg_000000014121D600*)new Object2_14121B920;
    g_0000000141D21240 = (Message*)new Object3_14121B920;
    g_0000000141D21230 = (Defaults_14121ED80*)new Object4_14121B920;
    g_141D21238 = (void*)new Object5_14121B920;
    g_141D21228 = (void*)new Object6_14121B920;
    g_0000000141E78A28 = (void*)new Object7_14121B920();
    ((Links1_14121B920*)default_instance_)->InitAsDefaultInstance();
    ((Links2_14121B920*)g_0000000141D21240)->InitAsDefaultInstance();
    ((Links3_14121B920*)g_0000000141D21230)->InitAsDefaultInstance();
    Links4_14121B920::InitAsDefaultInstance();
    sub_00000001409F2570((void (*)())&sub_000000014121B7D0);
}
