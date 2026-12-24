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

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
struct String_1400357E0
{
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
void sub_00000001409F2240();   // 0x00000001409F2240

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

#define GOOGLE_CHECK_NE(A, B) GOOGLE_CHECK((A) != (B))
#define GOOGLE_CHECK(EXPRESSION) \
    (EXPRESSION) ? (void)0 : LogFinisher_ProtoMerge() = LogMessage_ProtoMerge(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

namespace google { namespace protobuf { namespace internal {
extern bool g_0000000141CFAF16;   // 0x0000000141CFAF16
extern bool g_0000000141CFAF15;   // 0x0000000141CFAF15
inline bool IsStartupProtobufLibraryStarted() { return g_0000000141CFAF16; }
inline bool IsStartupProtobufLibraryComplete() { return g_0000000141CFAF15; }
} } }
// Object_1410F2A10::default_instance_, file-local here: the link knew that nobody takes its address
struct Settings_1410F2F60;
namespace Instance_141D20650
{
static Settings_1410F2F60* default_instance_;   // 0x0000000141D20650
}
// Object_1410F32B0::default_instance_, file-local here: the link knew that nobody takes its address
namespace Instance_141D20718
{
static void* default_instance_;   // 0x0000000141D20718
}
// Object_1410F7230::default_instance_, file-local here: the link knew that nobody takes its address
struct Owner_17BEC0;
namespace Instance_141D20638
{
static Owner_17BEC0* default_instance_;   // 0x0000000141D20638
}
// Message_1410F8230::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1410F8230;
namespace Instance_141D206D0
{
static Message_1410F8230* default_instance_;   // 0x0000000141D206D0
}
// Object_1410FF280::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1410FECB0;
namespace Instance_141D20630
{
static Message_1410FECB0* default_instance_;   // 0x0000000141D20630
}
// Message_1410FFBB0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1410FFC80;
namespace Instance_141D206A0
{
static Message_1410FFC80* default_instance_;   // 0x0000000141D206A0
}
// Object_141102280::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141101620;
namespace Instance_141D20710
{
static Message_141101620* default_instance_;   // 0x0000000141D20710
}
// Object_141103440::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20648
{
static Message* default_instance_;   // 0x0000000141D20648
}
// Object_141103F60::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20640
{
static Message* default_instance_;   // 0x0000000141D20640
}
// Object_141104AC0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D205E8
{
static Message* default_instance_;   // 0x0000000141D205E8
}
// Object_141107F70::default_instance_, file-local here: the link knew that nobody takes its address
struct Object_141107F70;
namespace Instance_141D20600
{
static Object_141107F70* default_instance_;   // 0x0000000141D20600
}
// Object_141109290::default_instance_, file-local here: the link knew that nobody takes its address
struct Object_141109290;
namespace Instance_141D206C8
{
static Object_141109290* default_instance_;   // 0x0000000141D206C8
}

struct ProtoString_14132B2C0;
struct Settings_1410F2F60;
struct Owner_17BEC0;
struct Message_1410F8230;
struct Message_1410FECB0;
struct Message_1410FFC80;
struct Message_141101620;
struct Message;
struct Object_141107F70;
struct Object_141109290;
struct Deletable_0000000141140B10;
struct Object_1410F2A10;
struct Object_1410F32B0;
struct Object_1410F7230;
struct Message_1410F8130;
struct Object_1410FF280;
struct Message_1410FFBB0;
struct Object_141102280;
struct Object_141103440;
struct Object_141103F60;
struct Object_141104AC0;
struct Message_1410F8130
{
    Message_1410F8130();   // 0x00000001410F8130
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x80];
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();   // 0x0000000141140B80
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fmessage_options_2eproto();   // 0x0000000141211C20
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();   // 0x000000014120A3A0
extern const char g_00000001416DB650[];   // 0x00000001416DB650
void* sub_00000001410EEBE0(void*,void*);   // 0x00000001410EEBE0
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
// file-local here: the link knew that nobody takes the address of a default instance pointer
static void* g_0000000141D206D8;   // 0x0000000141D206D8
extern char g_00000001416DE5B0[];   // 0x00000001416DE5B0
static void* g_0000000141D20670;   // 0x0000000141D20670
extern void* g_00000001416DE220[];   // 0x00000001416DE220
static void* g_0000000141D206E8;   // 0x0000000141D206E8
extern const char g_00000001416DD6F8[];   // 0x00000001416DD6F8
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_00000001416DD5B8[];   // 0x00000001416DD5B8
extern char g_00000001416DE7C0[];   // 0x00000001416DE7C0
static void* g_0000000141D206E0;   // 0x0000000141D206E0
extern char g_00000001416DE480[];   // 0x00000001416DE480
static void* g_0000000141D20700;   // 0x0000000141D20700
extern const char g_00000001416DE188[];   // 0x00000001416DE188
static void* g_0000000141D206F8;   // 0x0000000141D206F8
extern const char g_00000001416DE9C8[];   // 0x00000001416DE9C8
static void* g_0000000141D206B8;   // 0x0000000141D206B8
extern const char g_00000001416DE2B8[];   // 0x00000001416DE2B8
static void* g_0000000141D20680;   // 0x0000000141D20680
extern const char g_00000001416DDAE0[];   // 0x00000001416DDAE0
static void* g_0000000141D20668;   // 0x0000000141D20668
extern char g_00000001416DEA60[];   // 0x00000001416DEA60
extern const char g_00000001416DDDD8[];   // 0x00000001416DDDD8
static void* g_0000000141D20690;   // 0x0000000141D20690
extern const char g_00000001416DDB78[];   // 0x00000001416DDB78
static void* g_0000000141D205F8;   // 0x0000000141D205F8
extern const char g_00000001416DD7B0[];   // 0x00000001416DD7B0
static void* ParentalControlInfo_default_instance_;   // 0x0000000141D206A8
extern const char g_00000001416DDCA8[];   // 0x00000001416DDCA8
static void* PlayScheduleRestriction_default_instance_;   // 0x0000000141D20658
extern const char g_00000001416DDC10[];   // 0x00000001416DDC10
static void* GameLevelInfo_default_instance_;   // 0x0000000141D20708
extern const char g_00000001416DE518[];   // 0x00000001416DE518
static void* g_0000000141D20688;   // 0x0000000141D20688
extern const char g_00000001416DD998[];   // 0x00000001416DD998
static void* g_0000000141D206B0;   // 0x0000000141D206B0
extern char g_00000001416DD650[];   // 0x00000001416DD650
static void* g_0000000141D20698;   // 0x0000000141D20698
extern const char g_00000001416DE908[];   // 0x00000001416DE908
static void* RAFInfo_default_instance_;   // 0x0000000141D20610
extern const char g_00000001416DE690[];   // 0x00000001416DE690
extern const char g_00000001416DDF80[];   // 0x00000001416DDF80
extern const char g_00000001416DD3F0[];   // 0x00000001416DD3F0
static void* g_0000000141D20628;   // 0x0000000141D20628
extern const char g_00000001416DE728[];   // 0x00000001416DE728
static void* g_0000000141D206F0;   // 0x0000000141D206F0
extern const char g_00000001416DD358[];   // 0x00000001416DD358
static void* g_0000000141D20660;   // 0x0000000141D20660
extern const char g_00000001416DEBE0[];   // 0x00000001416DEBE0
static void* g_0000000141D20618;   // 0x0000000141D20618
extern const char g_00000001416DE0E0[];   // 0x00000001416DE0E0
extern const char g_00000001416DE870[];   // 0x00000001416DE870
extern const char g_00000001416DE350[];   // 0x00000001416DE350
extern const char g_00000001416DDA48[];   // 0x00000001416DDA48
extern const char g_00000001416DDD40[];   // 0x00000001416DDD40
static void* AuthorizedData_default_instance_;   // 0x0000000141D20608
extern void* g_00000001416DD900[];   // 0x00000001416DD900
static void* g_0000000141D20620;   // 0x0000000141D20620
static void* g_0000000141E77140;   // 0x0000000141E77140
extern const char g_00000001416DD520[];   // 0x00000001416DD520
static void* IgrAddress_default_instance_;   // 0x0000000141D206C0
extern const char g_00000001416DE018[];   // 0x00000001416DE018
static void* g_0000000141D205F0;   // 0x0000000141D205F0
extern const char g_00000001416DD488[];   // 0x00000001416DD488
extern char g_00000001416DEB10[];   // 0x00000001416DEB10
static void* g_0000000141D20678;   // 0x0000000141D20678
extern const char g_00000001416DD868[];   // 0x00000001416DD868
static Deletable_0000000141140B10* g_0000000141D20958;   // 0x0000000141D20958
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_00000001410EF3A0();   // 0x00000001410EF3A0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x00000001410EFAA0

void sub_0000000140A06B30(const void* pEncoded, int nSize);   // 0x0000000140A06B30
void* sub_00000001409F0070();   // 0x00000001409F0070
void sub_00000001409F0110(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x00000001409F0110
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_00000001409F0070();
    sub_00000001409F0110(pFactory, szFile, pfnRegister);
}


struct Object1_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    char pad1C[0x4];
    Object1_1410EFAA0()
    {
        pVtbl = g_00000001416DE3E8;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    int n20;
    char pad24[0x4];
    Object2_1410EFAA0()
    {
        pVtbl = g_00000001416DE5B0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    int n20;
    char pad24[0x4];
    Object3_1410EFAA0()
    {
        pVtbl = g_00000001416DE220;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    void* p38;
    Object4_1410EFAA0()
    {
        pVtbl = g_00000001416DD6F8;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        p30 = (void*)pEmpty;
        p38 = (void*)pEmpty;
        p28 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object5_1410EFAA0()
    {
        pVtbl = g_00000001416DD5B8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    Object6_1410EFAA0()
    {
        pVtbl = g_00000001416DE7C0;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    Object7_1410EFAA0()
    {
        pVtbl = g_00000001416DE480;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    void* p20;
    void* p28;
    int n30;
    char pad34[0x4];
    void* p38;
    void* p40;
    int n48;
    char pad4C[0x4];
    void* p50;
    void* p58;
    void* p60;
    int n68;
    char pad6C[0x4];
    Object8_1410EFAA0()
    {
        pVtbl = g_00000001416DE188;
        p08 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0;
        p38 = nullptr;
        p40 = nullptr;
        n48 = 0;
        p58 = nullptr;
        p60 = nullptr;
        n68 = 0;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        p50 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    int n20;
    int n24;
    Object9_1410EFAA0()
    {
        pVtbl = g_00000001416DE9C8;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        n24 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object10_1410EFAA0()
    {
        pVtbl = g_00000001416DE2B8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object11_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    bool n1C;
    char pad1D[0x3];
    Object11_1410EFAA0()
    {
        pVtbl = g_00000001416DDAE0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n18 = 0;
        n1C = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object12_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    void* p38;
    void* p40;
    void* p48;
    Object12_1410EFAA0()
    {
        pVtbl = g_00000001416DEA60;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object13_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    char pad28[0x8];
    Object13_1410EFAA0()
    {
        pVtbl = g_00000001416DDDD8;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object15_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    Object15_1410EFAA0()
    {
        pVtbl = g_00000001416DDB78;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n18 = 0;
        n1C = 1;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object16_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    int n38;
    char pad3C[0x4];
    Object16_1410EFAA0()
    {
        pVtbl = g_00000001416DD7B0;
        p08 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        p20 = nullptr;
        n38 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object17_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object17_1410EFAA0()
    {
        pVtbl = g_00000001416DDCA8;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p28 = (void*)pEmpty;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object18_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    int n38;
    char pad3C[0x4];
    void* p40;
    int n48;
    char pad4C[0x4];
    Object18_1410EFAA0()
    {
        pVtbl = g_00000001416DDC10;
        p08 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        n38 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p18 = nullptr;
        n48 = 0;
        p40 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object19_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    short n20;
    bool n22;
    char pad23[0x5];
    Object19_1410EFAA0()
    {
        pVtbl = g_00000001416DE518;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
        p18 = nullptr;
        n22 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object20_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    int n20;
    int n24;
    Object20_1410EFAA0()
    {
        pVtbl = g_00000001416DD998;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        n24 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object21_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object21_1410EFAA0()
    {
        pVtbl = g_00000001416DD650;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = nullptr;
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object22_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object22_1410EFAA0()
    {
        pVtbl = g_00000001416DE908;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object23_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    int n38;
    char pad3C[0x4];
    Object23_1410EFAA0()
    {
        pVtbl = g_00000001416DE690;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = nullptr;
        p18 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        n38 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object24_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object24_1410EFAA0()
    {
        pVtbl = g_00000001416DDF80;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object25_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object25_1410EFAA0()
    {
        pVtbl = g_00000001416DD3F0;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        p20 = (void*)pEmpty;
        n28 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object26_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    void* p20;
    Object26_1410EFAA0()
    {
        pVtbl = g_00000001416DE728;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        p20 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object27_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    int n30;
    char pad34[0x4];
    Object27_1410EFAA0()
    {
        pVtbl = g_00000001416DD358;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n30 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object28_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    bool n1C;
    char pad1D[0x3];
    Object28_1410EFAA0()
    {
        pVtbl = g_00000001416DEBE0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n18 = 0;
        n1C = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object29_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    void* p38;
    int n40;
    char pad44[0x4];
    void* p48;
    void* p50;
    int n58;
    char pad5C[0x4];
    void* p60;
    void* p68;
    int n70;
    char pad74[0x4];
    void* p78;
    void* p80;
    Object29_1410EFAA0()
    {
        pVtbl = g_00000001416DE0E0;
        p08 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        n40 = 0;
        p48 = nullptr;
        p50 = nullptr;
        n58 = 0;
        p60 = nullptr;
        p68 = nullptr;
        n70 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        p78 = nullptr;
        p80 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object30_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object30_1410EFAA0()
    {
        pVtbl = g_00000001416DE870;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object31_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    Object31_1410EFAA0()
    {
        pVtbl = g_00000001416DE350;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object32_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object32_1410EFAA0()
    {
        pVtbl = g_00000001416DDA48;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object33_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object33_1410EFAA0()
    {
        pVtbl = g_00000001416DDD40;
        p08 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object34_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    char pad18[0x8];
    int n20;
    char pad24[0x4];
    Object34_1410EFAA0()
    {
        pVtbl = (const char*)g_00000001416DD900;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object35_1410EFAA0
{
    char a00[16];
    unsigned aHasBits[1];
    int nCachedSize;
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object36_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    int n20;
    char pad24[0x4];
    Object36_1410EFAA0()
    {
        pVtbl = g_00000001416DD520;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        n20 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object37_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    char pad1C[0x4];
    Object37_1410EFAA0()
    {
        pVtbl = g_00000001416DE018;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n18 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object38_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    void* p38;
    void* p40;
    void* p48;
    void* p50;
    int n58;
    short n5C;
    char pad5E[0x2];
    void* p60;
    Object38_1410EFAA0()
    {
        pVtbl = g_00000001416DD488;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        p20 = (void*)pEmpty;
        p28 = (void*)pEmpty;
        p30 = (void*)pEmpty;
        p38 = (void*)pEmpty;
        p40 = (void*)pEmpty;
        p48 = (void*)pEmpty;
        p50 = nullptr;
        n58 = 0;
        n5C = 0;
        p60 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object39_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    bool n20;
    char pad21[0x7];
    Object39_1410EFAA0()
    {
        pVtbl = g_00000001416DEB10;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object40_1410EFAA0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object40_1410EFAA0()
    {
        pVtbl = g_00000001416DD868;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1410EFAA0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1410EFAA0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206D8;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1410EFAA0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D20958;
        if (g_0000000141D20680 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141D20680;
        if (g_0000000141D206F8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141D206F8;
        if (g_0000000141D20668 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141D20668;
        if (g_0000000141D206B8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x40) = (void*)g_0000000141D206B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_1410EFAA0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20690 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x78) = (void*)g_0000000141D20690;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_1410EFAA0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20628 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20628;
        if (g_0000000141D20620 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141D20620;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_1410EFAA0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206F0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206F0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links7_1410EFAA0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141D206D0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141D206D0::default_instance_;
        if (g_0000000141D205F8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D205F8;
        if (ParentalControlInfo_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)ParentalControlInfo_default_instance_;
        if (g_0000000141D20618 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x78) = (void*)g_0000000141D20618;
        if (PlayScheduleRestriction_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x80) = (void*)PlayScheduleRestriction_default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links8_1410EFAA0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141D20710::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141D20710::default_instance_;
        if (g_0000000141D206F8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206F8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links9_1410EFAA0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (GameLevelInfo_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)GameLevelInfo_default_instance_;
        if (g_0000000141D20688 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D20688;
        if (g_0000000141D20698 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141D20698;
        if (RAFInfo_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)RAFInfo_default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links10_1410EFAA0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141D20640::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141D20640::default_instance_;
        if (g_0000000141D206B8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206B8;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)g_0000000141E77140 + 0x0) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links11_1410EFAA0
{
    __forceinline void InitAsDefaultInstance()
    {
        *(void**)((char*)this + 0x10) = (void*)g_0000000141CFBD30;
        *(int*)((char*)g_0000000141E77140 + 0x8) = 0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links12_1410EFAA0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D205F0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x60) = (void*)g_0000000141D205F0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links13_1410EFAA0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20678 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20678;
        if (g_0000000141D20678 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D20678;
    }
};

// 0x00000001410EFAA0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 1075 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\account_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 1076
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fmessage_options_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
    sub_0000000140A06B30(g_00000001416DB650, 7386);
    InternalRegisterGeneratedFile("bgs/low/pb/client/account_types.proto", (void (*)(void*, void*))&sub_00000001410EEBE0);
    g_0000000141D206D8 = (void*)new Object1_1410EFAA0;
    g_0000000141D20670 = (void*)new Object2_1410EFAA0;
    g_0000000141D206E8 = (void*)new Object3_1410EFAA0;
    Instance_141D20650::default_instance_ = (Settings_1410F2F60*)new Object4_1410EFAA0;
    Instance_141D20718::default_instance_ = (void*)new Object5_1410EFAA0;
    g_0000000141D206E0 = (void*)new Object6_1410EFAA0;
    g_0000000141D20700 = (void*)new Object7_1410EFAA0;
    g_0000000141D206F8 = (void*)new Object8_1410EFAA0;
    g_0000000141D206B8 = (void*)new Object9_1410EFAA0;
    g_0000000141D20680 = (void*)new Object10_1410EFAA0;
    g_0000000141D20668 = (void*)new Object11_1410EFAA0;
    Instance_141D20638::default_instance_ = (Owner_17BEC0*)new Object12_1410EFAA0;
    g_0000000141D20690 = (void*)new Object13_1410EFAA0;
    Instance_141D206D0::default_instance_ = (Message_1410F8230*)new Message_1410F8130;
    g_0000000141D205F8 = (void*)new Object15_1410EFAA0;
    ParentalControlInfo_default_instance_ = (void*)new Object16_1410EFAA0;
    PlayScheduleRestriction_default_instance_ = (void*)new Object17_1410EFAA0;
    GameLevelInfo_default_instance_ = (void*)new Object18_1410EFAA0;
    g_0000000141D20688 = (void*)new Object19_1410EFAA0;
    g_0000000141D206B0 = (void*)new Object20_1410EFAA0;
    g_0000000141D20698 = (void*)new Object21_1410EFAA0;
    RAFInfo_default_instance_ = (void*)new Object22_1410EFAA0;
    Instance_141D20630::default_instance_ = (Message_1410FECB0*)new Object23_1410EFAA0;
    Instance_141D206A0::default_instance_ = (Message_1410FFC80*)new Object24_1410EFAA0;
    g_0000000141D20628 = (void*)new Object25_1410EFAA0;
    g_0000000141D206F0 = (void*)new Object26_1410EFAA0;
    g_0000000141D20660 = (void*)new Object27_1410EFAA0;
    g_0000000141D20618 = (void*)new Object28_1410EFAA0;
    Instance_141D20710::default_instance_ = (Message_141101620*)new Object29_1410EFAA0;
    Instance_141D20648::default_instance_ = (Message*)new Object30_1410EFAA0;
    Instance_141D20640::default_instance_ = (Message*)new Object31_1410EFAA0;
    Instance_141D205E8::default_instance_ = (Message*)new Object32_1410EFAA0;
    AuthorizedData_default_instance_ = (void*)new Object33_1410EFAA0;
    g_0000000141D20620 = (void*)new Object34_1410EFAA0;
    g_0000000141E77140 = (void*)new Object35_1410EFAA0();
    IgrAddress_default_instance_ = (void*)new Object36_1410EFAA0;
    g_0000000141D205F0 = (void*)new Object37_1410EFAA0;
    Instance_141D20600::default_instance_ = (Object_141107F70*)new Object38_1410EFAA0;
    g_0000000141D20678 = (void*)new Object39_1410EFAA0;
    Instance_141D206C8::default_instance_ = (Object_141109290*)new Object40_1410EFAA0;
    ((Links1_1410EFAA0*)Instance_141D20650::default_instance_)->InitAsDefaultInstance();
    ((Links2_1410EFAA0*)Instance_141D20718::default_instance_)->InitAsDefaultInstance();
    ((Links3_1410EFAA0*)Instance_141D20638::default_instance_)->InitAsDefaultInstance();
    ((Links4_1410EFAA0*)Instance_141D206D0::default_instance_)->InitAsDefaultInstance();
    ((Links5_1410EFAA0*)Instance_141D20630::default_instance_)->InitAsDefaultInstance();
    ((Links6_1410EFAA0*)Instance_141D206A0::default_instance_)->InitAsDefaultInstance();
    ((Links7_1410EFAA0*)Instance_141D20710::default_instance_)->InitAsDefaultInstance();
    ((Links8_1410EFAA0*)Instance_141D20648::default_instance_)->InitAsDefaultInstance();
    ((Links9_1410EFAA0*)Instance_141D20640::default_instance_)->InitAsDefaultInstance();
    ((Links10_1410EFAA0*)Instance_141D205E8::default_instance_)->InitAsDefaultInstance();
    ((Links11_1410EFAA0*)g_0000000141E77140)->InitAsDefaultInstance();
    ((Links12_1410EFAA0*)Instance_141D20600::default_instance_)->InitAsDefaultInstance();
    ((Links13_1410EFAA0*)Instance_141D206C8::default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570(&sub_00000001410EF3A0);
}
