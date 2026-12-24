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
struct ExtensionInfo_ProtoMerge
{
    unsigned char type;                     // 0x00
    bool is_repeated;                       // 0x01
    bool is_packed;                         // 0x02
    const void* message_prototype;          // 0x08
    const void* pUnused;                    // 0x10
    const void* descriptor;                 // 0x18

    ExtensionInfo_ProtoMerge(unsigned char nType, bool bRepeated, bool bPacked)
        : type(nType), is_repeated(bRepeated), is_packed(bPacked), descriptor(nullptr)
    {
    }
};
void sub_0000000140A2F530(const void* pContainingType, int nNumber, ExtensionInfo_ProtoMerge tInfo);   // 0x0000000140A2F530
// google::protobuf::internal::ExtensionSet::RegisterMessageExtension, inlined by the link.
__forceinline void RegisterMessageExtension(const void* pContainingType, int nNumber, unsigned char nType, bool bRepeated,
    bool bPacked, const void* pPrototype)
{
    GOOGLE_CHECK(nType == 11 || nType == 10);
    ExtensionInfo_ProtoMerge tInfo(nType, bRepeated, bPacked);
    tInfo.message_prototype = pPrototype;
    sub_0000000140A2F530(pContainingType, nNumber, tInfo);
}
void sub_0000000140A06B30(const void* pEncoded, int nSize);   // 0x0000000140A06B30
void* sub_00000001409F0070();   // 0x00000001409F0070
void sub_00000001409F0110(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x00000001409F0110
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_00000001409F0070();
    sub_00000001409F0110(pFactory, szFile, pfnRegister);
}
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();   // 0x0000000141112C40
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();   // 0x0000000141140B80
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto();   // 0x00000001412132A0
void* sub_000000014110E1D0(void* pArg1, void* pArg2);   // 0x000000014110E1D0
struct Object1_14110E470
{
    virtual void* sub_000000014110EAA0(unsigned int nFlags);   // 0x000000014110EAA0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    char unk0x24[4];

    Object1_14110E470()
    {
        p08 = 0;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object2_14110E470
{
    virtual void* sub_000000014110ECF0(unsigned int nFlags);   // 0x000000014110ECF0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    void* p20;                                // 0x20
    int n28;                                // 0x28
    char unk0x2c[4];

    Object2_14110E470()
    {
        p08 = 0;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        n28 = 0;
        p20 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object3_14110E470
{
    virtual void* sub_000000014110F5A0(unsigned int nFlags);   // 0x000000014110F5A0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20

    Object3_14110E470()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = 0;
        p20 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object4_14110E470
{
    virtual void* sub_000000014110FF60(unsigned int nFlags);   // 0x000000014110FF60
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    int n20;                                // 0x20
    char unk0x24[4];

    Object4_14110E470()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = 0;
        n20 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object5_14110E470
{
    virtual void* sub_00000001411108F0(unsigned int nFlags);   // 0x00000001411108F0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char unk0x34[4];

    Object5_14110E470()
    {
        p08 = 0;
        p20 = 0;
        n28 = 0;
        n2C = 0;
        n30 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object6_14110E470
{
    virtual void* sub_0000000141111070(unsigned int nFlags);   // 0x0000000141111070
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char unk0x34[4];
    bool b38;                                // 0x38
    char unk0x39[7];

    Object6_14110E470()
    {
        p08 = 0;
        p20 = 0;
        n28 = 0;
        n2C = 0;
        n30 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = 0;
        b38 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
// google::protobuf::internal::ExtensionIdentifier: a field number and the default value.
struct Object7_14110E470
{
    int number_;                            // 0x00
    const void* default_value_;             // 0x08

    Object7_14110E470(int number, const void* default_value) : number_(number), default_value_(default_value) {}
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
void sub_000000014110E320();   // 0x000000014110E320

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001416DECC0[];   // 0x00000001416DECC0
static void* g_0000000141D20730;   // 0x0000000141D20730
static void* g_0000000141D20738;   // 0x0000000141D20738
static void* default_instance_;   // 0x0000000141D20720
static struct Owner_194F40* g_0000000141D20750;   // 0x0000000141D20750
// iblis: differs the unit has several default instances
static struct Message141195680* g_0000000141D20748;   // 0x0000000141D20748
// iblis: differs the unit has several default instances
static struct Message141195EF0* g_0000000141D20728;   // 0x0000000141D20728
// iblis: differs the unit has several default instances
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto();   // 0x000000014110E470
// The message's default instance, registering the file first when needed.
inline const void* DefaultInstance7_14110E470()
{
    if (g_0000000141D20728 == nullptr)
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto();
    return g_0000000141D20728;
}
static void* g_0000000141D20740;   // 0x0000000141D20740
static struct Deletable_0000000141112BA0* g_0000000141D20760;   // 0x0000000141D20760
// iblis: differs the unit has several default instances
static struct Deletable_0000000141140B10* g_0000000141D20958;   // 0x0000000141D20958
static void* g_141D21208;   // 0x0000000141D21208
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141D21208()
{
    if (g_141D21208 == nullptr)
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto();
    return g_141D21208;
}
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141D20728()
{
    if (g_0000000141D20728 == nullptr)
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto();
    return g_0000000141D20728;
}

// Points the default instance at the default instances of its message fields.
struct Links1_14110E470
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20738 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20738;
        if (g_0000000141D20760 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D20760;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_14110E470
{
    __forceinline void InitAsDefaultInstance()
    {
        if (default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_14110E470
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_14110E470
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
    }
};
extern bool g_0000000141E827F0;   // 0x0000000141E827F0

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x000000014110E470
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto()
{
    if (g_0000000141E827F0)
        return;
    g_0000000141E827F0 = true;
#line 210 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\presence_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 211
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto();
    sub_0000000140A06B30(g_00000001416DECC0, 999);
    InternalRegisterGeneratedFile("bgs/low/pb/client/presence_types.proto", (void (*)(void*, void*))&sub_000000014110E1D0);
    g_0000000141D20730 = (void*)new Object1_14110E470;
    g_0000000141D20738 = (void*)new Object2_14110E470;
    default_instance_ = (void*)new Object3_14110E470;
    g_0000000141D20750 = (Owner_194F40*)new Object4_14110E470;
    g_0000000141D20748 = (Message141195680*)new Object5_14110E470;
    g_0000000141D20728 = (Message141195EF0*)new Object6_14110E470;
    g_0000000141D20740 = (void*)new Object7_14110E470(0x65, DefaultInstance7_14110E470());
    ((Links1_14110E470*)default_instance_)->InitAsDefaultInstance();
    ((Links2_14110E470*)g_0000000141D20750)->InitAsDefaultInstance();
    ((Links3_14110E470*)g_0000000141D20748)->InitAsDefaultInstance();
    ((Links4_14110E470*)g_0000000141D20728)->InitAsDefaultInstance();
    RegisterMessageExtension(DefaultInstance_141D21208(), 101, 11, false, false, DefaultInstance_141D20728());
    sub_00000001409F2570((void (*)())&sub_000000014110E320);
}
