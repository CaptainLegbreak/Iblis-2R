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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto();   // 0x00000001411A4940
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x00000001411E5930
void* sub_00000001411A73F0(void* pArg1, void* pArg2);   // 0x00000001411A73F0
struct Object1_1411A76C0
{
    virtual void* sub_00000001411A7C00(unsigned int nFlags);   // 0x00000001411A7C00
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14

    Object1_1411A76C0()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object2_1411A76C0
{
    virtual void* sub_00000001411A80F0(unsigned int nFlags);   // 0x00000001411A80F0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object2_1411A76C0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object3_1411A76C0
{
    virtual void* sub_00000001411A8640(unsigned int nFlags);   // 0x00000001411A8640
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14

    Object3_1411A76C0()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object4_1411A76C0
{
    virtual void* sub_00000001411A8890(unsigned int nFlags);   // 0x00000001411A8890
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14

    Object4_1411A76C0()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object5_1411A76C0
{
    virtual void* sub_00000001411A8AE0(unsigned int nFlags);   // 0x00000001411A8AE0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object5_1411A76C0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object6_1411A76C0
{
    virtual void* sub_00000001411A8EE0(unsigned int nFlags);   // 0x00000001411A8EE0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object6_1411A76C0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object7_1411A76C0
{
    virtual void* sub_00000001411A96B0(unsigned int nFlags);   // 0x00000001411A96B0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object7_1411A76C0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
void sub_00000001411A7570();   // 0x00000001411A7570

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001416F43A0[];   // 0x00000001416F43A0
static struct Deletable_00000001411A7570* g_0000000141D20DC8;   // 0x0000000141D20DC8
static struct Deletable_00000001411A7570* default_instance_;   // 0x0000000141D20DE8
static struct Deletable_00000001411A7570* g_0000000141D20DE0;   // 0x0000000141D20DE0
static struct Deletable_00000001411A7570* g_0000000141D20DD0;   // 0x0000000141D20DD0
static struct Deletable_00000001411A7570* g_0000000141D20DB8;   // 0x0000000141D20DB8
// iblis: differs the unit has several default instances
static struct Deletable_00000001411A7570* g_0000000141D20DC0;   // 0x0000000141D20DC0
// iblis: differs the unit has several default instances
static struct Deletable_00000001411A7570* g_0000000141D20DD8;   // 0x0000000141D20DD8
// iblis: differs the unit has several default instances
static struct Deletable_00000001411A4850* g_0000000141D20D98;   // 0x0000000141D20D98
static struct Deletable_00000001411A4850* g_0000000141D20D90;   // 0x0000000141D20D90
static struct Deletable_00000001411A4850* g_0000000141D20DA8;   // 0x0000000141D20DA8
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto();   // 0x00000001411A76C0

// Points the default instance at the default instances of its message fields.
struct Links1_1411A76C0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20D98 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20D98;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1411A76C0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20D98 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20D98;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1411A76C0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20D90 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20D90;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_1411A76C0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20DA8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20DA8;
    }
};
extern bool g_0000000141E82823;   // 0x0000000141E82823

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x00000001411A76C0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto()
{
    if (g_0000000141E82823)
        return;
    g_0000000141E82823 = true;
#line 217 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v1\\block_list_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 218
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A06B30(g_00000001416F43A0, 1443);
    InternalRegisterGeneratedFile("bgs/low/pb/client/api/client/v1/block_list_service.proto", (void (*)(void*, void*))&sub_00000001411A73F0);
    g_0000000141D20DC8 = (Deletable_00000001411A7570*)new Object1_1411A76C0;
    default_instance_ = (Deletable_00000001411A7570*)new Object2_1411A76C0;
    g_0000000141D20DE0 = (Deletable_00000001411A7570*)new Object3_1411A76C0;
    g_0000000141D20DD0 = (Deletable_00000001411A7570*)new Object4_1411A76C0;
    g_0000000141D20DB8 = (Deletable_00000001411A7570*)new Object5_1411A76C0;
    g_0000000141D20DC0 = (Deletable_00000001411A7570*)new Object6_1411A76C0;
    g_0000000141D20DD8 = (Deletable_00000001411A7570*)new Object7_1411A76C0;
    ((Links1_1411A76C0*)default_instance_)->InitAsDefaultInstance();
    ((Links2_1411A76C0*)g_0000000141D20DB8)->InitAsDefaultInstance();
    ((Links3_1411A76C0*)g_0000000141D20DC0)->InitAsDefaultInstance();
    ((Links4_1411A76C0*)g_0000000141D20DD8)->InitAsDefaultInstance();
    sub_00000001409F2570((void (*)())&sub_00000001411A7570);
}
