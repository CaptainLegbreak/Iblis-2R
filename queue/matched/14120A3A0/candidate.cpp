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
void sub_0000000140A1B980();   // 0x0000000140A1B980
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();   // 0x000000014123E3C0
void* sub_0000000141209F40(void* pArg1, void* pArg2);   // 0x0000000141209F40
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// file-local: the link knew that no pointer reaches it
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct Object1_14120A3A0
{
    virtual void* sub_000000014120AE30(unsigned int nFlags);   // 0x000000014120AE30
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    bool b1C;                                // 0x1C
    bool b1D;                                // 0x1D
    bool b1E;                                // 0x1E
    char unk0x1f[1];
    void* p20;                                // 0x20

    Object1_14120A3A0()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        p20 = pEmpty;
        n14 = 0;
        n18 = 1;
        b1C = 0;
        b1D = 0;
        b1E = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object2_14120A3A0
{
    virtual void* sub_000000014120B890(unsigned int nFlags);   // 0x000000014120B890
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    char unk0x18[8];
    unsigned int aOneofCase[1];                      // 0x20
    char unk0x24[4];

    Object2_14120A3A0()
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
struct Object3_14120A3A0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38

    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object4_14120A3A0
{
    virtual void* sub_000000014120C6E0(unsigned int nFlags);   // 0x000000014120C6E0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    bool b20;                                // 0x20
    char unk0x21[15];
    unsigned int aOneofCase[1];                      // 0x30
    char unk0x34[4];

    Object4_14120A3A0()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = 0;
        b20 = 0;
        aOneofCase[0] = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
// a message's oneof defaults: value-initialised
struct Object5_14120A3A0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28

    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object6_14120A3A0
{
    virtual void* sub_000000014120D360(unsigned int nFlags);   // 0x000000014120D360
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C

    Object6_14120A3A0()
    {
        p08 = 0;
        p20 = 0;
        n28 = 0;
        n2C = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object7_14120A3A0
{
    virtual void* sub_000000014120DD90(unsigned int nFlags);   // 0x000000014120DD90
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C

    Object7_14120A3A0()
    {
        p08 = 0;
        p20 = 0;
        n28 = 0;
        n2C = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object8_14120A3A0
{
    virtual void* sub_000000014120E450(unsigned int nFlags);   // 0x000000014120E450
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C

    Object8_14120A3A0()
    {
        p08 = 0;
        p20 = 0;
        n28 = 0;
        n2C = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object9_14120A3A0
{
    virtual void* sub_000000014120EC40(unsigned int nFlags);   // 0x000000014120EC40
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char unk0x34[4];

    Object9_14120A3A0()
    {
        p08 = 0;
        p20 = 0;
        n28 = 0;
        n2C = 0;
        n30 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object10_14120A3A0
{
    virtual void* sub_000000014120F360(unsigned int nFlags);   // 0x000000014120F360
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    bool b18;                                // 0x18
    char unk0x19[3];
    int n1C;                                // 0x1C

    Object10_14120A3A0()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        b18 = 0;
        n1C = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object11_14120A3A0
{
    virtual void* sub_000000014120F980(unsigned int nFlags);   // 0x000000014120F980
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    bool b18;                                // 0x18
    char unk0x19[7];

    Object11_14120A3A0()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        b18 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
// google::protobuf::internal::ExtensionIdentifier: a field number and the default value.
struct Object12_14120A3A0
{
    int number_;                            // 0x00
    const void* default_value_;             // 0x08

    Object12_14120A3A0(int number, const void* default_value) : number_(number), default_value_(default_value) {}
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
// google::protobuf::internal::ExtensionIdentifier: a field number and the default value.
struct Object13_14120A3A0
{
    int number_;                            // 0x00
    const void* default_value_;             // 0x08

    Object13_14120A3A0(int number, const void* default_value) : number_(number), default_value_(default_value) {}
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
void sub_000000014120A120();   // 0x000000014120A120

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_0000000141700E90[];   // 0x0000000141700E90
static struct IProvider* BGSFieldOptions_default_instance_;   // 0x0000000141D21170
static struct IProvider* g_141D211A8;   // 0x0000000141D211A8
static struct IProvider* g_0000000141E78920;   // 0x0000000141E78920
static struct IProvider* default_instance_;   // 0x0000000141D21198
static struct IProvider* g_0000000141E788E0;   // 0x0000000141E788E0
static struct Message* g_0000000141D21190;   // 0x0000000141D21190
// iblis: differs the unit has several default instances
static struct Message_14120E1A0* g_0000000141D211B8;   // 0x0000000141D211B8
// iblis: differs the unit has several default instances
static struct IProvider* g_0000000141D21188;   // 0x0000000141D21188
// iblis: differs the unit has several default instances
static struct IProvider* g_0000000141D211A0;   // 0x0000000141D211A0
// iblis: differs the unit has several default instances
static struct IProvider* g_141D211C0;   // 0x0000000141D211C0
static struct IProvider* g_141D211B0;   // 0x0000000141D211B0
static struct IProvider* g_0000000141CFBDF8;   // 0x0000000141CFBDF8
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();   // 0x000000014120A3A0
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141CFBDF8()
{
    if (g_0000000141CFBDF8 == nullptr)
        sub_0000000140A1B980();
    return g_0000000141CFBDF8;
}
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141D21170()
{
    if (BGSFieldOptions_default_instance_ == nullptr)
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
    return BGSFieldOptions_default_instance_;
}
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141D211A8()
{
    if (g_141D211A8 == nullptr)
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
    return g_141D211A8;
}
// The message's default instance, registering the file first when needed.
inline const void* DefaultInstance12_14120A3A0()
{
    if (BGSFieldOptions_default_instance_ == nullptr)
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
    return BGSFieldOptions_default_instance_;
}
static struct IProvider* g_0000000141D21180;   // 0x0000000141D21180
// The message's default instance, registering the file first when needed.
inline const void* DefaultInstance13_14120A3A0()
{
    if (g_141D211A8 == nullptr)
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
    return g_141D211A8;
}
static struct IProvider* g_0000000141D21178;   // 0x0000000141D21178
static struct Deletable_000000014123E320* g_0000000141D21360;   // 0x0000000141D21360
static struct Deletable_000000014123E320* g_0000000141D21358;   // 0x0000000141D21358
static struct Deletable_000000014123E320* g_0000000141D21368;   // 0x0000000141D21368

// Points the message's oneof defaults at the default instances of its fields.
struct Links1_14120A3A0
{
    __forceinline static void InitAsDefaultInstance()
    {
        if (g_0000000141D21190 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141E78920 + 0x0) = (void*)g_0000000141D21190;
        if (g_0000000141D211B8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141E78920 + 0x8) = (void*)g_0000000141D211B8;
        if (g_0000000141D21188 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141E78920 + 0x10) = (void*)g_0000000141D21188;
        if (g_0000000141D211A0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141E78920 + 0x18) = (void*)g_0000000141D211A0;
        if (default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141E78920 + 0x20) = (void*)default_instance_;
        if (g_141D211B0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141E78920 + 0x28) = (void*)g_141D211B0;
        if (g_141D211C0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141E78920 + 0x30) = (void*)g_141D211C0;
        if (g_0000000141D211A0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141E78920 + 0x38) = (void*)g_0000000141D211A0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_14120A3A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D21360 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D21360;
    }
};

// Points the message's oneof defaults at the default instances of its fields.
struct Links3_14120A3A0
{
    __forceinline static void InitAsDefaultInstance()
    {
        if (g_0000000141D21190 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141E788E0 + 0x0) = (void*)g_0000000141D21190;
        if (g_0000000141D211B8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141E788E0 + 0x8) = (void*)g_0000000141D211B8;
        if (g_0000000141D21188 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141E788E0 + 0x10) = (void*)g_0000000141D21188;
        if (g_0000000141D211A0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141E788E0 + 0x18) = (void*)g_0000000141D211A0;
        if (g_141D211C0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141E788E0 + 0x20) = (void*)g_141D211C0;
        if (g_0000000141D211A0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141E788E0 + 0x28) = (void*)g_0000000141D211A0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_14120A3A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D21358 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D21358;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_14120A3A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D21360 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D21360;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_14120A3A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D21368 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D21368;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links7_14120A3A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D21360 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D21360;
    }
};
extern bool g_0000000141E82884;   // 0x0000000141E82884

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x000000014120A3A0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto()
{
    if (g_0000000141E82884)
        return;
    g_0000000141E82884 = true;
#line 316 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\global_extensions\\field_options.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 317
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    sub_0000000140A1B980();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();
    sub_0000000140A06B30(g_0000000141700E90, 2054);
    InternalRegisterGeneratedFile("bgs/low/pb/client/global_extensions/field_options.proto", (void (*)(void*, void*))&sub_0000000141209F40);
    BGSFieldOptions_default_instance_ = (IProvider*)new Object1_14120A3A0;
    g_141D211A8 = (IProvider*)new Object2_14120A3A0;
    g_0000000141E78920 = (IProvider*)new Object3_14120A3A0();
    default_instance_ = (IProvider*)new Object4_14120A3A0;
    g_0000000141E788E0 = (IProvider*)new Object5_14120A3A0();
    g_0000000141D21190 = (Message*)new Object6_14120A3A0;
    g_0000000141D211B8 = (Message_14120E1A0*)new Object7_14120A3A0;
    g_0000000141D21188 = (IProvider*)new Object8_14120A3A0;
    g_0000000141D211A0 = (IProvider*)new Object9_14120A3A0;
    g_141D211C0 = (IProvider*)new Object10_14120A3A0;
    g_141D211B0 = (IProvider*)new Object11_14120A3A0;
    RegisterMessageExtension(DefaultInstance_141CFBDF8(), 90000, 11, false, false, DefaultInstance_141D21170());
    RegisterMessageExtension(DefaultInstance_141CFBDF8(), 90001, 11, false, false, DefaultInstance_141D211A8());
    g_0000000141D21180 = (IProvider*)new Object12_14120A3A0(0x15f90, DefaultInstance12_14120A3A0());
    g_0000000141D21178 = (IProvider*)new Object13_14120A3A0(0x15f91, DefaultInstance13_14120A3A0());
    Links1_14120A3A0::InitAsDefaultInstance();
    ((Links2_14120A3A0*)default_instance_)->InitAsDefaultInstance();
    Links3_14120A3A0::InitAsDefaultInstance();
    ((Links4_14120A3A0*)g_0000000141D21190)->InitAsDefaultInstance();
    ((Links5_14120A3A0*)g_0000000141D211B8)->InitAsDefaultInstance();
    ((Links6_14120A3A0*)g_0000000141D21188)->InitAsDefaultInstance();
    ((Links7_14120A3A0*)g_0000000141D211A0)->InitAsDefaultInstance();
    sub_00000001409F2570((void (*)())&sub_000000014120A120);
}
