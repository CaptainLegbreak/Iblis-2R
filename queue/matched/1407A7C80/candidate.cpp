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
void* sub_00000001407A7970(void* pArg1, void* pArg2);   // 0x00000001407A7970
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// file-local: the link knew that no pointer reaches it
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct Object1_1407A7C80
{
    virtual void* sub_00000001407A8580(unsigned int nFlags);   // 0x00000001407A8580
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object1_1407A7C80()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = pEmpty;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object2_1407A7C80
{
    virtual void* sub_00000001407A8860(unsigned int nFlags);   // 0x00000001407A8860
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    bool b1C;                                // 0x1C
    bool b1D;                                // 0x1D
    char unk0x1e[2];
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object2_1407A7C80()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        n18 = 0;
        b1C = 0;
        b1D = 0;
        p20 = pEmpty;
        p28 = pEmpty;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object3_1407A7C80
{
    virtual void* sub_00000001407A9630(unsigned int nFlags);   // 0x00000001407A9630
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    bool b20;                                // 0x20
    char unk0x21[7];

    Object3_1407A7C80()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = pEmpty;
        b20 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object4_1407A7C80
{
    virtual void* sub_00000001407A9D30(unsigned int nFlags);   // 0x00000001407A9D30
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    bool b38;                                // 0x38
    char unk0x39[7];

    Object4_1407A7C80()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = pEmpty;
        p20 = pEmpty;
        p28 = pEmpty;
        p30 = pEmpty;
        b38 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object5_1407A7C80
{
    virtual void* sub_00000001407AA9D0(unsigned int nFlags);   // 0x00000001407AA9D0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object5_1407A7C80()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = pEmpty;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
// google::protobuf::internal::ExtensionIdentifier: a field number and the default value.
struct Object6_1407A7C80
{
    int number_;                            // 0x00
    const void* default_value_;             // 0x08

    Object6_1407A7C80(int number, const void* default_value) : number_(number), default_value_(default_value) {}
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
// google::protobuf::internal::ExtensionIdentifier: a field number and the default value.
struct Object7_1407A7C80
{
    int number_;                            // 0x00
    const void* default_value_;             // 0x08

    Object7_1407A7C80(int number, const void* default_value) : number_(number), default_value_(default_value) {}
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
// google::protobuf::internal::ExtensionIdentifier: a field number and the default value.
struct Object8_1407A7C80
{
    int number_;                            // 0x00
    const void* default_value_;             // 0x08

    Object8_1407A7C80(int number, const void* default_value) : number_(number), default_value_(default_value) {}
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
// google::protobuf::internal::ExtensionIdentifier: a field number and the default value.
struct Object9_1407A7C80
{
    int number_;                            // 0x00
    const void* default_value_;             // 0x08

    Object9_1407A7C80(int number, const void* default_value) : number_(number), default_value_(default_value) {}
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
// google::protobuf::internal::ExtensionIdentifier: a field number and the default value.
struct Object10_1407A7C80
{
    int number_;                            // 0x00
    const void* default_value_;             // 0x08

    Object10_1407A7C80(int number, const void* default_value) : number_(number), default_value_(default_value) {}
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
void sub_00000001407A7A90();   // 0x00000001407A7A90

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_000000014166AE50[];   // 0x000000014166AE50
static void* FileOptions_default_instance_;   // 0x0000000141CFAF50
static void* g_0000000141CFAF40;   // 0x0000000141CFAF40
static void* LogMessageOptions_default_instance_;   // 0x0000000141CFAF58
static void* g_0000000141CFAF60;   // 0x0000000141CFAF60
static void* LogFieldOptions_default_instance_;   // 0x0000000141CFAF38
static struct IProvider* g_0000000141CFBDD0;   // 0x0000000141CFBDD0
void protobuf_AddDesc_telemetry_extensions_2eproto();   // 0x00000001407A7C80
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141CFBDD0()
{
    if (g_0000000141CFBDD0 == nullptr)
        sub_0000000140A1B980();
    return g_0000000141CFBDD0;
}
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141CFAF50()
{
    if (FileOptions_default_instance_ == nullptr)
        protobuf_AddDesc_telemetry_extensions_2eproto();
    return FileOptions_default_instance_;
}
static struct IProvider* g_0000000141CFBE18;   // 0x0000000141CFBE18
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141CFBE18()
{
    if (g_0000000141CFBE18 == nullptr)
        sub_0000000140A1B980();
    return g_0000000141CFBE18;
}
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141CFAF40()
{
    if (g_0000000141CFAF40 == nullptr)
        protobuf_AddDesc_telemetry_extensions_2eproto();
    return g_0000000141CFAF40;
}
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141CFAF58()
{
    if (LogMessageOptions_default_instance_ == nullptr)
        protobuf_AddDesc_telemetry_extensions_2eproto();
    return LogMessageOptions_default_instance_;
}
static struct IProvider* g_0000000141CFBDF8;   // 0x0000000141CFBDF8
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141CFBDF8()
{
    if (g_0000000141CFBDF8 == nullptr)
        sub_0000000140A1B980();
    return g_0000000141CFBDF8;
}
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141CFAF60()
{
    if (g_0000000141CFAF60 == nullptr)
        protobuf_AddDesc_telemetry_extensions_2eproto();
    return g_0000000141CFAF60;
}
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141CFAF38()
{
    if (LogFieldOptions_default_instance_ == nullptr)
        protobuf_AddDesc_telemetry_extensions_2eproto();
    return LogFieldOptions_default_instance_;
}
// The message's default instance, registering the file first when needed.
inline const void* DefaultInstance6_1407A7C80()
{
    if (FileOptions_default_instance_ == nullptr)
        protobuf_AddDesc_telemetry_extensions_2eproto();
    return FileOptions_default_instance_;
}
static struct IProvider* g_0000000141CFB080;   // 0x0000000141CFB080
// The message's default instance, registering the file first when needed.
inline const void* DefaultInstance7_1407A7C80()
{
    if (g_0000000141CFAF40 == nullptr)
        protobuf_AddDesc_telemetry_extensions_2eproto();
    return g_0000000141CFAF40;
}
static struct IProvider* g_0000000141CFAF68;   // 0x0000000141CFAF68
// The message's default instance, registering the file first when needed.
inline const void* DefaultInstance8_1407A7C80()
{
    if (LogMessageOptions_default_instance_ == nullptr)
        protobuf_AddDesc_telemetry_extensions_2eproto();
    return LogMessageOptions_default_instance_;
}
static struct IProvider* g_0000000141CFAF70;   // 0x0000000141CFAF70
// The message's default instance, registering the file first when needed.
inline const void* DefaultInstance9_1407A7C80()
{
    if (g_0000000141CFAF60 == nullptr)
        protobuf_AddDesc_telemetry_extensions_2eproto();
    return g_0000000141CFAF60;
}
static struct IProvider* g_0000000141CFAF48;   // 0x0000000141CFAF48
// The message's default instance, registering the file first when needed.
inline const void* DefaultInstance10_1407A7C80()
{
    if (LogFieldOptions_default_instance_ == nullptr)
        protobuf_AddDesc_telemetry_extensions_2eproto();
    return LogFieldOptions_default_instance_;
}
static struct IProvider* g_0000000141CFAF78;   // 0x0000000141CFAF78
extern bool g_0000000141E80BD1;   // 0x0000000141E80BD1

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x00000001407A7C80
void protobuf_AddDesc_telemetry_extensions_2eproto()
{
    if (g_0000000141E80BD1)
        return;
    g_0000000141E80BD1 = true;
#line 190 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\telemetry-standard-messages-blizzard\\1.0.1\\src\\telemetry_extensions.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 191
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    sub_0000000140A1B980();
    sub_0000000140A06B30(g_000000014166AE50, 1075);
    InternalRegisterGeneratedFile("telemetry_extensions.proto", (void (*)(void*, void*))&sub_00000001407A7970);
    FileOptions_default_instance_ = (void*)new Object1_1407A7C80;
    g_0000000141CFAF40 = (void*)new Object2_1407A7C80;
    LogMessageOptions_default_instance_ = (void*)new Object3_1407A7C80;
    g_0000000141CFAF60 = (void*)new Object4_1407A7C80;
    LogFieldOptions_default_instance_ = (void*)new Object5_1407A7C80;
    RegisterMessageExtension(DefaultInstance_141CFBDD0(), 77000, 11, false, false, DefaultInstance_141CFAF50());
    RegisterMessageExtension(DefaultInstance_141CFBE18(), 77000, 11, false, false, DefaultInstance_141CFAF40());
    RegisterMessageExtension(DefaultInstance_141CFBE18(), 77001, 11, false, false, DefaultInstance_141CFAF58());
    RegisterMessageExtension(DefaultInstance_141CFBDF8(), 77000, 11, false, false, DefaultInstance_141CFAF60());
    RegisterMessageExtension(DefaultInstance_141CFBDF8(), 77001, 11, false, false, DefaultInstance_141CFAF38());
    g_0000000141CFB080 = (IProvider*)new Object6_1407A7C80(0x12cc8, DefaultInstance6_1407A7C80());
    g_0000000141CFAF68 = (IProvider*)new Object7_1407A7C80(0x12cc8, DefaultInstance7_1407A7C80());
    g_0000000141CFAF70 = (IProvider*)new Object8_1407A7C80(0x12cc9, DefaultInstance8_1407A7C80());
    g_0000000141CFAF48 = (IProvider*)new Object9_1407A7C80(0x12cc8, DefaultInstance9_1407A7C80());
    g_0000000141CFAF78 = (IProvider*)new Object10_1407A7C80(0x12cc9, DefaultInstance10_1407A7C80());
    sub_00000001409F2570((void (*)())&sub_00000001407A7A90);
}
