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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x00000001411E5930
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto();   // 0x000000014121B920
void* sub_00000001411319A0(void* p1, void* p2);   // 0x00000001411319A0
// file-local: the link knew that no pointer reaches it
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct Object_141132F10
{
    char aData[0x60];

    Object_141132F10();   // 0x0000000141132F10
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct Object1_1411321F0
{
    virtual void* sub_0000000141134780(unsigned int nFlags);   // 0x0000000141134780
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    char unk0x24[4];

    Object1_1411321F0()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p18 = g_0000000141CFBD30;
        n20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object2_1411321F0
{
    virtual void* sub_0000000141134A80(unsigned int nFlags);   // 0x0000000141134A80
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object2_1411321F0()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p28 = g_0000000141CFBD30;
        p18 = 0;
        p20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object3_1411321F0
{
    virtual void* sub_00000001411353A0(unsigned int nFlags);   // 0x00000001411353A0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object3_1411321F0()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p20 = g_0000000141CFBD30;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object4_1411321F0
{
    virtual void* sub_0000000141135D00(unsigned int nFlags);   // 0x0000000141135D00
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    bool b28;                                // 0x28
    char unk0x29[7];

    Object4_1411321F0()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p20 = g_0000000141CFBD30;
        p18 = 0;
        b28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object5_1411321F0
{
    virtual void* sub_00000001411365C0(unsigned int nFlags);   // 0x00000001411365C0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char unk0x34[4];
    int n38;                                // 0x38
    char unk0x3c[4];

    Object5_1411321F0()
    {
        p08 = 0;
        p20 = 0;
        n28 = 0;
        n2C = 0;
        n30 = 0;
        nCachedSize = 0;
        p18 = 0;
        n38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object6_1411321F0
{
    virtual void* sub_0000000141136ED0(unsigned int nFlags);   // 0x0000000141136ED0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    char unk0x2c[4];

    Object6_1411321F0()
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
struct Object7_1411321F0
{
    virtual void* sub_0000000141137320(unsigned int nFlags);   // 0x0000000141137320
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    char unk0x2c[4];

    Object7_1411321F0()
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
struct Object8_1411321F0
{
    virtual void* sub_0000000141137580(unsigned int nFlags);   // 0x0000000141137580
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    bool b20;                                // 0x20
    char unk0x21[7];

    Object8_1411321F0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        b20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object9_1411321F0
{
    virtual void* sub_0000000141137BE0(unsigned int nFlags);   // 0x0000000141137BE0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object9_1411321F0()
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
struct Object10_1411321F0
{
    virtual void* sub_0000000141138370(unsigned int nFlags);   // 0x0000000141138370
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object10_1411321F0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object11_1411321F0
{
    virtual void* sub_0000000141138900(unsigned int nFlags);   // 0x0000000141138900
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object11_1411321F0()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p18 = g_0000000141CFBD30;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object12_1411321F0
{
    virtual void* sub_0000000141138BF0(unsigned int nFlags);   // 0x0000000141138BF0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object12_1411321F0()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p18 = g_0000000141CFBD30;
        p20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object13_1411321F0
{
    virtual void* sub_00000001411392E0(unsigned int nFlags);   // 0x00000001411392E0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object13_1411321F0()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p18 = g_0000000141CFBD30;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object14_1411321F0
{
    virtual void* sub_00000001411395D0(unsigned int nFlags);   // 0x00000001411395D0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object14_1411321F0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object15_1411321F0
{
    virtual void* sub_0000000141139A10(unsigned int nFlags);   // 0x0000000141139A10
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object15_1411321F0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object16_1411321F0
{
    virtual void* sub_000000014113A100(unsigned int nFlags);   // 0x000000014113A100
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    int n38;                                // 0x38
    char unk0x3c[4];

    Object16_1411321F0()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p20 = g_0000000141CFBD30;
        p28 = g_0000000141CFBD30;
        p30 = g_0000000141CFBD30;
        p18 = 0;
        n38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object17_1411321F0
{
    virtual void* sub_000000014113AD30(unsigned int nFlags);   // 0x000000014113AD30
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object17_1411321F0()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p20 = g_0000000141CFBD30;
        p18 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object18_1411321F0
{
    virtual void* sub_000000014113B6C0(unsigned int nFlags);   // 0x000000014113B6C0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    char unk0x2c[4];

    Object18_1411321F0()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p20 = g_0000000141CFBD30;
        p18 = 0;
        n28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object19_1411321F0
{
    virtual void* sub_000000014113BF80(unsigned int nFlags);   // 0x000000014113BF80
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object19_1411321F0()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p20 = g_0000000141CFBD30;
        p18 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object20_1411321F0
{
    virtual void* sub_000000014113C910(unsigned int nFlags);   // 0x000000014113C910
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    int n38;                                // 0x38
    char unk0x3c[4];

    Object20_1411321F0()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p20 = g_0000000141CFBD30;
        p18 = 0;
        n38 = 0;
        p28 = 0;
        p30 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object21_1411321F0
{
    virtual void* sub_000000014113D350(unsigned int nFlags);   // 0x000000014113D350
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    char unk0x2c[4];

    Object21_1411321F0()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p20 = g_0000000141CFBD30;
        p18 = 0;
        n28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
void sub_0000000141131E10();   // 0x0000000141131E10

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001416E2B60[];   // 0x00000001416E2B60
static struct Message* default_instance_;   // 0x0000000141D208B8
static void* g_0000000141D208A0;   // 0x0000000141D208A0
static struct Message* g_0000000141D208A8;   // 0x0000000141D208A8
// iblis: differs the unit has several default instances
static struct Message* g_0000000141D208D8;   // 0x0000000141D208D8
// iblis: differs the unit has several default instances
static struct Message* g_0000000141D208B0;   // 0x0000000141D208B0
// iblis: differs the unit has several default instances
static struct Default_141136E20* g_0000000141D208E0;   // 0x0000000141D208E0
// iblis: differs the unit has several default instances
static void* g_0000000141D208C8;   // 0x0000000141D208C8
static void* g_0000000141D208F8;   // 0x0000000141D208F8
static struct Message* g_0000000141D208E8;   // 0x0000000141D208E8
// iblis: differs the unit has several default instances
static void* g_0000000141D20880;   // 0x0000000141D20880
// iblis: differs the unit has several default instances
static struct Message* g_0000000141D208F0;   // 0x0000000141D208F0
// iblis: differs the unit has several default instances
static void* g_0000000141D20910;   // 0x0000000141D20910
static void* RefreshSessionKeyRequest_default_instance_;   // 0x0000000141D20900
static void* g_0000000141D208D0;   // 0x0000000141D208D0
static struct Message* g_0000000141D20890;   // 0x0000000141D20890
// iblis: differs the unit has several default instances
static struct Message* g_0000000141D20908;   // 0x0000000141D20908
// iblis: differs the unit has several default instances
static struct Message* g_0000000141D20920;   // 0x0000000141D20920
// iblis: differs the unit has several default instances
static struct Message* g_0000000141D20928;   // 0x0000000141D20928
// iblis: differs the unit has several default instances
static struct Message* g_0000000141D20888;   // 0x0000000141D20888
// iblis: differs the unit has several default instances
static struct Message* g_0000000141D20898;   // 0x0000000141D20898
// iblis: differs the unit has several default instances
static struct Message* g_0000000141D20918;   // 0x0000000141D20918
// iblis: differs the unit has several default instances
static struct Message* g_0000000141D208C0;   // 0x0000000141D208C0
// iblis: differs the unit has several default instances
static void* g_0000000141D20718;   // 0x0000000141D20718
// iblis: differs the unit has several default instances
static void* g_141D21250;   // 0x0000000141D21250
static void* g_0000000141D206E8;   // 0x0000000141D206E8
static struct Msg_000000014121D600* g_0000000141D21248;   // 0x0000000141D21248
// iblis: differs the unit has several default instances
static struct Defaults_14121ED80* g_0000000141D21230;   // 0x0000000141D21230
// iblis: differs the unit has several default instances
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();   // 0x00000001411321F0

// Points the default instance at the default instances of its message fields.
struct Links1_1411321F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20718 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20718;
        if (g_141D21250 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto();
        *(void**)((char*)this + 0x48) = (void*)g_141D21250;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1411321F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20718 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20718;
        if (g_141D21250 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_141D21250;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1411321F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20718 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20718;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_1411321F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_1411321F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_1411321F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links7_1411321F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (g_0000000141D21248 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D21248;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links8_1411321F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links9_1411321F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links10_1411321F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D21230 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D21230;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links11_1411321F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20718 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20718;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links12_1411321F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20718 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20718;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links13_1411321F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20718 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20718;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links14_1411321F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20718 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20718;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links15_1411321F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20718 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20718;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links16_1411321F0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20718 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20718;
    }
};
extern bool g_0000000141E827F4;   // 0x0000000141E827F4

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x00000001411321F0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto()
{
    if (g_0000000141E827F4)
        return;
    g_0000000141E827F4 = true;
#line 588 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\session_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 589
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto();
    sub_0000000140A06B30(g_00000001416E2B60, 5475);
    InternalRegisterGeneratedFile("bgs/low/pb/client/session_service.proto", (void (*)(void*, void*))&sub_00000001411319A0);
    default_instance_ = (Message*)new Object_141132F10;
    g_0000000141D208A0 = (void*)new Object1_1411321F0;
    g_0000000141D208A8 = (Message*)new Object2_1411321F0;
    g_0000000141D208D8 = (Message*)new Object3_1411321F0;
    g_0000000141D208B0 = (Message*)new Object4_1411321F0;
    g_0000000141D208E0 = (Default_141136E20*)new Object5_1411321F0;
    g_0000000141D208C8 = (void*)new Object6_1411321F0;
    g_0000000141D208F8 = (void*)new Object7_1411321F0;
    g_0000000141D208E8 = (Message*)new Object8_1411321F0;
    g_0000000141D20880 = (void*)new Object9_1411321F0;
    g_0000000141D208F0 = (Message*)new Object10_1411321F0;
    g_0000000141D20910 = (void*)new Object11_1411321F0;
    RefreshSessionKeyRequest_default_instance_ = (void*)new Object12_1411321F0;
    g_0000000141D208D0 = (void*)new Object13_1411321F0;
    g_0000000141D20890 = (Message*)new Object14_1411321F0;
    g_0000000141D20908 = (Message*)new Object15_1411321F0;
    g_0000000141D20920 = (Message*)new Object16_1411321F0;
    g_0000000141D20928 = (Message*)new Object17_1411321F0;
    g_0000000141D20888 = (Message*)new Object18_1411321F0;
    g_0000000141D20898 = (Message*)new Object19_1411321F0;
    g_0000000141D20918 = (Message*)new Object20_1411321F0;
    g_0000000141D208C0 = (Message*)new Object21_1411321F0;
    ((Links1_1411321F0*)default_instance_)->InitAsDefaultInstance();
    ((Links2_1411321F0*)g_0000000141D208A8)->InitAsDefaultInstance();
    ((Links3_1411321F0*)g_0000000141D208D8)->InitAsDefaultInstance();
    ((Links4_1411321F0*)g_0000000141D208B0)->InitAsDefaultInstance();
    ((Links5_1411321F0*)g_0000000141D208E0)->InitAsDefaultInstance();
    ((Links6_1411321F0*)g_0000000141D208E8)->InitAsDefaultInstance();
    ((Links7_1411321F0*)g_0000000141D20880)->InitAsDefaultInstance();
    ((Links8_1411321F0*)g_0000000141D208F0)->InitAsDefaultInstance();
    ((Links9_1411321F0*)g_0000000141D20890)->InitAsDefaultInstance();
    ((Links10_1411321F0*)g_0000000141D20908)->InitAsDefaultInstance();
    ((Links11_1411321F0*)g_0000000141D20920)->InitAsDefaultInstance();
    ((Links12_1411321F0*)g_0000000141D20928)->InitAsDefaultInstance();
    ((Links13_1411321F0*)g_0000000141D20888)->InitAsDefaultInstance();
    ((Links14_1411321F0*)g_0000000141D20898)->InitAsDefaultInstance();
    ((Links15_1411321F0*)g_0000000141D20918)->InitAsDefaultInstance();
    ((Links16_1411321F0*)g_0000000141D208C0)->InitAsDefaultInstance();
    sub_00000001409F2570((void (*)())&sub_0000000141131E10);
}
