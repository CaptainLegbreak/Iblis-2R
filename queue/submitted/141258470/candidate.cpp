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
// Message_141E101B0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E101B0
{
static Message* default_instance_;   // 0x0000000141E101B0
}
// Message_141E101A0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E101A0
{
static Message* default_instance_;   // 0x0000000141E101A0
}
// Message_141259BC0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141259BC0;
namespace Instance_141E10170
{
static Message_141259BC0* default_instance_;   // 0x0000000141E10170
}
// Message_141E10178::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E10178
{
static Message* default_instance_;   // 0x0000000141E10178
}
// Object_14125AE40::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_14125AD70;
namespace Instance_141E10198
{
static Message_14125AD70* default_instance_;   // 0x0000000141E10198
}
// Message_14125B3C0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_14125B3C0;
namespace Instance_141E101B8
{
static Message_14125B3C0* default_instance_;   // 0x0000000141E101B8
}
// Message14125BF50::default_instance_, file-local here: the link knew that nobody takes its address
struct Message14125BF50;
namespace Instance_141E10188
{
static Message14125BF50* default_instance_;   // 0x0000000141E10188
}
// Message_1411E8820::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411E8820;
namespace Instance_141E10180
{
static Message_1411E8820* default_instance_;   // 0x0000000141E10180
}
// Deletable_0000000141202AD0::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_0000000141202AD0;
namespace Instance_141E0FE30
{
static Deletable_0000000141202AD0* default_instance_;   // 0x0000000141E0FE30
}
// Object_141203900::default_instance_, file-local here: the link knew that nobody takes its address
struct Deletable_0000000141202AD0;
namespace Instance_141E0FE40
{
static Deletable_0000000141202AD0* default_instance_;   // 0x0000000141E0FE40
}

struct Message;
struct Message_141259BC0;
struct Message_14125AD70;
struct Message_14125B3C0;
struct Message14125BF50;
struct Message_1411E8820;
struct Deletable_0000000141202AD0;
struct Deletable_0000000141256830;
struct Message_141E101B0;
struct Message_141E101A0;
struct Message_141E10178;
struct Object_14125AE40;
struct Object_141203900;
void sub_0000000141202B70();   // 0x0000000141202B70
void sub_000000014126A2D0();   // 0x000000014126A2D0
void sub_0000000141173F50();   // 0x0000000141173F50
void sub_00000001412568A0();   // 0x00000001412568A0
void sub_00000001412A63B0();   // 0x00000001412A63B0
extern const char g_00000001417E6FC0[];   // 0x00000001417E6FC0
void* sub_0000000141258090(void* pArg1, void* pArg2);   // 0x0000000141258090
extern void* g_00000001417E7DE8[];   // 0x00000001417E7DE8
extern const char g_00000001417E7A58[];   // 0x00000001417E7A58
// file-local here: the link knew that nobody takes the address of a default instance pointer
static void* g_0000000141E101A8;   // 0x0000000141E101A8
extern const char g_00000001417E7CB8[];   // 0x00000001417E7CB8
extern const char g_00000001417E7E80[];   // 0x00000001417E7E80
extern const char g_00000001417E7B88[];   // 0x00000001417E7B88
extern const char g_00000001417E7C20[];   // 0x00000001417E7C20
extern const char g_00000001417E7F18[];   // 0x00000001417E7F18
extern const char g_00000001417E7AF0[];   // 0x00000001417E7AF0
extern char g_00000001417D9730[];   // 0x00000001417E7D50
extern const char g_00000001417E79C0[];   // 0x00000001417E79C0
static void* g_0000000141E10190;   // 0x0000000141E10190
static void* g_0000000141E0F8C8;   // 0x0000000141E0F8C8
static Deletable_0000000141256830* g_0000000141E10160;   // 0x0000000141E10160
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_00000001412582A0();   // 0x00000001412582A0

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object1_141258470
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object1_141258470()
    {
        pVtbl = g_00000001417E7DE8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_141258470
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object2_141258470()
    {
        pVtbl = g_00000001417E7A58;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_141258470
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object3_141258470()
    {
        pVtbl = g_00000001417E7CB8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_141258470
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object4_141258470()
    {
        pVtbl = g_00000001417E7E80;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_141258470
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object5_141258470()
    {
        pVtbl = g_00000001417E7B88;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_141258470
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object6_141258470()
    {
        pVtbl = g_00000001417E7C20;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_141258470
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object7_141258470()
    {
        pVtbl = g_00000001417E7F18;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_141258470
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object8_141258470()
    {
        pVtbl = g_00000001417E7AF0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_141258470
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object9_141258470()
    {
        pVtbl = g_00000001417D9730;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_141258470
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
    Object10_141258470()
    {
        pVtbl = g_00000001417E79C0;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p30 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_141258470
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_141258470
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_141258470
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
        if (Instance_141E0FE30::default_instance_ == nullptr)
            sub_0000000141202B70();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0FE30::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_141258470
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141E0FE40::default_instance_ == nullptr)
            sub_0000000141202B70();
        *(void**)((char*)this + 0x18) = (void*)Instance_141E0FE40::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_141258470
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
        if (g_0000000141E0F8C8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8C8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_141258470
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
        if (g_0000000141E0F8C8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8C8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links7_141258470
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
        if (g_0000000141E0F8C8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8C8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links8_141258470
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
        if (g_0000000141E0F8C8 == nullptr)
            sub_0000000141173F50();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8C8;
        if (g_0000000141E10160 == nullptr)
            sub_00000001412568A0();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E10160;
    }
};

// 0x0000000141258470
void protobuf_AddDesc_141258470()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 293 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\whisper_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 294
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    sub_0000000141202B70();
    sub_000000014126A2D0();
    sub_0000000141173F50();
    sub_00000001412568A0();
    sub_00000001412A63B0();
    sub_0000000140A808C0(g_00000001417E6FC0, 2391);
    InternalRegisterGeneratedFile("bgs/low/pb/client/whisper_service.proto", (void (*)(void*, void*))&sub_0000000141258090);
    Instance_141E101B0::default_instance_ = (Message*)new Object1_141258470;
    g_0000000141E101A8 = (void*)new Object2_141258470;
    Instance_141E101A0::default_instance_ = (Message*)new Object3_141258470;
    Instance_141E10170::default_instance_ = (Message_141259BC0*)new Object4_141258470;
    Instance_141E10178::default_instance_ = (Message*)new Object5_141258470;
    Instance_141E10198::default_instance_ = (Message_14125AD70*)new Object6_141258470;
    Instance_141E101B8::default_instance_ = (Message_14125B3C0*)new Object7_141258470;
    Instance_141E10188::default_instance_ = (Message14125BF50*)new Object8_141258470;
    Instance_141E10180::default_instance_ = (Message_1411E8820*)new Object9_141258470;
    g_0000000141E10190 = (void*)new Object10_141258470;
    ((Links1_141258470*)Instance_141E101B0::default_instance_)->InitAsDefaultInstance();
    ((Links2_141258470*)Instance_141E101A0::default_instance_)->InitAsDefaultInstance();
    ((Links3_141258470*)Instance_141E10170::default_instance_)->InitAsDefaultInstance();
    ((Links4_141258470*)Instance_141E10178::default_instance_)->InitAsDefaultInstance();
    ((Links5_141258470*)Instance_141E10198::default_instance_)->InitAsDefaultInstance();
    ((Links6_141258470*)Instance_141E101B8::default_instance_)->InitAsDefaultInstance();
    ((Links7_141258470*)Instance_141E10188::default_instance_)->InitAsDefaultInstance();
    ((Links8_141258470*)Instance_141E10180::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_00000001412582A0);
}
