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
struct Object_1413B8410
{
    char aData[0x90];

    Object_1413B8410();   // 0x00000001413B8410
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct Object1_1413B7E30
{
    virtual void* sub_00000001413B94A0(unsigned int nFlags);   // 0x00000001413B94A0
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38
    void* p40;                                // 0x40
    void* p48;                                // 0x48
    void* p50;                                // 0x50

    Object1_1413B7E30()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p50 = g_0000000141DEAF58;
        p38 = 0;
        p40 = 0;
        p48 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object2_1413B7E30
{
    virtual void* sub_00000001413B9DA0(unsigned int nFlags);   // 0x00000001413B9DA0
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38
    void* p40;                                // 0x40

    Object2_1413B7E30()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        p40 = g_0000000141DEAF58;
        p38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object3_1413B7E30
{
    virtual void* sub_00000001413BA4F0(unsigned int nFlags);   // 0x00000001413BA4F0
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38
    int n40;                                // 0x40
    char unk0x44[4];

    Object3_1413B7E30()
    {
        nCachedSize = 0;
        p38 = 0;
        n40 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object4_1413B7E30
{
    virtual void* sub_00000001413BAAE0(unsigned int nFlags);   // 0x00000001413BAAE0
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38
    int n40;                                // 0x40
    int n44;                                // 0x44
    int n48;                                // 0x48
    char unk0x4c[4];

    Object4_1413B7E30()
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
struct Object5_1413B7E30
{
    virtual void* sub_00000001413BB340(unsigned int nFlags);   // 0x00000001413BB340
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34

    Object5_1413B7E30()
    {
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object6_1413B7E30
{
    virtual void* sub_00000001413BB750(unsigned int nFlags);   // 0x00000001413BB750
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38

    Object6_1413B7E30()
    {
        nCachedSize = 0;
        p38 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object7_1413B7E30
{
    virtual void* sub_00000001413BBC60(unsigned int nFlags);   // 0x00000001413BBC60
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38
    int n40;                                // 0x40
    int n44;                                // 0x44
    int n48;                                // 0x48
    char unk0x4c[4];
    void* p50;                                // 0x50

    Object7_1413B7E30()
    {
        p38 = 0;
        n40 = 0;
        n44 = 0;
        n48 = 0;
        nCachedSize = 0;
        p50 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
struct Object8_1413B7E30
{
    virtual void* sub_00000001413BC5D0(unsigned int nFlags);   // 0x00000001413BC5D0
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34

    Object8_1413B7E30()
    {
        nCachedSize = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    __forceinline static void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
};
void sub_00000001413B7D50();   // 0x00000001413B7D50

// file-local: the link knew that no pointer reaches a default instance's pointer
static struct Deletable_00000001413B7D50* g_0000000141E105E8;   // 0x0000000141E105E8
static struct Deletable_00000001413B7D50* g_0000000141E105E0;   // 0x0000000141E105E0
static struct Deletable_00000001413B7D50* g_0000000141E105D8;   // 0x0000000141E105D8
static struct IProvider* g_0000000141E105C8;   // 0x0000000141E105C8
static struct IProvider* g_0000000141E105C0;   // 0x0000000141E105C0
static struct IProvider* g_0000000141E105F0;   // 0x0000000141E105F0
static struct IProvider* g_0000000141E105B0;   // 0x0000000141E105B0
static struct IProvider* g_0000000141E105D0;   // 0x0000000141E105D0
static struct IProvider* g_0000000141E105B8;   // 0x0000000141E105B8
extern bool g_0000000141F71B10;   // 0x0000000141F71B10

// protobuf_AddDesc: registers the file and makes its messages' default instances, once.
// 0x00000001413B7E30
void protobuf_AddDesc_rpc_external_2fv1_2fleaderboard_2eproto()
{
    if (g_0000000141F71B10)
        return;
    g_0000000141F71B10 = true;
#line 43 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\leaderboard.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 44
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_rpc_external_2fheader_2eproto();
    g_0000000141E105E8 = (Deletable_00000001413B7D50*)new Object_1413B8410;
    g_0000000141E105E0 = (Deletable_00000001413B7D50*)new Object1_1413B7E30;
    g_0000000141E105D8 = (Deletable_00000001413B7D50*)new Object2_1413B7E30;
    void* pMemory3 = GetAllocator()->Allocate(sizeof(Object3_1413B7E30), 16);
    g_0000000141E105C8 = (IProvider*)(pMemory3 ? new (pMemory3) Object3_1413B7E30 : nullptr);
    void* pMemory4 = GetAllocator()->Allocate(sizeof(Object4_1413B7E30), 16);
    g_0000000141E105C0 = (IProvider*)(pMemory4 ? new (pMemory4) Object4_1413B7E30 : nullptr);
    void* pMemory5 = GetAllocator()->Allocate(sizeof(Object5_1413B7E30), 16);
    g_0000000141E105F0 = (IProvider*)(pMemory5 ? new (pMemory5) Object5_1413B7E30 : nullptr);
    void* pMemory6 = GetAllocator()->Allocate(sizeof(Object6_1413B7E30), 16);
    g_0000000141E105B0 = (IProvider*)(pMemory6 ? new (pMemory6) Object6_1413B7E30 : nullptr);
    void* pMemory7 = GetAllocator()->Allocate(sizeof(Object7_1413B7E30), 16);
    g_0000000141E105D0 = (IProvider*)(pMemory7 ? new (pMemory7) Object7_1413B7E30 : nullptr);
    void* pMemory8 = GetAllocator()->Allocate(sizeof(Object8_1413B7E30), 16);
    g_0000000141E105B8 = (IProvider*)(pMemory8 ? new (pMemory8) Object8_1413B7E30 : nullptr);
    sub_0000000140A6C280((void (*)())&sub_00000001413B7D50);
}
