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
struct String_140035890
{
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
};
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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();   // 0x00000001411C52E0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();   // 0x000000014128EEF0
void* sub_00000001412A4400(void* p1, void* p2);   // 0x00000001412A4400
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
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
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct Object1_1412A44F0
{
    virtual void* sub_00000001412A4880(unsigned int nFlags);   // 0x00000001412A4880
    ExtensionSet_ProtoMerge tExtensions;                // 0x08
    void* p30;                                // 0x30
    unsigned int nHasBits;                           // 0x38
    int nCachedSize;                        // 0x3C
    void* p40;                                // 0x40
    void* p48;                                // 0x48
    void* p50;                                // 0x50
    void* p58;                                // 0x58
    void* p60;                                // 0x60
    void* p68;                                // 0x68
    void* p70;                                // 0x70
    void* p78;                                // 0x78

    Object1_1412A44F0()
    {
        p30 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p58 = pEmpty;
        p60 = pEmpty;
        p68 = pEmpty;
        p40 = 0;
        p48 = 0;
        p50 = 0;
        p70 = 0;
        p78 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object_1412A5850
{
    char aData[0x50];

    Object_1412A5850();   // 0x00000001412A5850
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
void sub_00000001412A4480();   // 0x00000001412A4480

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001417F1150[];   // 0x00000001417F1150
static struct Deletable_00000001412A4480* default_instance_;   // 0x0000000141E10488
static struct Deletable_00000001412A4480* g_0000000141E10480;   // 0x0000000141E10480
// iblis: differs the unit has several default instances
static struct Deletable_00000001411C5270* g_0000000141E0FB78;   // 0x0000000141E0FB78
// iblis: differs the unit has several default instances
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();   // 0x00000001412A44F0

// Points the default instance at the default instances of its message fields.
struct Links1_1412A44F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB78 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x48) = (void*)g_0000000141E0FB78;
        if (g_0000000141E0FB78 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x50) = (void*)g_0000000141E0FB78;
    }
};
extern bool g_0000000141F71AE8;   // 0x0000000141F71AE8

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x00000001412A44F0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto()
{
    if (g_0000000141F71AE8)
        return;
    g_0000000141F71AE8 = true;
#line 119 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\invitation_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 120
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
    sub_0000000140A808C0(g_00000001417F1150, 995);
    InternalRegisterGeneratedFile("bgs/low/pb/client/invitation_types.proto", (void (*)(void*, void*))&sub_00000001412A4400);
    void* pMemory = GetAllocator()->Allocate(sizeof(Object1_1412A44F0), 16);
    default_instance_ = (Deletable_00000001412A4480*)(pMemory ? new (pMemory) Object1_1412A44F0 : nullptr);
    g_0000000141E10480 = (Deletable_00000001412A4480*)new Object_1412A5850;
    ((Links1_1412A44F0*)default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280((void (*)())&sub_00000001412A4480);
}
