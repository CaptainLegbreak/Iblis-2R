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
// Message_141D20D18::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20D18
{
static Message* default_instance_;   // 0x0000000141D20D18
}
// Message_141D20C78::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20C78
{
static Message* default_instance_;   // 0x0000000141D20C78
}
// Message_141D20C88::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20C88
{
static Message* default_instance_;   // 0x0000000141D20C88
}
// Message_141D20CB0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20CB0
{
static Message* default_instance_;   // 0x0000000141D20CB0
}
// Message_141D20C38::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20C38
{
static Message* default_instance_;   // 0x0000000141D20C38
}
// Message_141D20D10::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20D10
{
static Message* default_instance_;   // 0x0000000141D20D10
}
// Message_14118D9D0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_14118D9D0;
namespace Instance_141D20C68
{
static Message_14118D9D0* default_instance_;   // 0x0000000141D20C68
}
// Message_141D20CD8::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20CD8
{
static Message* default_instance_;   // 0x0000000141D20CD8
}
// Message_141D20C80::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20C80
{
static Message* default_instance_;   // 0x0000000141D20C80
}
// Message_141D20CD0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20CD0
{
static Message* default_instance_;   // 0x0000000141D20CD0
}
// Message_141D20C90::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20C90
{
static Message* default_instance_;   // 0x0000000141D20C90
}
// Message_141D20CF0::default_instance_, file-local here: the link knew that nobody takes its address
namespace Instance_141D20CF0
{
static void* default_instance_;   // 0x0000000141D20CF0
}
// Message_141D20C48::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141D20C48;
namespace Instance_141D20C48
{
static Message_141D20C48* default_instance_;   // 0x0000000141D20C48
}
// Message_141D20D00::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20D00
{
static Message* default_instance_;   // 0x0000000141D20D00
}
// Message_141D20C40::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141D20C40;
namespace Instance_141D20C40
{
static Message_141D20C40* default_instance_;   // 0x0000000141D20C40
}
// Message_141D20C60::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20C60
{
static Message* default_instance_;   // 0x0000000141D20C60
}
// Message_141D20CE0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20CE0
{
static Message* default_instance_;   // 0x0000000141D20CE0
}
// Message_141D20C98::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141D20C98;
namespace Instance_141D20C98
{
static Message_141D20C98* default_instance_;   // 0x0000000141D20C98
}
// Message_141D20CC0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20CC0
{
static Message* default_instance_;   // 0x0000000141D20CC0
}
// Message_141D20C58::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141D20C58;
namespace Instance_141D20C58
{
static Message_141D20C58* default_instance_;   // 0x0000000141D20C58
}
// Message_141D20CA0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20CA0
{
static Message* default_instance_;   // 0x0000000141D20CA0
}
// Message_141D20C50::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20C50
{
static Message* default_instance_;   // 0x0000000141D20C50
}
// Message_141195570::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141195570;
namespace Instance_141D20CF8
{
static Message_141195570* default_instance_;   // 0x0000000141D20CF8
}
// Message_141D20D08::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20D08
{
static Message* default_instance_;   // 0x0000000141D20D08
}
// Settings_1410F2F60::default_instance_, file-local here: the link knew that nobody takes its address
struct Settings_1410F2F60;
namespace Instance_141D20650
{
static Settings_1410F2F60* default_instance_;   // 0x0000000141D20650
}
// Message_141101620::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141101620;
namespace Instance_141D20710
{
static Message_141101620* default_instance_;   // 0x0000000141D20710
}
// Message_141D20640::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20640
{
static Message* default_instance_;   // 0x0000000141D20640
}
// Message_1410FECB0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1410FECB0;
namespace Instance_141D20630
{
static Message_1410FECB0* default_instance_;   // 0x0000000141D20630
}
// Message_141D20600::default_instance_, file-local here: the link knew that nobody takes its address
struct Object_141107F70;
namespace Instance_141D20600
{
static Object_141107F70* default_instance_;   // 0x0000000141D20600
}
// Message_141D206C8::default_instance_, file-local here: the link knew that nobody takes its address
struct Object_141109290;
namespace Instance_141D206C8
{
static Object_141109290* default_instance_;   // 0x0000000141D206C8
}
// Message_1410FFC80::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1410FFC80;
namespace Instance_141D206A0
{
static Message_1410FFC80* default_instance_;   // 0x0000000141D206A0
}

struct Message;
struct ProtoString_14132B2C0;
struct Message_14118D9D0;
struct Message_141D20C48;
struct Message_141D20C40;
struct Message_141D20C98;
struct Message_141D20C58;
struct Message_141195570;
struct Settings_1410F2F60;
struct Deletable_0000000141140B10;
struct Message_141101620;
struct Message_1410FECB0;
struct Object_141107F70;
struct Object_141109290;
struct Message_1410FFC80;
struct Message_141D20D18;
struct Message_141D20C78;
struct Message_141D20C88;
struct Message_141D20CB0;
struct Message_141D20C38;
struct Message_141D20D10;
struct Message_141D20CD8;
struct Message_141D20C80;
struct Message_141D20CD0;
struct Message_141D20C90;
struct Message_141D20CF0;
struct Message_141D20D00;
struct Message_141D20C60;
struct Message_141D20CE0;
struct Message_141D20CC0;
struct Message_141D20CA0;
struct Message_141D20C50;
struct Message_141D20D08;
struct Message_141D20640;
struct Message_141D20600;
struct Message_141D206C8;
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x00000001410EFAA0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();   // 0x0000000141140B80
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x00000001411E5930
extern const char g_00000001416EFB50[];   // 0x00000001416EFB50
void sub_00000001411885C0(void* p1, void* p2);   // 0x00000001411885C0
extern const char g_00000001416F1E98[];   // 0x00000001416F1E98
extern const char g_00000001416F2358[];   // 0x00000001416F2358
extern const char g_00000001416F1570[];   // 0x00000001416F1570
extern void* g_00000001416F2060[];   // 0x00000001416F2060
// file-local here: the link knew that nobody takes the address of a default instance pointer
static void* g_0000000141D20CA8;   // 0x0000000141D20CA8
extern void* g_00000001416F2190[];   // 0x00000001416F2190
static void* g_0000000141D20CB8;   // 0x0000000141D20CB8
extern void* g_00000001416F1B08[];   // 0x00000001416F1B08
extern const char g_00000001416F1BA0[];   // 0x00000001416F1BA0
extern const char g_00000001416F19A8[];   // 0x00000001416F19A8
extern const char g_00000001416F16A0[];   // 0x00000001416F16A0
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
static void* g_0000000141D20CE8;   // 0x0000000141D20CE8
extern char g_00000001416F1F30[];   // 0x00000001416F1F30
extern const char g_00000001416F1FC8[];   // 0x00000001416F1FC8
extern const char g_00000001416F1D68[];   // 0x00000001416F1D68
extern void* g_00000001416F1608[];   // 0x00000001416F1608
static void* g_0000000141D20CC8;   // 0x0000000141D20CC8
extern const char g_00000001416F1738[];   // 0x00000001416F1738
extern const char g_00000001416F1C38[];   // 0x00000001416F1C38
extern void* g_00000001416F1900[];   // 0x00000001416F1900
extern const char g_00000001416F2228[];   // 0x00000001416F2228
extern const char g_00000001416F1CD0[];   // 0x00000001416F1CD0
extern const char g_00000001416F23F0[];   // 0x00000001416F23F0
extern const char g_00000001416F14D8[];   // 0x00000001416F14D8
extern void* g_00000001416F1E00[];   // 0x00000001416F1E00
static void* g_0000000141D20C70;   // 0x0000000141D20C70
extern const char g_00000001416F1868[];   // 0x00000001416F1868
extern const char g_00000001416F2488[];   // 0x00000001416F2488
extern const char g_00000001416F22C0[];   // 0x00000001416F22C0
extern const char g_00000001416F1A58[];   // 0x00000001416F1A58
extern const char g_00000001416F2520[];   // 0x00000001416F2520
extern const char g_00000001416F20F8[];   // 0x00000001416F20F8
extern const char g_00000001416F17D0[];   // 0x00000001416F17D0
extern const char g_00000001416F1440[];   // 0x00000001416F1440
static void* g_0000000141D206D8;   // 0x0000000141D206D8
static void* g_0000000141D206E8;   // 0x0000000141D206E8
static Deletable_0000000141140B10* g_0000000141D20958;   // 0x0000000141D20958
static void* g_0000000141D20680;   // 0x0000000141D20680
static void* g_0000000141D206F8;   // 0x0000000141D206F8
static void* g_0000000141D20668;   // 0x0000000141D20668
static void* g_0000000141D206B8;   // 0x0000000141D206B8
static void* g_0000000141D206B0;   // 0x0000000141D206B0
static void* g_0000000141D206F0;   // 0x0000000141D206F0
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_0000000141188B90();   // 0x0000000141188B90

void sub_0000000140A06B30(const void* pEncoded, int nSize);   // 0x0000000140A06B30
void* sub_00000001409F0070();   // 0x00000001409F0070
void sub_00000001409F0110(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x00000001409F0110
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_00000001409F0070();
    sub_00000001409F0110(pFactory, szFile, pfnRegister);
}


struct Object1_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    bool n20;
    char pad21[0x7];
    Object1_1411890A0()
    {
        pVtbl = g_00000001416F1E98;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        n20 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object2_1411890A0()
    {
        pVtbl = g_00000001416F2358;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    bool n28;
    char pad29[0x7];
    Object3_1411890A0()
    {
        pVtbl = g_00000001416F1570;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object4_1411890A0()
    {
        pVtbl = (const char*)g_00000001416F2060;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object5_1411890A0()
    {
        pVtbl = (const char*)g_00000001416F2190;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    Object6_1411890A0()
    {
        pVtbl = g_00000001416F1B08;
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

struct Object7_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object7_1411890A0()
    {
        pVtbl = (char*)g_00000001416F1BA0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object8_1411890A0()
    {
        pVtbl = g_00000001416F19A8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object9_1411890A0()
    {
        pVtbl = g_00000001416F16A0;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    Object10_1411890A0()
    {
        pVtbl = g_00000001416F1F30;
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

struct Object11_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object11_1411890A0()
    {
        pVtbl = g_00000001416F1FC8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object12_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object12_1411890A0()
    {
        pVtbl = g_00000001416F1D68;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object13_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object13_1411890A0()
    {
        pVtbl = (const char*)g_00000001416F1608;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object14_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object14_1411890A0()
    {
        pVtbl = g_00000001416F1738;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object15_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object15_1411890A0()
    {
        pVtbl = g_00000001416F1C38;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object16_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object16_1411890A0()
    {
        pVtbl = g_00000001416F1900;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p28 = (void*)pEmpty;
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object17_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object17_1411890A0()
    {
        pVtbl = g_00000001416F2228;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object18_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object18_1411890A0()
    {
        pVtbl = g_00000001416F1CD0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object19_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object19_1411890A0()
    {
        pVtbl = g_00000001416F23F0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object20_1411890A0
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
    bool n38;
    char pad39[0x7];
    Object20_1411890A0()
    {
        pVtbl = g_00000001416F14D8;
        p08 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        n38 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object21_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object21_1411890A0()
    {
        pVtbl = (const char*)g_00000001416F1E00;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object22_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object22_1411890A0()
    {
        pVtbl = g_00000001416F1868;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object23_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object23_1411890A0()
    {
        pVtbl = g_00000001416F2488;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object24_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object24_1411890A0()
    {
        pVtbl = g_00000001416F22C0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object25_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object25_1411890A0()
    {
        pVtbl = g_00000001416F1A58;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object26_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    bool n30;
    char pad31[0x7];
    Object26_1411890A0()
    {
        pVtbl = g_00000001416F2520;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object27_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    bool n30;
    char pad31[0x7];
    Object27_1411890A0()
    {
        pVtbl = g_00000001416F20F8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object28_1411890A0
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
    Object28_1411890A0()
    {
        pVtbl = g_00000001416F17D0;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p30 = nullptr;
        p38 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object29_1411890A0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object29_1411890A0()
    {
        pVtbl = g_00000001416F1440;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141D20650::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141D20650::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206D8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
        if (g_0000000141D20680 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141D20680;
        if (g_0000000141D206F8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141D206F8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_1411890A0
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
struct Links6_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206D8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links7_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D20958;
        if (g_0000000141D20668 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141D20668;
        if (g_0000000141D206B8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141D206B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links8_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141D20640::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141D20640::default_instance_;
        if (g_0000000141D206B8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links9_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links10_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links11_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141D20630::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141D20630::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links12_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D20958;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links13_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206B0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206B0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links14_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links15_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206F0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206F0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links16_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links17_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links18_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141D20600::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141D20600::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links19_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D20958 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D20958;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links20_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141D206C8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141D206C8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links21_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141D20710::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141D20710::default_instance_;
        if (g_0000000141D206F8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141D206F8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links22_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141D20640::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141D20640::default_instance_;
        if (g_0000000141D206B8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141D206B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links23_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206F8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141D206F8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links24_1411890A0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D206A0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D206A0::default_instance_;
    }
};

// 0x00000001411890A0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_service_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 733 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\account_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 734
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A06B30(g_00000001416EFB50, 6221);
    InternalRegisterGeneratedFile("bgs/low/pb/client/account_service.proto", (void (*)(void*, void*))&sub_00000001411885C0);
    Instance_141D20D18::default_instance_ = (Message*)new Object1_1411890A0;
    Instance_141D20C78::default_instance_ = (Message*)new Object2_1411890A0;
    Instance_141D20C88::default_instance_ = (Message*)new Object3_1411890A0;
    g_0000000141D20CA8 = (void*)new Object4_1411890A0;
    g_0000000141D20CB8 = (void*)new Object5_1411890A0;
    Instance_141D20CB0::default_instance_ = (Message*)new Object6_1411890A0;
    Instance_141D20C38::default_instance_ = (Message*)new Object7_1411890A0;
    Instance_141D20D10::default_instance_ = (Message*)new Object8_1411890A0;
    g_0000000141D20CE8 = (void*)new Object9_1411890A0;
    Instance_141D20C68::default_instance_ = (Message_14118D9D0*)new Object10_1411890A0;
    Instance_141D20CD8::default_instance_ = (Message*)new Object11_1411890A0;
    Instance_141D20C80::default_instance_ = (Message*)new Object12_1411890A0;
    g_0000000141D20CC8 = (void*)new Object13_1411890A0;
    Instance_141D20CD0::default_instance_ = (Message*)new Object14_1411890A0;
    Instance_141D20C90::default_instance_ = (Message*)new Object15_1411890A0;
    Instance_141D20CF0::default_instance_ = (void*)new Object16_1411890A0;
    Instance_141D20C48::default_instance_ = (Message_141D20C48*)new Object17_1411890A0;
    Instance_141D20D00::default_instance_ = (Message*)new Object18_1411890A0;
    Instance_141D20C40::default_instance_ = (Message_141D20C40*)new Object19_1411890A0;
    Instance_141D20C60::default_instance_ = (Message*)new Object20_1411890A0;
    g_0000000141D20C70 = (void*)new Object21_1411890A0;
    Instance_141D20CE0::default_instance_ = (Message*)new Object22_1411890A0;
    Instance_141D20C98::default_instance_ = (Message_141D20C98*)new Object23_1411890A0;
    Instance_141D20CC0::default_instance_ = (Message*)new Object24_1411890A0;
    Instance_141D20C58::default_instance_ = (Message_141D20C58*)new Object25_1411890A0;
    Instance_141D20CA0::default_instance_ = (Message*)new Object26_1411890A0;
    Instance_141D20C50::default_instance_ = (Message*)new Object27_1411890A0;
    Instance_141D20CF8::default_instance_ = (Message_141195570*)new Object28_1411890A0;
    Instance_141D20D08::default_instance_ = (Message*)new Object29_1411890A0;
    ((Links1_1411890A0*)Instance_141D20D18::default_instance_)->InitAsDefaultInstance();
    ((Links2_1411890A0*)Instance_141D20C78::default_instance_)->InitAsDefaultInstance();
    ((Links3_1411890A0*)Instance_141D20C88::default_instance_)->InitAsDefaultInstance();
    ((Links4_1411890A0*)Instance_141D20CB0::default_instance_)->InitAsDefaultInstance();
    ((Links5_1411890A0*)Instance_141D20C38::default_instance_)->InitAsDefaultInstance();
    ((Links6_1411890A0*)Instance_141D20D10::default_instance_)->InitAsDefaultInstance();
    ((Links7_1411890A0*)Instance_141D20C68::default_instance_)->InitAsDefaultInstance();
    ((Links8_1411890A0*)Instance_141D20CD8::default_instance_)->InitAsDefaultInstance();
    ((Links9_1411890A0*)Instance_141D20C80::default_instance_)->InitAsDefaultInstance();
    ((Links10_1411890A0*)Instance_141D20CD0::default_instance_)->InitAsDefaultInstance();
    ((Links11_1411890A0*)Instance_141D20C90::default_instance_)->InitAsDefaultInstance();
    ((Links12_1411890A0*)Instance_141D20CF0::default_instance_)->InitAsDefaultInstance();
    ((Links13_1411890A0*)Instance_141D20C48::default_instance_)->InitAsDefaultInstance();
    ((Links14_1411890A0*)Instance_141D20D00::default_instance_)->InitAsDefaultInstance();
    ((Links15_1411890A0*)Instance_141D20C40::default_instance_)->InitAsDefaultInstance();
    ((Links16_1411890A0*)Instance_141D20C60::default_instance_)->InitAsDefaultInstance();
    ((Links17_1411890A0*)Instance_141D20CE0::default_instance_)->InitAsDefaultInstance();
    ((Links18_1411890A0*)Instance_141D20C98::default_instance_)->InitAsDefaultInstance();
    ((Links19_1411890A0*)Instance_141D20CC0::default_instance_)->InitAsDefaultInstance();
    ((Links20_1411890A0*)Instance_141D20C58::default_instance_)->InitAsDefaultInstance();
    ((Links21_1411890A0*)Instance_141D20CA0::default_instance_)->InitAsDefaultInstance();
    ((Links22_1411890A0*)Instance_141D20C50::default_instance_)->InitAsDefaultInstance();
    ((Links23_1411890A0*)Instance_141D20CF8::default_instance_)->InitAsDefaultInstance();
    ((Links24_1411890A0*)Instance_141D20D08::default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570(&sub_0000000141188B90);
}
