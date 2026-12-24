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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fattribute_types_2eproto();   // 0x00000001411422D0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x00000001410EFAA0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x00000001411E5930
void* sub_00000001411C7D60(void* p1, void* p2);   // 0x00000001411C7D60
// file-local: the link knew that no pointer reaches it
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct Object1_1411C7F50
{
    virtual void* sub_00000001411C8430(unsigned int nFlags);   // 0x00000001411C8430
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object1_1411C7F50()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object2_1411C7F50
{
    virtual void* sub_00000001411C87E0(unsigned int nFlags);   // 0x00000001411C87E0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    char unk0x18[8];
    unsigned int aOneofCase[1];                      // 0x20
    char unk0x24[4];

    Object2_1411C7F50()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        aOneofCase[0] = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
// a message's oneof defaults: value-initialised
struct Object3_1411C7F50
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08

    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct Object4_1411C7F50
{
    virtual void* sub_00000001411C8E50(unsigned int nFlags);   // 0x00000001411C8E50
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

    Object4_1411C7F50()
    {
        p08 = 0;
        p30 = 0;
        n38 = 0;
        n3C = 0;
        n40 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        p18 = pEmpty;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p20 = 0;
        p28 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object5_1411C7F50
{
    virtual void* sub_00000001411C9A10(unsigned int nFlags);   // 0x00000001411C9A10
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

    Object5_1411C7F50()
    {
        p08 = 0;
        p30 = 0;
        n38 = 0;
        n3C = 0;
        n40 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        p18 = pEmpty;
        p20 = 0;
        p28 = 0;
        p48 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
void sub_00000001411C7E50();   // 0x00000001411C7E50

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001416F7D70[];   // 0x00000001416F7D70
static struct IProvider* g_0000000141D20EF0;   // 0x0000000141D20EF0
static struct IProvider* g_0000000141D20EE0;   // 0x0000000141D20EE0
static void* g_0000000141E782B8;   // 0x0000000141E782B8
static struct Settings_1411C99A0* default_instance_;   // 0x0000000141D20EE8
static struct Message_1411C9A70* g_0000000141D20ED8;   // 0x0000000141D20ED8
// iblis: differs the unit has several default instances
static void* g_0000000141D206E8;   // 0x0000000141D206E8
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_types_2eproto();   // 0x00000001411C7F50

// Points the message's oneof defaults at the default instances of its fields.
struct Links1_1411C7F50
{
    __forceinline static void InitAsDefaultInstance()
    {
        *(int*)((char*)g_0000000141E782B8 + 0x0) = 0;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)g_0000000141E782B8 + 0x8) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1411C7F50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20EE0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141D20EE0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1411C7F50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20EF0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D20EF0;
        if (g_0000000141D20EF0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141D20EF0;
    }
};
extern bool g_0000000141E82834;   // 0x0000000141E82834

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x00000001411C7F50
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_types_2eproto()
{
    if (g_0000000141E82834)
        return;
    g_0000000141E82834 = true;
#line 170 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\notification_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 171
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fattribute_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A06B30(g_00000001416F7D70, 834);
    InternalRegisterGeneratedFile("bgs/low/pb/client/api/client/v2/notification_types.proto", (void (*)(void*, void*))&sub_00000001411C7D60);
    g_0000000141D20EF0 = (IProvider*)new Object1_1411C7F50;
    g_0000000141D20EE0 = (IProvider*)new Object2_1411C7F50;
    g_0000000141E782B8 = (void*)new Object3_1411C7F50();
    default_instance_ = (Settings_1411C99A0*)new Object4_1411C7F50;
    g_0000000141D20ED8 = (Message_1411C9A70*)new Object5_1411C7F50;
    Links1_1411C7F50::InitAsDefaultInstance();
    ((Links2_1411C7F50*)default_instance_)->InitAsDefaultInstance();
    ((Links3_1411C7F50*)g_0000000141D20ED8)->InitAsDefaultInstance();
    sub_00000001409F2570((void (*)())&sub_00000001411C7E50);
}
