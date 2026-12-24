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
// file-local: the link knew that no pointer reaches it
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct Object_141356FA0
{
    char aData[0x50];

    Object_141356FA0();   // 0x0000000141356FA0
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object1_141356620
{
    virtual void* sub_0000000141357860(unsigned int nFlags);   // 0x0000000141357860
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38

    Object1_141356620()
    {
        nCachedSize = 0;
        p38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object2_141356620
{
    virtual void* sub_0000000141357B40(unsigned int nFlags);   // 0x0000000141357B40
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38
    int n40;                                // 0x40
    char unk0x44[4];

    Object2_141356620()
    {
        nCachedSize = 0;
        p38 = 0;
        n40 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object3_141356620
{
    virtual void* sub_0000000141357E30(unsigned int nFlags);   // 0x0000000141357E30
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    int n38;                                // 0x38
    char unk0x3c[4];

    Object3_141356620()
    {
        nCachedSize = 0;
        n38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object4_141356620
{
    virtual void* sub_0000000141358110(unsigned int nFlags);   // 0x0000000141358110
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38

    Object4_141356620()
    {
        nCachedSize = 0;
        p38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object5_141356620
{
    virtual void* sub_00000001413583F0(unsigned int nFlags);   // 0x00000001413583F0
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34

    Object5_141356620()
    {
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object_1413586C0
{
    char aData[0x48];

    Object_1413586C0();   // 0x00000001413586C0
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object6_141356620
{
    virtual void* sub_0000000141358A50(unsigned int nFlags);   // 0x0000000141358A50
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34

    Object6_141356620()
    {
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object7_141356620
{
    virtual void* sub_0000000141358D20(unsigned int nFlags);   // 0x0000000141358D20
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38

    Object7_141356620()
    {
        nCachedSize = 0;
        p38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct Object8_141356620
{
    virtual void* sub_0000000141359000(unsigned int nFlags);   // 0x0000000141359000
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38
    void* p40;                                // 0x40
    void* p48;                                // 0x48

    Object8_141356620()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p40 = g_0000000141CFBD30;
        p48 = g_0000000141CFBD30;
        p38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object9_141356620
{
    virtual void* sub_0000000141359970(unsigned int nFlags);   // 0x0000000141359970
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38
    int n40;                                // 0x40
    int n44;                                // 0x44
    int n48;                                // 0x48
    char unk0x4c[4];
    int n50;                                // 0x50
    char unk0x54[4];

    Object9_141356620()
    {
        p38 = 0;
        n40 = 0;
        n44 = 0;
        n48 = 0;
        nCachedSize = 0;
        n50 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object10_141356620
{
    virtual void* sub_000000014135A2E0(unsigned int nFlags);   // 0x000000014135A2E0
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38

    Object10_141356620()
    {
        nCachedSize = 0;
        p38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object11_141356620
{
    virtual void* sub_000000014135A590(unsigned int nFlags);   // 0x000000014135A590
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34

    Object11_141356620()
    {
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object12_141356620
{
    virtual void* sub_000000014135A860(unsigned int nFlags);   // 0x000000014135A860
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34

    Object12_141356620()
    {
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object13_141356620
{
    virtual void* sub_000000014135AB30(unsigned int nFlags);   // 0x000000014135AB30
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38
    void* p40;                                // 0x40
    void* p48;                                // 0x48
    int n50;                                // 0x50
    int n54;                                // 0x54
    int n58;                                // 0x58
    char unk0x5c[4];
    int n60;                                // 0x60
    char unk0x64[4];

    Object13_141356620()
    {
        p48 = 0;
        n50 = 0;
        n54 = 0;
        n58 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p38 = g_0000000141CFBD30;
        p40 = g_0000000141CFBD30;
        n60 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object14_141356620
{
    virtual void* sub_000000014135B600(unsigned int nFlags);   // 0x000000014135B600
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38
    int n40;                                // 0x40
    int n44;                                // 0x44
    int n48;                                // 0x48
    char unk0x4c[4];

    Object14_141356620()
    {
        p38 = 0;
        n40 = 0;
        n44 = 0;
        n48 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object_14135BD00
{
    char aData[0x48];

    Object_14135BD00();   // 0x000000014135BD00
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object15_141356620
{
    virtual void* sub_00000001413EADC0(unsigned int nFlags);   // 0x00000001413EADC0
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38
    int n40;                                // 0x40
    int n44;                                // 0x44
    int n48;                                // 0x48
    char unk0x4c[4];

    Object15_141356620()
    {
        p38 = 0;
        n40 = 0;
        n44 = 0;
        n48 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object16_141356620
{
    virtual void* sub_00000001413EB580(unsigned int nFlags);   // 0x00000001413EB580
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34

    Object16_141356620()
    {
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
void sub_0000000141356470();   // 0x0000000141356470

// file-local: the link knew that no pointer reaches a default instance's pointer
static struct IProvider* g_0000000141D21618;   // 0x0000000141D21618
static struct IProvider* g_0000000141D21598;   // 0x0000000141D21598
static struct IProvider* g_0000000141D215B8;   // 0x0000000141D215B8
static struct IProvider* g_0000000141D215E0;   // 0x0000000141D215E0
static struct IProvider* g_0000000141D21610;   // 0x0000000141D21610
static struct IProvider* g_0000000141D215F0;   // 0x0000000141D215F0
static struct IProvider* g_0000000141D21600;   // 0x0000000141D21600
static struct IProvider* g_0000000141D215A8;   // 0x0000000141D215A8
static struct IProvider* g_0000000141D215F8;   // 0x0000000141D215F8
static struct Message_141356470* g_0000000141D21620;   // 0x0000000141D21620
static struct IProvider* g_0000000141D215B0;   // 0x0000000141D215B0
static struct IProvider* g_0000000141D215D0;   // 0x0000000141D215D0
static struct IProvider* g_0000000141D215C0;   // 0x0000000141D215C0
static struct IProvider* g_0000000141D21628;   // 0x0000000141D21628
static struct Message_141356470* g_0000000141D215D8;   // 0x0000000141D215D8
static struct IProvider* g_0000000141D21608;   // 0x0000000141D21608
static struct Message_1413EAA70* default_instance_;   // 0x0000000141D215A0
static struct IProvider* g_0000000141D215C8;   // 0x0000000141D215C8
static struct IProvider* g_0000000141D215E8;   // 0x0000000141D215E8
void protobuf_AddDesc_rpc_external_2fv1_2fcharacter_2eproto();   // 0x0000000141356620

// Points the default instance at the default instances of its message fields.
struct Links1_141356620
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D215D8 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fcharacter_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141D215D8;
    }
};
extern bool g_0000000141E828D4;   // 0x0000000141E828D4

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x0000000141356620
void protobuf_AddDesc_rpc_external_2fv1_2fcharacter_2eproto()
{
    if (g_0000000141E828D4)
        return;
    g_0000000141E828D4 = true;
#line 54 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\character.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 55
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_rpc_external_2fheader_2eproto();
    g_0000000141D21618 = (IProvider*)new Object_141356FA0;
    g_0000000141D21598 = (IProvider*)new Object1_141356620;
    g_0000000141D215B8 = (IProvider*)new Object2_141356620;
    g_0000000141D215E0 = (IProvider*)new Object3_141356620;
    g_0000000141D21610 = (IProvider*)new Object4_141356620;
    g_0000000141D215F0 = (IProvider*)new Object5_141356620;
    g_0000000141D21600 = (IProvider*)new Object_1413586C0;
    g_0000000141D215A8 = (IProvider*)new Object6_141356620;
    g_0000000141D215F8 = (IProvider*)new Object7_141356620;
    g_0000000141D21620 = (Message_141356470*)new Object8_141356620;
    g_0000000141D215B0 = (IProvider*)new Object9_141356620;
    g_0000000141D215D0 = (IProvider*)new Object10_141356620;
    g_0000000141D215C0 = (IProvider*)new Object11_141356620;
    g_0000000141D21628 = (IProvider*)new Object12_141356620;
    g_0000000141D215D8 = (Message_141356470*)new Object13_141356620;
    g_0000000141D21608 = (IProvider*)new Object14_141356620;
    default_instance_ = (Message_1413EAA70*)new Object_14135BD00;
    g_0000000141D215C8 = (IProvider*)new Object15_141356620;
    g_0000000141D215E8 = (IProvider*)new Object16_141356620;
    ((Links1_141356620*)default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570((void (*)())&sub_0000000141356470);
}
