// The generated registration of one protobuf file: checks that the library is starting up, registers the encoded
// file and its messages, builds the default instances and links them. Written by a generator from the disassembly.
#include "D2R/Allocator.h"
#include <cstring>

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
void sub_000000014005F130(void* pOwner, void* pData, __int64 nCount);   // 0x000000014005F130
void sub_0000000140A6BF50();   // 0x0000000140A6BF50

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
        sub_000000014005F130((void*)&message_, (void*)szText, (__int64)(N - 1));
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

#define GOOGLE_CHECK_NE(A, B) GOOGLE_CHECK((A) != (B))
#define GOOGLE_CHECK(EXPRESSION) \
    (EXPRESSION) ? (void)0 : LogFinisher_ProtoMerge() = LogMessage_ProtoMerge(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

namespace google { namespace protobuf { namespace internal {
extern bool g_0000000141DEAADA;   // 0x0000000141DEAADA
extern bool g_0000000141DEAADB;   // 0x0000000141DEAADB
inline bool IsStartupProtobufLibraryStarted() { return g_0000000141DEAADA; }
inline bool IsStartupProtobufLibraryComplete() { return g_0000000141DEAADB; }
} } }

struct Msg;
struct Owner_141299BA0;
struct Object_14129A500;
struct String_140035890;
struct ProtoString_1413B9650;
struct Message_141E10430;
struct Message14129E0B0;
struct Message14129E920;
struct Deletable_0000000141197260;
struct Deletable_00000001411C5270;
struct Deletable_000000014126A160;
struct Message_1412986F0;
struct Constructed_141298B90;
struct Object_14129A070;
struct Object_14129AB10;
struct Constructed_14005CDA0;
struct Object_14129B240;
struct Object_14129E490;
struct Message_1412986F0
{
    static void* default_instance_;   // 0x0000000141E10428
};
struct Constructed_141298B90
{
    Constructed_141298B90();   // 0x0000000141298B90
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x48];
};
struct Owner_141299BA0
{
    static Owner_141299BA0* default_instance_;   // 0x0000000141E10418
};
struct Object_14129A070
{
    static Object_14129A500* default_instance_;   // 0x0000000141E10438
};
struct Object_14129AB10
{
    static void* default_instance_;   // 0x0000000141E10440
};
struct Constructed_14005CDA0
{
    Constructed_14005CDA0();   // 0x000000014005CDA0
    // iblis: differs a constructor: the caller uses the object it returns
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x28];
};
struct Object_14129B240
{
    Object_14129B240();   // 0x000000014129B240
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x98];
};
struct Message_141E10430
{
    static Message_141E10430* default_instance_;   // 0x0000000141E10430
};
struct Message14129E0B0
{
    static Message14129E0B0* default_instance_;   // 0x0000000141E10400
};
struct Object_14129E490
{
    static Message14129E920* default_instance_;   // 0x0000000141E10448
};
struct Deletable_00000001411C5270
{
    static Deletable_00000001411C5270* default_instance_;   // 0x0000000141E0FB78
};
void protobuf_AddDesc_1412708C0();   // 0x00000001412708C0
void protobuf_AddDesc_141197300();   // 0x0000000141197300
void sub_00000001411C52E0();   // 0x00000001411C52E0
void sub_0000000141173F50();   // 0x0000000141173F50
void sub_00000001412A44F0();   // 0x00000001412A44F0
void sub_000000014126A2D0();   // 0x000000014126A2D0
extern const char g_00000001417EF590[];   // 0x00000001417EF590
void* sub_0000000141297A00(void* pArg1, void* pArg2);   // 0x0000000141297A00
extern const char g_00000001417F01D8[];   // 0x00000001417F01D8
extern char g_00000001417EFEE0[];   // 0x00000001417EFEE0
extern const char g_00000001417EFDB0[];   // 0x00000001417EFDB0
extern ProtoString_1413B9650* g_0000000141E10408;   // 0x0000000141E10408
extern void* g_141E10420;   // 0x0000000141E10420
extern const char g_00000001417F00A8[];   // 0x00000001417F00A8
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_141E10410;   // 0x0000000141E10410
extern const char g_00000001417F0010[];   // 0x00000001417F0010
extern const char g_00000001417EFD18[];   // 0x00000001417EFD18
extern char g_00000001417EFF78[];   // 0x00000001417EFF78
extern Deletable_0000000141197260* g_0000000141E0F980;   // 0x0000000141E0F980
extern Deletable_00000001411C5270* g_0000000141E0FB80;   // 0x0000000141E0FB80
extern void* g_0000000141E0F8C8;   // 0x0000000141E0F8C8
extern void* g_0000000141E0F8E0;   // 0x0000000141E0F8E0
extern Deletable_000000014126A160* g_0000000141E10248;   // 0x0000000141E10248
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_0000000141297BE0();   // 0x0000000141297BE0
void protobuf_AddDesc_141297DF0();   // 0x0000000141297DF0

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


// X::default_instance(): builds the file first when it has not run yet.
inline void* DefaultInstance(void*& pInstance, void (*pfnAddDesc)())
{
    if (pInstance == nullptr)
        pfnAddDesc();
    return pInstance;
}

struct Object1_141297DF0
{
    const void* pVtbl;
    void* p08;
    void* p10;
    void* p18;
    bool n20;
    char pad21[0x7];
    void* p28;
    void* p30;
    void* p38;
    void* p40;
    void* p48;
    int n50;
    char pad54[0x4];
    Object1_141297DF0()
    {
        pVtbl = g_00000001417F01D8;
        p08 = nullptr;
        p10 = (char*)this + 0x8;
        p18 = (char*)this + 0x8;
        n20 = 0;
        p28 = nullptr;
        p30 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        n50 = 0;
        p38 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_141297DF0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object3_141297DF0()
    {
        pVtbl = g_00000001417EFEE0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        n28 = 0;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_141297DF0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    int n30;
    char pad34[0x4];
    Object4_141297DF0()
    {
        pVtbl = g_00000001417EFDB0;
        p08 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_141297DF0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object7_141297DF0()
    {
        pVtbl = g_00000001417F00A8;
        p08 = nullptr;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_141297DF0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    void* p30;
    void* p38;
    char pad40[0x8];
    void* p48;
    void* p50;
    Object8_141297DF0()
    {
        pVtbl = g_00000001417F0010;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        p30 = nullptr;
        p38 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p48 = nullptr;
        p50 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_141297DF0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object9_141297DF0()
    {
        pVtbl = g_00000001417EFD18;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_141297DF0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object10_141297DF0()
    {
        pVtbl = g_00000001417EFF78;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_141297DF0
{
    __forceinline void InitAsDefaultInstance()
    {
        *(void**)((char*)this + 0x30) = DefaultInstance((void*&)g_0000000141E0F980, &protobuf_AddDesc_141197300);
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_141297DF0
{
    __forceinline void InitAsDefaultInstance()
    {
        *(void**)((char*)this + 0x18) = DefaultInstance((void*&)g_0000000141E0FB80, &sub_00000001411C52E0);
        *(void**)((char*)this + 0x20) = DefaultInstance((void*&)g_141E10420, &protobuf_AddDesc_141297DF0);
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_141297DF0
{
    __forceinline void InitAsDefaultInstance()
    {
        *(void**)((char*)this + 0x18) = DefaultInstance((void*&)Object_14129A070::default_instance_, &protobuf_AddDesc_141297DF0);
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_141297DF0
{
    __forceinline void InitAsDefaultInstance()
    {
        *(void**)((char*)this + 0x50) = DefaultInstance((void*&)g_141E10410, &protobuf_AddDesc_141297DF0);
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_141297DF0
{
    __forceinline void InitAsDefaultInstance()
    {
        *(void**)((char*)this + 0x18) = DefaultInstance((void*&)Deletable_00000001411C5270::default_instance_, &sub_00000001411C52E0);
        *(void**)((char*)this + 0x20) = DefaultInstance((void*&)Message_141E10430::default_instance_, &protobuf_AddDesc_141297DF0);
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_141297DF0
{
    __forceinline void InitAsDefaultInstance()
    {
        *(void**)((char*)this + 0x18) = DefaultInstance((void*&)g_0000000141E0F8C8, &sub_0000000141173F50);
        *(void**)((char*)this + 0x20) = DefaultInstance((void*&)g_0000000141E0F8E0, &sub_0000000141173F50);
        *(void**)((char*)this + 0x28) = DefaultInstance((void*&)g_0000000141E10248, &sub_000000014126A2D0);
    }
};

// 0x0000000141297DF0
void protobuf_AddDesc_141297DF0()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 291 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\channel_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 292
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_1412708C0();
    protobuf_AddDesc_141197300();
    sub_00000001411C52E0();
    sub_0000000141173F50();
    sub_00000001412A44F0();
    sub_000000014126A2D0();
    sub_0000000140A808C0(g_00000001417EF590, 1889);
    InternalRegisterGeneratedFile("bgs/low/pb/client/channel_types.proto", (void (*)(void*, void*))&sub_0000000141297A00);
    Message_1412986F0::default_instance_ = (void*)new Object1_141297DF0;
    Owner_141299BA0::default_instance_ = (Owner_141299BA0*)new Constructed_141298B90;
    Object_14129A070::default_instance_ = (Object_14129A500*)new Object3_141297DF0;
    Object_14129AB10::default_instance_ = (void*)new Object4_141297DF0;
    g_0000000141E10408 = (ProtoString_1413B9650*)new Constructed_14005CDA0;
    g_141E10420 = (void*)new Object_14129B240;
    g_141E10410 = (void*)new Object7_141297DF0;
    Message_141E10430::default_instance_ = (Message_141E10430*)new Object8_141297DF0;
    Message14129E0B0::default_instance_ = (Message14129E0B0*)new Object9_141297DF0;
    Object_14129E490::default_instance_ = (Message14129E920*)new Object10_141297DF0;
    ((Links1_141297DF0*)Owner_141299BA0::default_instance_)->InitAsDefaultInstance();
    ((Links2_141297DF0*)Object_14129A070::default_instance_)->InitAsDefaultInstance();
    ((Links3_141297DF0*)Object_14129AB10::default_instance_)->InitAsDefaultInstance();
    ((Links4_141297DF0*)Message_141E10430::default_instance_)->InitAsDefaultInstance();
    ((Links5_141297DF0*)Message14129E0B0::default_instance_)->InitAsDefaultInstance();
    ((Links6_141297DF0*)Object_14129E490::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_0000000141297BE0);
}
