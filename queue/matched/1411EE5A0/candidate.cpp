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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fcontent_handle_types_2eproto();   // 0x00000001411A2280
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x00000001411E5930
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsemantic_version_2eproto();   // 0x0000000141184400
void* sub_00000001411EE100(void* p1, void* p2);   // 0x00000001411EE100
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// file-local: the link knew that no pointer reaches it
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct Object1_1411EE5A0
{
    virtual void* sub_00000001411EEDD0(unsigned int nFlags);   // 0x00000001411EEDD0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object1_1411EE5A0()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p18 = g_0000000141CFBD30;
        p20 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object2_1411EE5A0
{
    virtual void* sub_00000001411EF690(unsigned int nFlags);   // 0x00000001411EF690
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    bool b28;                                // 0x28
    char unk0x29[3];
    int n2C;                                // 0x2C
    void* p30;                                // 0x30

    Object2_1411EE5A0()
    {
        p08 = 0;
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        b28 = 1;
        n2C = 0;
        p30 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object3_1411EE5A0
{
    virtual void* sub_00000001411F04A0(unsigned int nFlags);   // 0x00000001411F04A0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    char unk0x2c[4];

    Object3_1411EE5A0()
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
struct Object_1411F08F0
{
    char aData[0x60];

    Object_1411F08F0();   // 0x00000001411F08F0
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object4_1411EE5A0
{
    virtual void* sub_00000001411F1C10(unsigned int nFlags);   // 0x00000001411F1C10
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C

    Object4_1411EE5A0()
    {
        p08 = 0;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object5_1411EE5A0
{
    virtual void* sub_00000001411F20F0(unsigned int nFlags);   // 0x00000001411F20F0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    char unk0x28[8];
    void* p30;                                // 0x30
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    char unk0x44[4];
    void* p48;                                // 0x48
    int n50;                                // 0x50
    int n54;                                // 0x54
    int n58;                                // 0x58
    char unk0x5c[4];
    void* p60;                                // 0x60
    int n68;                                // 0x68
    int n6C;                                // 0x6C
    int n70;                                // 0x70
    char unk0x74[4];

    Object5_1411EE5A0()
    {
        p08 = 0;
        p18 = 0;
        n20 = 0;
        n24 = 0;
        p30 = 0;
        n38 = 0;
        n3C = 0;
        n40 = 0;
        p48 = 0;
        n50 = 0;
        n54 = 0;
        n58 = 0;
        p60 = 0;
        n68 = 0;
        n6C = 0;
        n70 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object6_1411EE5A0
{
    virtual void* sub_00000001411F2C30(unsigned int nFlags);   // 0x00000001411F2C30
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    char unk0x28[8];

    Object6_1411EE5A0()
    {
        p08 = 0;
        p18 = 0;
        n20 = 0;
        n24 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object7_1411EE5A0
{
    virtual void* sub_00000001411F31B0(unsigned int nFlags);   // 0x00000001411F31B0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    bool b38;                                // 0x38
    char unk0x39[7];

    Object7_1411EE5A0()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p20 = g_0000000141CFBD30;
        p30 = g_0000000141CFBD30;
        p18 = 0;
        b38 = 0;
        p28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object8_1411EE5A0
{
    virtual void* sub_00000001411F3CD0(unsigned int nFlags);   // 0x00000001411F3CD0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object8_1411EE5A0()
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
struct Object9_1411EE5A0
{
    virtual void* sub_00000001411F4310(unsigned int nFlags);   // 0x00000001411F4310
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    char unk0x1c[4];

    Object9_1411EE5A0()
    {
        p08 = 0;
        nCachedSize = 0;
        n18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object10_1411EE5A0
{
    virtual void* sub_00000001411F4560(unsigned int nFlags);   // 0x00000001411F4560
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    char unk0x24[4];

    Object10_1411EE5A0()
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
struct Object11_1411EE5A0
{
    virtual void* sub_00000001411F4860(unsigned int nFlags);   // 0x00000001411F4860
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14

    Object11_1411EE5A0()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
void sub_00000001411EE380();   // 0x00000001411EE380

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001416FD260[];   // 0x00000001416FD260
static void* default_instance_;   // 0x0000000141D21098
static struct Owner_1411F0400* g_0000000141D210A0;   // 0x0000000141D210A0
// iblis: differs the unit has several default instances
static void* g_0000000141D21068;   // 0x0000000141D21068
static struct Parent_1411F1B20* g_0000000141D210A8;   // 0x0000000141D210A8
// iblis: differs the unit has several default instances
static void* g_0000000141D21080;   // 0x0000000141D21080
static void* g_0000000141D21060;   // 0x0000000141D21060
static void* g_0000000141D21058;   // 0x0000000141D21058
static struct Defaults_1411F3C60* g_0000000141D21078;   // 0x0000000141D21078
// iblis: differs the unit has several default instances
static void* g_0000000141D21090;   // 0x0000000141D21090
static void* g_0000000141D21070;   // 0x0000000141D21070
static void* g_0000000141D21050;   // 0x0000000141D21050
static void* g_0000000141D21088;   // 0x0000000141D21088
static void* g_0000000141CEDC60;   // 0x0000000141D20C30
static struct Deletable_00000001411E57C0* g_0000000141D21030;   // 0x0000000141D21030
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();   // 0x00000001411EE5A0

// Points the default instance at the default instances of its message fields.
struct Links1_1411EE5A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141CEDC60 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsemantic_version_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141CEDC60;
        if (g_0000000141CEDC60 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsemantic_version_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141CEDC60;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1411EE5A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D21030 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D21030;
        if (g_0000000141D21060 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D21060;
        if (default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        *(void**)((char*)this + 0x30) = (void*)default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1411EE5A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D21030 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D21030;
        if (g_0000000141D21030 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D21030;
        if (g_0000000141D21058 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141D21058;
        if (g_0000000141D21068 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141D21068;
        if (g_0000000141D21068 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        *(void**)((char*)this + 0x48) = (void*)g_0000000141D21068;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_1411EE5A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D21030 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141D21030;
    }
};
extern bool g_0000000141E8283F;   // 0x0000000141E8283F

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x00000001411EE5A0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto()
{
    if (g_0000000141E8283F)
        return;
    g_0000000141E8283F = true;
#line 355 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\connection_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 356
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fcontent_handle_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsemantic_version_2eproto();
    sub_0000000140A06B30(g_00000001416FD260, 2822);
    InternalRegisterGeneratedFile("bgs/low/pb/client/connection_service.proto", (void (*)(void*, void*))&sub_00000001411EE100);
    default_instance_ = (void*)new Object1_1411EE5A0;
    g_0000000141D210A0 = (Owner_1411F0400*)new Object2_1411EE5A0;
    g_0000000141D21068 = (void*)new Object3_1411EE5A0;
    g_0000000141D210A8 = (Parent_1411F1B20*)new Object_1411F08F0;
    g_0000000141D21080 = (void*)new Object4_1411EE5A0;
    g_0000000141D21060 = (void*)new Object5_1411EE5A0;
    g_0000000141D21058 = (void*)new Object6_1411EE5A0;
    g_0000000141D21078 = (Defaults_1411F3C60*)new Object7_1411EE5A0;
    g_0000000141D21090 = (void*)new Object8_1411EE5A0;
    g_0000000141D21070 = (void*)new Object9_1411EE5A0;
    g_0000000141D21050 = (void*)new Object10_1411EE5A0;
    g_0000000141D21088 = (void*)new Object11_1411EE5A0;
    ((Links1_1411EE5A0*)default_instance_)->InitAsDefaultInstance();
    ((Links2_1411EE5A0*)g_0000000141D210A0)->InitAsDefaultInstance();
    ((Links3_1411EE5A0*)g_0000000141D210A8)->InitAsDefaultInstance();
    ((Links4_1411EE5A0*)g_0000000141D21078)->InitAsDefaultInstance();
    sub_00000001409F2570((void (*)())&sub_00000001411EE380);
}
