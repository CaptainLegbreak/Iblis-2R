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
void* sub_00000001412BD4B0(void* p1, void* p2);   // 0x00000001412BD4B0
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// file-local: the link knew that no pointer reaches it
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct Object1_1412BD610
{
    virtual void* sub_00000001412BDB20(unsigned int nFlags);   // 0x00000001412BDB20
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    bool b38;                                // 0x38
    bool b39;                                // 0x39
    char unk0x3a[6];

    Object1_1412BD610()
    {
        p08 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        p18 = pEmpty;
        p20 = pEmpty;
        p30 = pEmpty;
        p28 = 0;
        b38 = 0;
        b39 = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object2_1412BD610
{
    virtual void* sub_00000001412BE920(unsigned int nFlags);   // 0x00000001412BE920
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    bool b18;                                // 0x18
    bool b19;                                // 0x19
    bool b1A;                                // 0x1A
    char unk0x1b[5];

    Object2_1412BD610()
    {
        p08 = 0;
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        b18 = 0;
        b19 = 0;
        b1A = 0;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
// google::protobuf::internal::ExtensionIdentifier: a field number and the default value.
struct Object3_1412BD610
{
    int number_;                            // 0x00
    const void* default_value_;             // 0x08

    Object3_1412BD610(int number, const void* default_value) : number_(number), default_value_(default_value) {}
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
// google::protobuf::internal::ExtensionIdentifier: a field number and the default value.
struct Object4_1412BD610
{
    int number_;                            // 0x00
    const void* default_value_;             // 0x08

    Object4_1412BD610(int number, const void* default_value) : number_(number), default_value_(default_value) {}
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
void sub_00000001412BD530();   // 0x00000001412BD530

// file-local: the link knew that no pointer reaches a default instance's pointer
extern const char g_00000001417F51F0[];   // 0x00000001417F51F0
static struct Deletable_0000000140714120* g_0000000141E10558;   // 0x0000000141E10558
static struct Deletable_0000000140714120* g_0000000141E10540;   // 0x0000000141E10540
static struct IProvider* g_0000000141DEB020;   // 0x0000000141DEB020
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fservice_options_2eproto();   // 0x00000001412BD610
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141DEB020()
{
    if (g_0000000141DEB020 == nullptr)
        sub_0000000140A956B0();
    return g_0000000141DEB020;
}
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141E10558()
{
    if (g_0000000141E10558 == nullptr)
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fservice_options_2eproto();
    return g_0000000141E10558;
}
// The message's default instance, registering its file first when needed.
inline const void* DefaultInstance_141E10540()
{
    if (g_0000000141E10540 == nullptr)
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fservice_options_2eproto();
    return g_0000000141E10540;
}
// The message's default instance, registering the file first when needed.
inline const void* DefaultInstance3_1412BD610()
{
    if (g_0000000141E10558 == nullptr)
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fservice_options_2eproto();
    return g_0000000141E10558;
}
static void* g_0000000141E10550;   // 0x0000000141E10550
// The message's default instance, registering the file first when needed.
inline const void* DefaultInstance4_1412BD610()
{
    if (g_0000000141E10540 == nullptr)
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fservice_options_2eproto();
    return g_0000000141E10540;
}
static void* g_0000000141E10548;   // 0x0000000141E10548
extern bool g_0000000141F71AF3;   // 0x0000000141F71AF3

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x00000001412BD610
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fservice_options_2eproto()
{
    if (g_0000000141F71AF3)
        return;
    g_0000000141F71AF3 = true;
#line 119 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\global_extensions\\service_options.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 120
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    sub_0000000140A956B0();
    sub_0000000140A808C0(g_00000001417F51F0, 750);
    InternalRegisterGeneratedFile("bgs/low/pb/client/global_extensions/service_options.proto", (void (*)(void*, void*))&sub_00000001412BD4B0);
    g_0000000141E10558 = (Deletable_0000000140714120*)new Object1_1412BD610;
    g_0000000141E10540 = (Deletable_0000000140714120*)new Object2_1412BD610;
    RegisterMessageExtension(DefaultInstance_141DEB020(), 90000, 11, false, false, DefaultInstance_141E10558());
    RegisterMessageExtension(DefaultInstance_141DEB020(), 90001, 11, false, false, DefaultInstance_141E10540());
    g_0000000141E10550 = (void*)new Object3_1412BD610(0x15f90, DefaultInstance3_1412BD610());
    g_0000000141E10548 = (void*)new Object4_1412BD610(0x15f91, DefaultInstance4_1412BD610());
    sub_0000000140A6C280((void (*)())&sub_00000001412BD530);
}
