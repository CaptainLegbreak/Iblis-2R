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
void protobuf_AddDesc_rpc_external_2fheader_2eproto();   // 0x000000014132E770
struct Object1_141330390
{
    virtual void* sub_0000000141330830(unsigned int nFlags);   // 0x0000000141330830
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    bool b38; bool b39;                                // 0x38
    char unk0x3a[6];

    Object1_141330390()
    {
        nCachedSize = 0;
        b38 = 0;
        b39 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object2_141330390
{
    virtual void* sub_0000000141330DC0(unsigned int nFlags);   // 0x0000000141330DC0
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38
    void* p40;                                // 0x40
    void* p48;                                // 0x48

    Object2_141330390()
    {
        nCachedSize = 0;
        p38 = 0;
        p40 = 0;
        p48 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object3_141330390
{
    virtual void* sub_0000000141331690(unsigned int nFlags);   // 0x0000000141331690
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38
    void* p40;                                // 0x40

    Object3_141330390()
    {
        nCachedSize = 0;
        p38 = 0;
        p40 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object4_141330390
{
    virtual void* sub_0000000141331D80(unsigned int nFlags);   // 0x0000000141331D80
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38
    int n40; int n44;                                // 0x40
    int n48;                                // 0x48
    bool b4C;                                // 0x4C
    char unk0x4d[3];
    void* p50;                                // 0x50
    int n58; int n5C;                                // 0x58
    void* p60;                                // 0x60
    int n68;                                // 0x68
    char unk0x6c[4];

    Object4_141330390()
    {
        p38 = 0;
        n40 = 0;
        n44 = 0;
        p50 = 0;
        n58 = 0;
        n5C = 0;
        nCachedSize = 0;
        n48 = 0;
        b4C = 0;
        n68 = 0;
        p60 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
void sub_0000000141330320();   // 0x0000000141330320

// file-local: the link knew that no pointer reaches a default instance's pointer
static struct Deletable_0000000141330320* g_0000000141D21408;   // 0x0000000141D21408
static struct Deletable_0000000141330320* default_instance_;   // 0x0000000141D21420
static struct Deletable_0000000141330320* g_0000000141D21418;   // 0x0000000141D21418
// iblis: differs the unit has several default instances
static struct IProvider* g_0000000141D21410;   // 0x0000000141D21410
// iblis: differs the unit has several default instances
void protobuf_AddDesc_rpc_external_2fv1_2fterror_zones_2eproto();   // 0x0000000141330390

// Points the default instance at the default instances of its message fields.
struct Links1_141330390
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D21408 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fterror_zones_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141D21408;
        if (g_0000000141D21408 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fterror_zones_2eproto();
        *(void**)((char*)this + 0x40) = (void*)g_0000000141D21408;
        if (g_0000000141D21408 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fterror_zones_2eproto();
        *(void**)((char*)this + 0x48) = (void*)g_0000000141D21408;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_141330390
{
    __forceinline void InitAsDefaultInstance()
    {
        if (default_instance_ == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fterror_zones_2eproto();
        *(void**)((char*)this + 0x38) = (void*)default_instance_;
        if (default_instance_ == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fterror_zones_2eproto();
        *(void**)((char*)this + 0x40) = (void*)default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_141330390
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D21418 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fterror_zones_2eproto();
        *(void**)((char*)this + 0x60) = (void*)g_0000000141D21418;
    }
};
extern bool g_0000000141E828CF;   // 0x0000000141E828CF

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x0000000141330390
void protobuf_AddDesc_rpc_external_2fv1_2fterror_zones_2eproto()
{
    if (g_0000000141E828CF)
        return;
    g_0000000141E828CF = true;
#line 39 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\terror_zones.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 40
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_rpc_external_2fheader_2eproto();
    g_0000000141D21408 = (Deletable_0000000141330320*)new Object1_141330390;
    default_instance_ = (Deletable_0000000141330320*)new Object2_141330390;
    g_0000000141D21418 = (Deletable_0000000141330320*)new Object3_141330390;
    g_0000000141D21410 = (IProvider*)new Object4_141330390;
    ((Links1_141330390*)default_instance_)->InitAsDefaultInstance();
    ((Links2_141330390*)g_0000000141D21418)->InitAsDefaultInstance();
    ((Links3_141330390*)g_0000000141D21410)->InitAsDefaultInstance();
    sub_00000001409F2570((void (*)())&sub_0000000141330320);
}
