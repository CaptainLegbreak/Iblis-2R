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
void sub_0000000140AA9380(const void* pContainingType, int nNumber, ExtensionInfo_ProtoMerge tInfo);   // 0x0000000140AA9380
// google::protobuf::internal::ExtensionSet::RegisterMessageExtension, inlined by the link.
__forceinline void RegisterMessageExtension(const void* pContainingType, int nNumber, unsigned char nType, bool bRepeated,
    bool bPacked, const void* pPrototype)
{
    GOOGLE_CHECK(nType == 11 || nType == 10);
    ExtensionInfo_ProtoMerge tInfo(nType, bRepeated, bPacked);
    tInfo.message_prototype = pPrototype;
    sub_0000000140AA9380(pContainingType, nNumber, tInfo);
}
void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}
void sub_0000000140A956B0();   // 0x0000000140A956B0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();   // 0x00000001412C2F10
void* sub_000000014128EA90(void* pArg1, void* pArg2);   // 0x000000014128EA90
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// file-local: the link knew that no pointer reaches it
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct Object1_14128EEF0
{
    virtual void* sub_000000014128F980(unsigned int nFlags);   // 0x000000014128F980
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    bool b1C;                                // 0x1C
    bool b1D;                                // 0x1D
    bool b1E;                                // 0x1E
    char unk0x1f[1];
    void* p20;                                // 0x20

    Object1_14128EEF0()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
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
struct Object2_14128EEF0
{
    virtual void* sub_00000001412903E0(unsigned int nFlags);   // 0x00000001412903E0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    char unk0x18[8];
    unsigned int aOneofCase[1];                      // 0x20
    char unk0x24[4];

    Object2_14128EEF0()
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
struct Object3_14128EEF0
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
struct Object4_14128EEF0
{
    virtual void* sub_0000000141291230(unsigned int nFlags);   // 0x0000000141291230
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    bool b20;                                // 0x20
    char unk0x21[15];
    unsigned int aOneofCase[1];                      // 0x30
    char unk0x34[4];

    Object4_14128EEF0()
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
struct Object5_14128EEF0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28

    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object6_14128EEF0
{
    virtual void* sub_0000000141291EB0(unsigned int nFlags);   // 0x0000000141291EB0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C

    Object6_14128EEF0()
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
struct Object7_14128EEF0
{
    virtual void* sub_00000001412928E0(unsigned int nFlags);   // 0x00000001412928E0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C

    Object7_14128EEF0()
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
struct Object8_14128EEF0
{
    virtual void* sub_0000000141292FA0(unsigned int nFlags);   // 0x0000000141292FA0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C

    Object8_14128EEF0()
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
struct Object9_14128EEF0
{
    virtual void* sub_0000000141293790(unsigned int nFlags);   // 0x0000000141293790
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char unk0x34[4];

    Object9_14128EEF0()
    {
        p08 = 0;
        p20 = 0;
        n28 = 0;
        n2C = 0;
        n30 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object10_14128EEF0
{
    virtual void* sub_0000000141293EB0(unsigned int nFlags);   // 0x0000000141293EB0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    bool b18;                                // 0x18
    char unk0x19[3];
    int n1C;                                // 0x1C

    Object10_14128EEF0()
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
struct Object11_14128EEF0
{
    virtual void* sub_00000001412944D0(unsigned int nFlags);   // 0x00000001412944D0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    bool b18;                                // 0x18
    char unk0x19[7];

    Object11_14128EEF0()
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
struct Object12_14128EEF0
{
    int number_;                            // 0x00
    const void* default_value_;             // 0x08

    Object12_14128EEF0(int number, const void* default_value) : number_(number), default_value_(default_value) {}
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
// google::protobuf::internal::ExtensionIdentifier: a field number and the default value.
struct Object13_14128EEF0
{
    int number_;                            // 0x00
    const void* default_value_;             // 0x08

    Object13_14128EEF0(int number, const void* default_value) : number_(number), default_value_(default_value) {}
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
void sub_000000014128EC70();   // 0x000000014128EC70

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001417EE4C0[];   // 0x00000001417EE4C0
static struct IProvider* BGSFieldOptions_default_instance_;   // 0x0000000141E103D8
static struct IProvider* g_141E103B8;   // 0x0000000141E103B8
static struct IProvider* g_0000000141F67B90;   // 0x0000000141F67B90
static struct IProvider* default_instance_;   // 0x0000000141E103A0
static struct IProvider* g_0000000141F67B50;   // 0x0000000141F67B50
static struct Message* g_0000000141E103A8;   // 0x0000000141E103A8
// iblis: differs the unit has several default instances
static struct Message_141292CF0* g_0000000141E103D0;   // 0x0000000141E103D0
// iblis: differs the unit has several default instances
static struct IProvider* g_0000000141E103E0;   // 0x0000000141E103E0
// iblis: differs the unit has several default instances
static struct IProvider* g_0000000141E103B0;   // 0x0000000141E103B0
// iblis: differs the unit has several default instances
static struct IProvider* g_141E103C0;   // 0x0000000141E103C0
static struct IProvider* g_141E103C8;   // 0x0000000141E103C8
static struct IProvider* g_0000000141DEB038;   // 0x0000000141DEB038
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();   // 0x000000014128EEF0
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141DEB038()
{
    if (g_0000000141DEB038 == nullptr)
        sub_0000000140A956B0();
    return g_0000000141DEB038;
}
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141E103D8()
{
    if (BGSFieldOptions_default_instance_ == nullptr)
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
    return BGSFieldOptions_default_instance_;
}
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141E103B8()
{
    if (g_141E103B8 == nullptr)
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
    return g_141E103B8;
}
// The message's default instance, registering the file first when needed.
inline const void* DefaultInstance12_14128EEF0()
{
    if (BGSFieldOptions_default_instance_ == nullptr)
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
    return BGSFieldOptions_default_instance_;
}
static struct IProvider* g_0000000141E10398;   // 0x0000000141E10398
// The message's default instance, registering the file first when needed.
inline const void* DefaultInstance13_14128EEF0()
{
    if (g_141E103B8 == nullptr)
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
    return g_141E103B8;
}
static struct IProvider* g_0000000141E103E8;   // 0x0000000141E103E8
static struct Deletable_00000001412C2E70* g_0000000141E10590;   // 0x0000000141E10590
static struct Deletable_00000001412C2E70* g_0000000141E10580;   // 0x0000000141E10580
static struct Deletable_00000001412C2E70* g_0000000141E10588;   // 0x0000000141E10588

// Points the message's oneof defaults at the default instances of its fields.
struct Links1_14128EEF0
{
    __forceinline static void InitAsDefaultInstance()
    {
        if (g_0000000141E103A8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141F67B90 + 0x0) = (void*)g_0000000141E103A8;
        if (g_0000000141E103D0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141F67B90 + 0x8) = (void*)g_0000000141E103D0;
        if (g_0000000141E103E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141F67B90 + 0x10) = (void*)g_0000000141E103E0;
        if (g_0000000141E103B0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141F67B90 + 0x18) = (void*)g_0000000141E103B0;
        if (default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141F67B90 + 0x20) = (void*)default_instance_;
        if (g_141E103C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141F67B90 + 0x28) = (void*)g_141E103C8;
        if (g_141E103C0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141F67B90 + 0x30) = (void*)g_141E103C0;
        if (g_0000000141E103B0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141F67B90 + 0x38) = (void*)g_0000000141E103B0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_14128EEF0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10590 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E10590;
    }
};

// Points the message's oneof defaults at the default instances of its fields.
struct Links3_14128EEF0
{
    __forceinline static void InitAsDefaultInstance()
    {
        if (g_0000000141E103A8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141F67B50 + 0x0) = (void*)g_0000000141E103A8;
        if (g_0000000141E103D0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141F67B50 + 0x8) = (void*)g_0000000141E103D0;
        if (g_0000000141E103E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141F67B50 + 0x10) = (void*)g_0000000141E103E0;
        if (g_0000000141E103B0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141F67B50 + 0x18) = (void*)g_0000000141E103B0;
        if (g_141E103C0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141F67B50 + 0x20) = (void*)g_141E103C0;
        if (g_0000000141E103B0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
        *(void**)((char*)g_0000000141F67B50 + 0x28) = (void*)g_0000000141E103B0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_14128EEF0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10580 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E10580;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_14128EEF0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10590 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E10590;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_14128EEF0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10588 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E10588;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links7_14128EEF0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10590 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E10590;
    }
};
extern bool g_0000000141F71AA9;   // 0x0000000141F71AA9

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x000000014128EEF0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto()
{
    if (g_0000000141F71AA9)
        return;
    g_0000000141F71AA9 = true;
#line 316 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\global_extensions\\field_options.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 317
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    sub_0000000140A956B0();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();
    sub_0000000140A808C0(g_00000001417EE4C0, 2054);
    InternalRegisterGeneratedFile("bgs/low/pb/client/global_extensions/field_options.proto", (void (*)(void*, void*))&sub_000000014128EA90);
    BGSFieldOptions_default_instance_ = (IProvider*)new Object1_14128EEF0;
    g_141E103B8 = (IProvider*)new Object2_14128EEF0;
    g_0000000141F67B90 = (IProvider*)new Object3_14128EEF0();
    default_instance_ = (IProvider*)new Object4_14128EEF0;
    g_0000000141F67B50 = (IProvider*)new Object5_14128EEF0();
    g_0000000141E103A8 = (Message*)new Object6_14128EEF0;
    g_0000000141E103D0 = (Message_141292CF0*)new Object7_14128EEF0;
    g_0000000141E103E0 = (IProvider*)new Object8_14128EEF0;
    g_0000000141E103B0 = (IProvider*)new Object9_14128EEF0;
    g_141E103C0 = (IProvider*)new Object10_14128EEF0;
    g_141E103C8 = (IProvider*)new Object11_14128EEF0;
    RegisterMessageExtension(DefaultInstance_141DEB038(), 90000, 11, false, false, DefaultInstance_141E103D8());
    RegisterMessageExtension(DefaultInstance_141DEB038(), 90001, 11, false, false, DefaultInstance_141E103B8());
    g_0000000141E10398 = (IProvider*)new Object12_14128EEF0(0x15f90, DefaultInstance12_14128EEF0());
    g_0000000141E103E8 = (IProvider*)new Object13_14128EEF0(0x15f91, DefaultInstance13_14128EEF0());
    Links1_14128EEF0::InitAsDefaultInstance();
    ((Links2_14128EEF0*)default_instance_)->InitAsDefaultInstance();
    Links3_14128EEF0::InitAsDefaultInstance();
    ((Links4_14128EEF0*)g_0000000141E103A8)->InitAsDefaultInstance();
    ((Links5_14128EEF0*)g_0000000141E103D0)->InitAsDefaultInstance();
    ((Links6_14128EEF0*)g_0000000141E103E0)->InitAsDefaultInstance();
    ((Links7_14128EEF0*)g_0000000141E103B0)->InitAsDefaultInstance();
    sub_0000000140A6C280((void (*)())&sub_000000014128EC70);
}
