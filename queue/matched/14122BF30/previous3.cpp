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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto();   // 0x00000001412291B0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x000000014126A2D0
void* sub_000000014122BC60(void* pArg1, void* pArg2);   // 0x000000014122BC60
struct Object1_14122BF30
{
    virtual void* sub_000000014122C470(unsigned int nFlags);   // 0x000000014122C470
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14

    Object1_14122BF30()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object2_14122BF30
{
    virtual void* sub_000000014122C960(unsigned int nFlags);   // 0x000000014122C960
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object2_14122BF30()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object3_14122BF30
{
    virtual void* sub_000000014122CEB0(unsigned int nFlags);   // 0x000000014122CEB0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14

    Object3_14122BF30()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object4_14122BF30
{
    virtual void* sub_000000014122D100(unsigned int nFlags);   // 0x000000014122D100
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14

    Object4_14122BF30()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object5_14122BF30
{
    virtual void* sub_000000014122D350(unsigned int nFlags);   // 0x000000014122D350
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object5_14122BF30()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object6_14122BF30
{
    virtual void* sub_000000014122D750(unsigned int nFlags);   // 0x000000014122D750
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object6_14122BF30()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object7_14122BF30
{
    virtual void* sub_000000014122DF20(unsigned int nFlags);   // 0x000000014122DF20
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object7_14122BF30()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
void sub_000000014122BDE0();   // 0x000000014122BDE0

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001417E19E0[];   // 0x00000001417E19E0
static struct Deletable_000000014122BDE0* g_0000000141E0FFE8;   // 0x0000000141E0FFE8
static struct Deletable_000000014122BDE0* default_instance_;   // 0x0000000141E0FFE0
static struct Deletable_000000014122BDE0* g_0000000141E0FFF8;   // 0x0000000141E0FFF8
static struct Deletable_000000014122BDE0* g_0000000141E0FFF0;   // 0x0000000141E0FFF0
static struct Deletable_000000014122BDE0* g_0000000141E10010;   // 0x0000000141E10010
// iblis: differs the unit has several default instances
static struct Deletable_000000014122BDE0* g_0000000141E10008;   // 0x0000000141E10008
// iblis: differs the unit has several default instances
static struct Deletable_000000014122BDE0* g_0000000141E10000;   // 0x0000000141E10000
// iblis: differs the unit has several default instances
static struct Deletable_00000001412290C0* g_0000000141E0FFB8;   // 0x0000000141E0FFB8
static struct Deletable_00000001412290C0* g_0000000141E0FFD0;   // 0x0000000141E0FFD0
static struct Deletable_00000001412290C0* g_0000000141E0FFC0;   // 0x0000000141E0FFC0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto();   // 0x000000014122BF30

// Points the default instance at the default instances of its message fields.
struct Links1_14122BF30
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FFB8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FFB8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_14122BF30
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FFB8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FFB8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_14122BF30
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FFD0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FFD0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_14122BF30
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FFC0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FFC0;
    }
};
extern bool g_0000000141F71A72;   // 0x0000000141F71A72

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x000000014122BF30
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto()
{
    if (g_0000000141F71A72)
        return;
    g_0000000141F71A72 = true;
#line 217 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v1\\block_list_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 218
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A808C0(g_00000001417E19E0, 1443);
    InternalRegisterGeneratedFile("bgs/low/pb/client/api/client/v1/block_list_service.proto", (void (*)(void*, void*))&sub_000000014122BC60);
    g_0000000141E0FFE8 = (Deletable_000000014122BDE0*)new Object1_14122BF30;
    default_instance_ = (Deletable_000000014122BDE0*)new Object2_14122BF30;
    g_0000000141E0FFF8 = (Deletable_000000014122BDE0*)new Object3_14122BF30;
    g_0000000141E0FFF0 = (Deletable_000000014122BDE0*)new Object4_14122BF30;
    g_0000000141E10010 = (Deletable_000000014122BDE0*)new Object5_14122BF30;
    g_0000000141E10008 = (Deletable_000000014122BDE0*)new Object6_14122BF30;
    g_0000000141E10000 = (Deletable_000000014122BDE0*)new Object7_14122BF30;
    ((Links1_14122BF30*)default_instance_)->InitAsDefaultInstance();
    ((Links2_14122BF30*)g_0000000141E10010)->InitAsDefaultInstance();
    ((Links3_14122BF30*)g_0000000141E10008)->InitAsDefaultInstance();
    ((Links4_14122BF30*)g_0000000141E10000)->InitAsDefaultInstance();
    sub_0000000140A6C280((void (*)())&sub_000000014122BDE0);
}
