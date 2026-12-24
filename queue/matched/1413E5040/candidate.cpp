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
void protobuf_AddDesc_rpc_external_2fheader_2eproto();   // 0x00000001413BCB00
// file-local: the link knew that no pointer reaches it
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct Object_1413E59F0
{
    char aData[0x50];

    Object_1413E59F0();   // 0x00000001413E59F0
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object1_1413E5040
{
    virtual void* sub_00000001413E62B0(unsigned int nFlags);   // 0x00000001413E62B0
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38

    Object1_1413E5040()
    {
        nCachedSize = 0;
        p38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object2_1413E5040
{
    virtual void* sub_00000001413E6590(unsigned int nFlags);   // 0x00000001413E6590
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38
    int n40;                                // 0x40
    char unk0x44[4];

    Object2_1413E5040()
    {
        nCachedSize = 0;
        p38 = 0;
        n40 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object3_1413E5040
{
    virtual void* sub_00000001413E6880(unsigned int nFlags);   // 0x00000001413E6880
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    int n38;                                // 0x38
    char unk0x3c[4];

    Object3_1413E5040()
    {
        nCachedSize = 0;
        n38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object4_1413E5040
{
    virtual void* sub_00000001413E6B60(unsigned int nFlags);   // 0x00000001413E6B60
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38

    Object4_1413E5040()
    {
        nCachedSize = 0;
        p38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object5_1413E5040
{
    virtual void* sub_00000001413E6E40(unsigned int nFlags);   // 0x00000001413E6E40
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34

    Object5_1413E5040()
    {
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object_1413E7110
{
    char aData[0x48];

    Object_1413E7110();   // 0x00000001413E7110
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object6_1413E5040
{
    virtual void* sub_00000001413E74A0(unsigned int nFlags);   // 0x00000001413E74A0
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34

    Object6_1413E5040()
    {
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object7_1413E5040
{
    virtual void* sub_00000001413E7770(unsigned int nFlags);   // 0x00000001413E7770
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38

    Object7_1413E5040()
    {
        nCachedSize = 0;
        p38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct Object8_1413E5040
{
    virtual void* sub_00000001413E7A50(unsigned int nFlags);   // 0x00000001413E7A50
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38
    void* p40;                                // 0x40
    void* p48;                                // 0x48

    Object8_1413E5040()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p40 = g_0000000141DEAF58;
        p48 = g_0000000141DEAF58;
        p38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object9_1413E5040
{
    virtual void* sub_00000001413E83C0(unsigned int nFlags);   // 0x00000001413E83C0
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

    Object9_1413E5040()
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
struct Object10_1413E5040
{
    virtual void* sub_00000001413E8D30(unsigned int nFlags);   // 0x00000001413E8D30
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38

    Object10_1413E5040()
    {
        nCachedSize = 0;
        p38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object11_1413E5040
{
    virtual void* sub_00000001413E8FE0(unsigned int nFlags);   // 0x00000001413E8FE0
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34

    Object11_1413E5040()
    {
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object12_1413E5040
{
    virtual void* sub_00000001413E92B0(unsigned int nFlags);   // 0x00000001413E92B0
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34

    Object12_1413E5040()
    {
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object13_1413E5040
{
    virtual void* sub_00000001413E9580(unsigned int nFlags);   // 0x00000001413E9580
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

    Object13_1413E5040()
    {
        p48 = 0;
        n50 = 0;
        n54 = 0;
        n58 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p38 = g_0000000141DEAF58;
        p40 = g_0000000141DEAF58;
        n60 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object14_1413E5040
{
    virtual void* sub_00000001413E9F60(unsigned int nFlags);   // 0x00000001413E9F60
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38
    int n40;                                // 0x40
    int n44;                                // 0x44
    int n48;                                // 0x48
    char unk0x4c[4];

    Object14_1413E5040()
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
struct Object_1413EA580
{
    char aData[0x48];

    Object_1413EA580();   // 0x00000001413EA580
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Object15_1413E5040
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

    Object15_1413E5040()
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
struct Object16_1413E5040
{
    virtual void* sub_00000001413EB580(unsigned int nFlags);   // 0x00000001413EB580
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34

    Object16_1413E5040()
    {
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
void sub_00000001413E4E90();   // 0x00000001413E4E90

// file-local: the link knew that no pointer reaches a default instance's pointer
static struct IProvider* g_0000000141E107C8;   // 0x0000000141E107C8
static struct IProvider* g_0000000141E107F8;   // 0x0000000141E107F8
static struct IProvider* g_0000000141E107D8;   // 0x0000000141E107D8
static struct IProvider* g_0000000141E10810;   // 0x0000000141E10810
static struct IProvider* g_0000000141E107D0;   // 0x0000000141E107D0
static struct IProvider* g_0000000141E107A8;   // 0x0000000141E107A8
static struct IProvider* g_0000000141E10830;   // 0x0000000141E10830
static struct IProvider* g_0000000141E107E8;   // 0x0000000141E107E8
static struct IProvider* g_0000000141E10838;   // 0x0000000141E10838
static struct Message_1413E4E90* g_0000000141E107C0;   // 0x0000000141E107C0
static struct IProvider* g_0000000141E107E0;   // 0x0000000141E107E0
static struct IProvider* g_0000000141E10820;   // 0x0000000141E10820
static struct IProvider* g_0000000141E10808;   // 0x0000000141E10808
static struct IProvider* g_0000000141E107B8;   // 0x0000000141E107B8
static struct Message_1413E4E90* g_0000000141E10818;   // 0x0000000141E10818
static struct IProvider* g_0000000141E10828;   // 0x0000000141E10828
static struct Message_1413EAA70* default_instance_;   // 0x0000000141E107F0
static struct IProvider* g_0000000141E10800;   // 0x0000000141E10800
static struct IProvider* g_0000000141E107B0;   // 0x0000000141E107B0
void protobuf_AddDesc_rpc_external_2fv1_2fcharacter_2eproto();   // 0x00000001413E5040

// Points the default instance at the default instances of its message fields.
struct Links1_1413E5040
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E10818 == nullptr)
            protobuf_AddDesc_rpc_external_2fv1_2fcharacter_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141E10818;
    }
};
extern bool g_0000000141F71B17;   // 0x0000000141F71B17

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x00000001413E5040
void protobuf_AddDesc_rpc_external_2fv1_2fcharacter_2eproto()
{
    if (g_0000000141F71B17)
        return;
    g_0000000141F71B17 = true;
#line 54 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\character.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 55
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_rpc_external_2fheader_2eproto();
    g_0000000141E107C8 = (IProvider*)new Object_1413E59F0;
    g_0000000141E107F8 = (IProvider*)new Object1_1413E5040;
    g_0000000141E107D8 = (IProvider*)new Object2_1413E5040;
    g_0000000141E10810 = (IProvider*)new Object3_1413E5040;
    g_0000000141E107D0 = (IProvider*)new Object4_1413E5040;
    g_0000000141E107A8 = (IProvider*)new Object5_1413E5040;
    g_0000000141E10830 = (IProvider*)new Object_1413E7110;
    g_0000000141E107E8 = (IProvider*)new Object6_1413E5040;
    g_0000000141E10838 = (IProvider*)new Object7_1413E5040;
    g_0000000141E107C0 = (Message_1413E4E90*)new Object8_1413E5040;
    g_0000000141E107E0 = (IProvider*)new Object9_1413E5040;
    g_0000000141E10820 = (IProvider*)new Object10_1413E5040;
    g_0000000141E10808 = (IProvider*)new Object11_1413E5040;
    g_0000000141E107B8 = (IProvider*)new Object12_1413E5040;
    g_0000000141E10818 = (Message_1413E4E90*)new Object13_1413E5040;
    g_0000000141E10828 = (IProvider*)new Object14_1413E5040;
    default_instance_ = (Message_1413EAA70*)new Object_1413EA580;
    g_0000000141E10800 = (IProvider*)new Object15_1413E5040;
    g_0000000141E107B0 = (IProvider*)new Object16_1413E5040;
    ((Links1_1413E5040*)default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280((void (*)())&sub_00000001413E4E90);
}
