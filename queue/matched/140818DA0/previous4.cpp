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
void* sub_0000000140818A90(void* pArg1, void* pArg2);   // 0x0000000140818A90
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
// file-local: the link knew that no pointer reaches it
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct Object1_140818DA0
{
    virtual void* sub_00000001408196A0(unsigned int nFlags);   // 0x00000001408196A0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object1_140818DA0()
    {
        p08 = 0;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = pEmpty;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object2_140818DA0
{
    virtual void* sub_0000000140819980(unsigned int nFlags);   // 0x0000000140819980
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    bool b1C;                                // 0x1C
    bool b1D;                                // 0x1D
    char unk0x1e[2];
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Object2_140818DA0()
    {
        p08 = 0;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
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
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object3_140818DA0
{
    virtual void* sub_000000014081A750(unsigned int nFlags);   // 0x000000014081A750
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    bool b20;                                // 0x20
    char unk0x21[7];

    Object3_140818DA0()
    {
        p08 = 0;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = pEmpty;
        b20 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object4_140818DA0
{
    virtual void* sub_000000014081AE50(unsigned int nFlags);   // 0x000000014081AE50
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    bool b38;                                // 0x38
    char unk0x39[7];

    Object4_140818DA0()
    {
        p08 = 0;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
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
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct Object5_140818DA0
{
    virtual void* sub_000000014081BAF0(unsigned int nFlags);   // 0x000000014081BAF0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18

    Object5_140818DA0()
    {
        p08 = 0;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = pEmpty;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
// google::protobuf::internal::ExtensionIdentifier: a field number and the default value.
struct Object6_140818DA0
{
    int number_;                            // 0x00
    const void* default_value_;             // 0x08

    Object6_140818DA0(int number, const void* default_value) : number_(number), default_value_(default_value) {}
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
// google::protobuf::internal::ExtensionIdentifier: a field number and the default value.
struct Object7_140818DA0
{
    int number_;                            // 0x00
    const void* default_value_;             // 0x08

    Object7_140818DA0(int number, const void* default_value) : number_(number), default_value_(default_value) {}
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
// google::protobuf::internal::ExtensionIdentifier: a field number and the default value.
struct Object8_140818DA0
{
    int number_;                            // 0x00
    const void* default_value_;             // 0x08

    Object8_140818DA0(int number, const void* default_value) : number_(number), default_value_(default_value) {}
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
// google::protobuf::internal::ExtensionIdentifier: a field number and the default value.
struct Object9_140818DA0
{
    int number_;                            // 0x00
    const void* default_value_;             // 0x08

    Object9_140818DA0(int number, const void* default_value) : number_(number), default_value_(default_value) {}
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
// google::protobuf::internal::ExtensionIdentifier: a field number and the default value.
struct Object10_140818DA0
{
    int number_;                            // 0x00
    const void* default_value_;             // 0x08

    Object10_140818DA0(int number, const void* default_value) : number_(number), default_value_(default_value) {}
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
void sub_0000000140818BB0();   // 0x0000000140818BB0

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_0000000141757F10[];   // 0x0000000141757F10
static void* FileOptions_default_instance_;   // 0x0000000141DEA160
static void* g_0000000141DEA288;   // 0x0000000141DEA288
static void* LogMessageOptions_default_instance_;   // 0x0000000141DEA148
static void* g_0000000141DEA140;   // 0x0000000141DEA140
static void* LogFieldOptions_default_instance_;   // 0x0000000141DEA168
static struct IProvider* g_0000000141DEB000;   // 0x0000000141DEB000
void protobuf_AddDesc_telemetry_extensions_2eproto();   // 0x0000000140818DA0
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141DEB000()
{
    if (g_0000000141DEB000 == nullptr)
        sub_0000000140A956B0();
    return g_0000000141DEB000;
}
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141DEA160()
{
    if (FileOptions_default_instance_ == nullptr)
        protobuf_AddDesc_telemetry_extensions_2eproto();
    return FileOptions_default_instance_;
}
static struct IProvider* g_0000000141DEB018;   // 0x0000000141DEB018
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141DEB018()
{
    if (g_0000000141DEB018 == nullptr)
        sub_0000000140A956B0();
    return g_0000000141DEB018;
}
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141DEA288()
{
    if (g_0000000141DEA288 == nullptr)
        protobuf_AddDesc_telemetry_extensions_2eproto();
    return g_0000000141DEA288;
}
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141DEA148()
{
    if (LogMessageOptions_default_instance_ == nullptr)
        protobuf_AddDesc_telemetry_extensions_2eproto();
    return LogMessageOptions_default_instance_;
}
static struct IProvider* g_0000000141DEB038;   // 0x0000000141DEB038
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141DEB038()
{
    if (g_0000000141DEB038 == nullptr)
        sub_0000000140A956B0();
    return g_0000000141DEB038;
}
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141DEA140()
{
    if (g_0000000141DEA140 == nullptr)
        protobuf_AddDesc_telemetry_extensions_2eproto();
    return g_0000000141DEA140;
}
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141DEA168()
{
    if (LogFieldOptions_default_instance_ == nullptr)
        protobuf_AddDesc_telemetry_extensions_2eproto();
    return LogFieldOptions_default_instance_;
}
// The message's default instance, registering the file first when needed.
inline const void* DefaultInstance6_140818DA0()
{
    if (FileOptions_default_instance_ == nullptr)
        protobuf_AddDesc_telemetry_extensions_2eproto();
    return FileOptions_default_instance_;
}
static struct IProvider* g_0000000141DEA178;   // 0x0000000141DEA178
// The message's default instance, registering the file first when needed.
inline const void* DefaultInstance7_140818DA0()
{
    if (g_0000000141DEA288 == nullptr)
        protobuf_AddDesc_telemetry_extensions_2eproto();
    return g_0000000141DEA288;
}
static struct IProvider* g_0000000141DEA158;   // 0x0000000141DEA158
// The message's default instance, registering the file first when needed.
inline const void* DefaultInstance8_140818DA0()
{
    if (LogMessageOptions_default_instance_ == nullptr)
        protobuf_AddDesc_telemetry_extensions_2eproto();
    return LogMessageOptions_default_instance_;
}
static struct IProvider* g_0000000141DEA280;   // 0x0000000141DEA280
// The message's default instance, registering the file first when needed.
inline const void* DefaultInstance9_140818DA0()
{
    if (g_0000000141DEA140 == nullptr)
        protobuf_AddDesc_telemetry_extensions_2eproto();
    return g_0000000141DEA140;
}
static struct IProvider* g_0000000141DEA150;   // 0x0000000141DEA150
// The message's default instance, registering the file first when needed.
inline const void* DefaultInstance10_140818DA0()
{
    if (LogFieldOptions_default_instance_ == nullptr)
        protobuf_AddDesc_telemetry_extensions_2eproto();
    return LogFieldOptions_default_instance_;
}
static struct IProvider* g_0000000141DEA170;   // 0x0000000141DEA170
extern bool g_0000000141F6FE79;   // 0x0000000141F6FE79

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x0000000140818DA0
void protobuf_AddDesc_telemetry_extensions_2eproto()
{
    if (g_0000000141F6FE79)
        return;
    g_0000000141F6FE79 = true;
#line 190 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\telemetry-standard-messages-blizzard\\1.0.1\\src\\telemetry_extensions.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 191
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    sub_0000000140A956B0();
    sub_0000000140A808C0(g_0000000141757F10, 1075);
    InternalRegisterGeneratedFile("telemetry_extensions.proto", (void (*)(void*, void*))&sub_0000000140818A90);
    FileOptions_default_instance_ = (void*)new Object1_140818DA0;
    g_0000000141DEA288 = (void*)new Object2_140818DA0;
    LogMessageOptions_default_instance_ = (void*)new Object3_140818DA0;
    g_0000000141DEA140 = (void*)new Object4_140818DA0;
    LogFieldOptions_default_instance_ = (void*)new Object5_140818DA0;
    RegisterMessageExtension(DefaultInstance_141DEB000(), 77000, 11, false, false, DefaultInstance_141DEA160());
    RegisterMessageExtension(DefaultInstance_141DEB018(), 77000, 11, false, false, DefaultInstance_141DEA288());
    RegisterMessageExtension(DefaultInstance_141DEB018(), 77001, 11, false, false, DefaultInstance_141DEA148());
    RegisterMessageExtension(DefaultInstance_141DEB038(), 77000, 11, false, false, DefaultInstance_141DEA140());
    RegisterMessageExtension(DefaultInstance_141DEB038(), 77001, 11, false, false, DefaultInstance_141DEA168());
    g_0000000141DEA178 = (IProvider*)new Object6_140818DA0(0x12cc8, DefaultInstance6_140818DA0());
    g_0000000141DEA158 = (IProvider*)new Object7_140818DA0(0x12cc8, DefaultInstance7_140818DA0());
    g_0000000141DEA280 = (IProvider*)new Object8_140818DA0(0x12cc9, DefaultInstance8_140818DA0());
    g_0000000141DEA150 = (IProvider*)new Object9_140818DA0(0x12cc8, DefaultInstance9_140818DA0());
    g_0000000141DEA170 = (IProvider*)new Object10_140818DA0(0x12cc9, DefaultInstance10_140818DA0());
    sub_0000000140A6C280((void (*)())&sub_0000000140818BB0);
}
