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
// Message_141D20B00::default_instance_, file-local here: the link knew that nobody takes its address
namespace Instance_141D20B00
{
static void* default_instance_;   // 0x0000000141D20B00
}
// Message_141D20B88::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20B88
{
static Message* default_instance_;   // 0x0000000141D20B88
}
// Message1411E2A20::default_instance_, file-local here: the link knew that nobody takes its address
struct Message1411E2A20;
namespace Instance_141D20AC8
{
static Message1411E2A20* default_instance_;   // 0x0000000141D20AC8
}
// Message_141D20B58::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20B58
{
static Message* default_instance_;   // 0x0000000141D20B58
}
// Message_141D20AD8::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20AD8
{
static Message* default_instance_;   // 0x0000000141D20AD8
}
// Message_141D20B20::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20B20
{
static Message* default_instance_;   // 0x0000000141D20B20
}
// Message_141D20B50::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20B50
{
static Message* default_instance_;   // 0x0000000141D20B50
}
// Message_141D20A98::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20A98
{
static Message* default_instance_;   // 0x0000000141D20A98
}
// Message_141D20AD0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20AD0
{
static Message* default_instance_;   // 0x0000000141D20AD0
}
// Message1411E5FD0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message1411E5FD0;
namespace Instance_141D20AF0
{
static Message1411E5FD0* default_instance_;   // 0x0000000141D20AF0
}
// Message_141D20B80::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20B80
{
static Message* default_instance_;   // 0x0000000141D20B80
}
// Owner_1411635F0::default_instance_, file-local here: the link knew that nobody takes its address
struct Owner_1411635F0;
namespace Instance_141D20B48
{
static Owner_1411635F0* default_instance_;   // 0x0000000141D20B48
}
// Message_141D20AF8::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20AF8
{
static Message* default_instance_;   // 0x0000000141D20AF8
}
// Message_141163FE0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141163FE0;
namespace Instance_141D20B30
{
static Message_141163FE0* default_instance_;   // 0x0000000141D20B30
}
// Message_141164A70::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141164A70;
namespace Instance_141D20B68
{
static Message_141164A70* default_instance_;   // 0x0000000141D20B68
}
// Message_141165190::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141165190;
namespace Instance_141D20AE8
{
static Message_141165190* default_instance_;   // 0x0000000141D20AE8
}
// Message_141165C20::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141165C20;
namespace Instance_141D20B28
{
static Message_141165C20* default_instance_;   // 0x0000000141D20B28
}
// Message_141D20B78::default_instance_, file-local here: the link knew that nobody takes its address
namespace Instance_141D20B78
{
static void* default_instance_;   // 0x0000000141D20B78
}
// Message_141D20B08::default_instance_, file-local here: the link knew that nobody takes its address
namespace Instance_141D20B08
{
static void* default_instance_;   // 0x0000000141D20B08
}
// Message_141167550::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141167550;
namespace Instance_141D20B38
{
static Message_141167550* default_instance_;   // 0x0000000141D20B38
}
// Message_141168060::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141168060;
namespace Instance_141D20B10
{
static Message_141168060* default_instance_;   // 0x0000000141D20B10
}
// Message_141168A00::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141168A00;
namespace Instance_141D20AE0
{
static Message_141168A00* default_instance_;   // 0x0000000141D20AE0
}
// Message_1411691A0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411691A0;
namespace Instance_141D20B70
{
static Message_1411691A0* default_instance_;   // 0x0000000141D20B70
}
// Message_141169780::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141169780;
namespace Instance_141D20B60
{
static Message_141169780* default_instance_;   // 0x0000000141D20B60
}
// Message_14116A0F0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_14116A0F0;
namespace Instance_141D20B40
{
static Message_14116A0F0* default_instance_;   // 0x0000000141D20B40
}
// Message_14116ADC0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_14116ADC0;
namespace Instance_141D20AB8
{
static Message_14116ADC0* default_instance_;   // 0x0000000141D20AB8
}
// Message_141D20AA0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141D20AA0;
namespace Instance_141D20AA0
{
static Message_141D20AA0* default_instance_;   // 0x0000000141D20AA0
}
// Message_141D20AB0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141D20AB0;
namespace Instance_141D20AB0
{
static Message_141D20AB0* default_instance_;   // 0x0000000141D20AB0
}
// Message1411F1A90::default_instance_, file-local here: the link knew that nobody takes its address
struct Message1411F1A90;
namespace Instance_141D20A70
{
static Message1411F1A90* default_instance_;   // 0x0000000141D20A70
}
// Message_14116D3A0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_14116D3A0;
namespace Instance_141D20A88
{
static Message_14116D3A0* default_instance_;   // 0x0000000141D20A88
}
// Message1411F2EC0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message1411F2EC0;
namespace Instance_141D20A78
{
static Message1411F2EC0* default_instance_;   // 0x0000000141D20A78
}
// Message_141D20A80::default_instance_, file-local here: the link knew that nobody takes its address
namespace Instance_141D20A80
{
static void* default_instance_;   // 0x0000000141D20A80
}
// Message1411F45D0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message1411F45D0;
namespace Instance_141D20A90
{
static Message1411F45D0* default_instance_;   // 0x0000000141D20A90
}
// Message1411F51E0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message1411F51E0;
namespace Instance_141D20A68
{
static Message1411F51E0* default_instance_;   // 0x0000000141D20A68
}
// Message1411F5C80::default_instance_, file-local here: the link knew that nobody takes its address
struct Message1411F5C80;
namespace Instance_141D20A60
{
static Message1411F5C80* default_instance_;   // 0x0000000141D20A60
}
// Message_141171590::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141171590;
namespace Instance_141D20AC0
{
static Message_141171590* default_instance_;   // 0x0000000141D20AC0
}
// Message_1411720B0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411720B0;
namespace Instance_141D20AA8
{
static Message_1411720B0* default_instance_;   // 0x0000000141D20AA8
}
// Settings_14111CD90::default_instance_, file-local here: the link knew that nobody takes its address
struct Settings_14111CD90;
namespace Instance_141D207C0
{
static Settings_14111CD90* default_instance_;   // 0x0000000141D207C0
}
// Message_141D207F0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D207F0
{
static Message* default_instance_;   // 0x0000000141D207F0
}
// Object_141122120::default_instance_, file-local here: the link knew that nobody takes its address
struct Object_141122120;
namespace Instance_141D20770
{
static Object_141122120* default_instance_;   // 0x0000000141D20770
}
// Message_14111DA90::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_14111DA90;
namespace Instance_141D207A8
{
static Message_14111DA90* default_instance_;   // 0x0000000141D207A8
}
// Message_141D20780::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20780
{
static Message* default_instance_;   // 0x0000000141D20780
}
// Message_141D207B8::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D207B8
{
static Message* default_instance_;   // 0x0000000141D207B8
}
// Message_141D20808::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20808
{
static Message* default_instance_;   // 0x0000000141D20808
}
// Message_141D20818::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20818
{
static Message* default_instance_;   // 0x0000000141D20818
}
// Message_141124460::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141124460;
namespace Instance_141D207D0
{
static Message_141124460* default_instance_;   // 0x0000000141D207D0
}
// Message1411AB810::default_instance_, file-local here: the link knew that nobody takes its address
struct Message1411AB810;
namespace Instance_141D207C8
{
static Message1411AB810* default_instance_;   // 0x0000000141D207C8
}
// Message_141D207F8::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D207F8
{
static Message* default_instance_;   // 0x0000000141D207F8
}
// Message_141D20810::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141D20810
{
static Message* default_instance_;   // 0x0000000141D20810
}
// D2Object140BE5890Strc::default_instance_, file-local here: the link knew that nobody takes its address
struct D2Object140BE5890Strc;
namespace Instance_141D207E8
{
static D2Object140BE5890Strc* default_instance_;   // 0x0000000141D207E8
}
// Message1411AC380::default_instance_, file-local here: the link knew that nobody takes its address
struct Message1411AC380;
namespace Instance_141D20778
{
static Message1411AC380* default_instance_;   // 0x0000000141D20778
}

struct Message;
struct Message1411E2A20;
struct Message_14115A430;
struct Message1411E5FD0;
struct Owner_1411635F0;
struct Message_141163FE0;
struct Message_141164A70;
struct Message_141165190;
struct Message_141165C20;
struct Message_141167550;
struct Message_141168060;
struct Message_141168A00;
struct Message_1411691A0;
struct Message_141169780;
struct Message_14116A0F0;
struct ProtoString_14132B2C0;
struct Message_14116ADC0;
struct Message_141D20AA0;
struct Message_141D20AB0;
struct Message1411F1A90;
struct Message_14116D3A0;
struct Message1411F2EC0;
struct Message1411F45D0;
struct Message1411F51E0;
struct Message1411F5C80;
struct Message_141171590;
struct Message_1411720B0;
struct Settings_14111CD90;
struct Object_141122120;
struct Message_14111DA90;
struct Message_141124460;
struct Message1411AB810;
struct D2Object140BE5890Strc;
struct Message1411AC380;
struct Message_141D20B00;
struct Message_141D20B88;
struct Message_141D20B58;
struct Message_141D20AD8;
struct Message_141D20B20;
struct Message_141D20B50;
struct Message_141D20A98;
struct Message_141D20AD0;
struct Message_141D20B80;
struct Message_141D20AF8;
struct Message_141D20B78;
struct Message_141D20B08;
struct Message_141D20A80;
struct Message_141D207F0;
struct Message_141D20780;
struct Message_141D207B8;
struct Message_141D20808;
struct Message_141D20818;
struct Message_141D207F8;
struct Message_141D20810;
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();   // 0x0000000141117700
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x00000001411E5930
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fmessage_types_2eproto();   // 0x0000000141221860
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();   // 0x000000014121F9A0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fvoice_types_2eproto();   // 0x0000000141222280
extern const char g_00000001416E8780[];   // 0x00000001416E8780
void* sub_0000000141159CA0(void* p1, void* p2);   // 0x0000000141159CA0
extern void* g_00000001416EBD18[];   // 0x00000001416EBD18
extern char g_00000001416ECCB8[];   // 0x00000001416ECCB8
extern const char g_00000001416EC270[];   // 0x00000001416EC270
extern const char g_00000001416EBB50[];   // 0x00000001416EBB50
extern const char g_00000001416EC308[];   // 0x00000001416EC308
extern const char g_00000001416ECE80[];   // 0x00000001416ECE80
// file-local here: the link knew that nobody takes the address of a default instance pointer
static Message_14115A430* g_0000000141D20B18;   // 0x0000000141D20B18
extern const char g_00000001416EBEE0[];   // 0x00000001416EBEE0
extern void* g_00000001416ECDE8[];   // 0x00000001416ECDE8
extern const char g_00000001416EC748[];   // 0x00000001416EC748
extern char g_00000001416ECB88[];   // 0x00000001416ECB88
extern const char g_00000001416EBBE8[];   // 0x00000001416EBBE8
extern char g_00000001416ED048[];   // 0x00000001416ED048
extern void* g_00000001416ED190[];   // 0x00000001416ED190
extern char g_00000001416EC618[];   // 0x00000001416EC618
extern void* g_00000001416EC580[];   // 0x00000001416EC580
extern const char g_00000001416ECFB0[];   // 0x00000001416ECFB0
extern void* g_00000001416EC450[];   // 0x00000001416EC450
extern char g_00000001416EC140[];   // 0x00000001416EC140
extern void* g_00000001416EC010[];   // 0x00000001416EC010
extern void* g_00000001416EC0A8[];   // 0x00000001416EC0A8
extern const char g_00000001416ECAF0[];   // 0x00000001416ECAF0
extern const char g_00000001416EBC80[];   // 0x00000001416EBC80
extern const char g_00000001416EC3A0[];   // 0x00000001416EC3A0
extern const char g_00000001416EC7E0[];   // 0x00000001416EC7E0
extern const char g_00000001416EC1D8[];   // 0x00000001416EC1D8
extern const char g_00000001416EC878[];   // 0x00000001416EC878
extern const char g_00000001416ECA58[];   // 0x00000001416ECA58
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_00000001416EBDB0[];   // 0x00000001416EBDB0
extern const char g_00000001416EC4E8[];   // 0x00000001416EC4E8
extern const char g_00000001416ECD50[];   // 0x00000001416ECD50
extern void* g_00000001416ECF18[];   // 0x00000001416ECF18
extern void* g_00000001416ECC20[];   // 0x00000001416ECC20
extern void* g_00000001416EC9A8[];   // 0x00000001416EC9A8
extern const char g_00000001416EC910[];   // 0x00000001416EC910
extern const char g_00000001416EC6B0[];   // 0x00000001416EC6B0
extern const char g_00000001416EBE48[];   // 0x00000001416EBE48
extern char g_00000001416ED0E0[];   // 0x00000001416ED0E0
extern char g_00000001416EBF78[];   // 0x00000001416EBF78
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x00000001410EFAA0
static void* g_0000000141D206E8;   // 0x0000000141D206E8
static void* SendMessageOptions_default_instance_;   // 0x0000000141D207B0
static void* g_0000000141CEDC60;   // 0x0000000141D21270
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570
void sub_000000014115A430();   // 0x000000014115A430

void sub_0000000140A06B30(const void* pEncoded, int nSize);   // 0x0000000140A06B30
void* sub_00000001409F0070();   // 0x00000001409F0070
void sub_00000001409F0110(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x00000001409F0110
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_00000001409F0070();
    sub_00000001409F0110(pFactory, szFile, pfnRegister);
}


struct Object1_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object1_14115AAD0()
    {
        pVtbl = g_00000001416EBD18;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object2_14115AAD0()
    {
        pVtbl = g_00000001416ECCB8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object3_14115AAD0()
    {
        pVtbl = g_00000001416EC270;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object4_14115AAD0()
    {
        pVtbl = g_00000001416EBB50;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object5_14115AAD0()
    {
        pVtbl = g_00000001416EC308;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_14115AAD0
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
    Object6_14115AAD0()
    {
        pVtbl = g_00000001416ECE80;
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

struct Object7_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object7_14115AAD0()
    {
        pVtbl = g_00000001416EBEE0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object8_14115AAD0()
    {
        pVtbl = g_00000001416ECDE8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object9_14115AAD0()
    {
        pVtbl = g_00000001416EC748;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object10_14115AAD0()
    {
        pVtbl = g_00000001416ECB88;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object11_14115AAD0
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
    Object11_14115AAD0()
    {
        pVtbl = g_00000001416EBBE8;
        p08 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        n38 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object12_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object12_14115AAD0()
    {
        pVtbl = g_00000001416ED048;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        n28 = 1;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object13_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object13_14115AAD0()
    {
        pVtbl = (const char*)g_00000001416ED190;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object14_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object14_14115AAD0()
    {
        pVtbl = g_00000001416EC618;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object15_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object15_14115AAD0()
    {
        pVtbl = (const char*)g_00000001416EC580;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object16_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object16_14115AAD0()
    {
        pVtbl = (char*)g_00000001416ECFB0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object17_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object17_14115AAD0()
    {
        pVtbl = (const char*)g_00000001416EC450;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object18_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object18_14115AAD0()
    {
        pVtbl = g_00000001416EC140;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object19_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object19_14115AAD0()
    {
        pVtbl = (const char*)g_00000001416EC010;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object20_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object20_14115AAD0()
    {
        pVtbl = g_00000001416EC0A8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object21_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object21_14115AAD0()
    {
        pVtbl = g_00000001416ECAF0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object22_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object22_14115AAD0()
    {
        pVtbl = g_00000001416EBC80;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object23_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object23_14115AAD0()
    {
        pVtbl = g_00000001416EC3A0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object24_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object24_14115AAD0()
    {
        pVtbl = g_00000001416EC7E0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object25_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object25_14115AAD0()
    {
        pVtbl = g_00000001416EC1D8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object26_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object26_14115AAD0()
    {
        pVtbl = g_00000001416EC878;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object27_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object27_14115AAD0()
    {
        pVtbl = g_00000001416ECA58;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object28_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    Object28_14115AAD0()
    {
        pVtbl = g_00000001416EBDB0;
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

struct Object29_14115AAD0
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
    Object29_14115AAD0()
    {
        pVtbl = g_00000001416EC4E8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        n40 = 0;
        p38 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object30_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    Object30_14115AAD0()
    {
        pVtbl = g_00000001416ECD50;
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

struct Object31_14115AAD0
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
    Object31_14115AAD0()
    {
        pVtbl = g_00000001416ECF18;
        p08 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        n40 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object32_14115AAD0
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
    Object32_14115AAD0()
    {
        pVtbl = g_00000001416ECC20;
        p08 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        n40 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object33_14115AAD0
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
    Object33_14115AAD0()
    {
        pVtbl = g_00000001416EC9A8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 1;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object34_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    Object34_14115AAD0()
    {
        pVtbl = g_00000001416EC910;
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

struct Object35_14115AAD0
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
    Object35_14115AAD0()
    {
        pVtbl = g_00000001416EC6B0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        n40 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object36_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    Object36_14115AAD0()
    {
        pVtbl = g_00000001416EBE48;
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

struct Object37_14115AAD0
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
    Object37_14115AAD0()
    {
        pVtbl = g_00000001416ED0E0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        n38 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object38_14115AAD0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object38_14115AAD0()
    {
        pVtbl = g_00000001416EBF78;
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
struct Links1_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207C0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207C0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207F0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207F0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141D20770::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141D20770::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207A8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207A8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D20780::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D20780::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links7_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207F0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links8_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141D20770::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141D20770::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links9_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207F0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links10_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207F0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links11_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207F0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links12_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207F0::default_instance_;
        if (SendMessageOptions_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)SendMessageOptions_default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links13_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207F0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links14_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207F0::default_instance_;
        if (Instance_141D207B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141D207B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links15_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207F0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links16_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207F0::default_instance_;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links17_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207F0::default_instance_;
        if (Instance_141D20808::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141D20808::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links18_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207F0::default_instance_;
        if (Instance_141D20818::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141D20818::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links19_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207F0::default_instance_;
        if (Instance_141D20818::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141D20818::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links20_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207D0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207D0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links21_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207F0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links22_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207F0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links23_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207F0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links24_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207C8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207C8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links25_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141D207F0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links26_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141CEDC60 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fvoice_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141CEDC60;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links27_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141D207F0::default_instance_;
        if (Instance_141D207F8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)Instance_141D207F8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links28_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141D207F0::default_instance_;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links29_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141D207F0::default_instance_;
        if (Instance_141D20808::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)Instance_141D20808::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links30_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141D207F0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links31_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141D207F0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links32_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141D207F0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links33_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141D207F0::default_instance_;
        if (Instance_141D20810::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)Instance_141D20810::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links34_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141D207F0::default_instance_;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141D206E8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links35_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141D207F0::default_instance_;
        if (Instance_141D207E8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)Instance_141D207E8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links36_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
        if (Instance_141D207F0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141D207F0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links37_14115AAD0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141D206E8;
        if (g_0000000141D206E8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141D206E8;
        if (Instance_141D20778::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141D20778::default_instance_;
    }
};

// 0x000000014115AAD0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_service_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 981 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\channel_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 982
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fmessage_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fvoice_types_2eproto();
    sub_0000000140A06B30(g_00000001416E8780, 13203);
    InternalRegisterGeneratedFile("bgs/low/pb/client/api/client/v2/channel_service.proto", (void (*)(void*, void*))&sub_0000000141159CA0);
    Instance_141D20B00::default_instance_ = (void*)new Object1_14115AAD0;
    Instance_141D20B88::default_instance_ = (Message*)new Object2_14115AAD0;
    Instance_141D20AC8::default_instance_ = (Message1411E2A20*)new Object3_14115AAD0;
    Instance_141D20B58::default_instance_ = (Message*)new Object4_14115AAD0;
    Instance_141D20AD8::default_instance_ = (Message*)new Object5_14115AAD0;
    g_0000000141D20B18 = (Message_14115A430*)new Object6_14115AAD0;
    Instance_141D20B20::default_instance_ = (Message*)new Object7_14115AAD0;
    Instance_141D20B50::default_instance_ = (Message*)new Object8_14115AAD0;
    Instance_141D20A98::default_instance_ = (Message*)new Object9_14115AAD0;
    Instance_141D20AD0::default_instance_ = (Message*)new Object10_14115AAD0;
    Instance_141D20AF0::default_instance_ = (Message1411E5FD0*)new Object11_14115AAD0;
    Instance_141D20B80::default_instance_ = (Message*)new Object12_14115AAD0;
    Instance_141D20B48::default_instance_ = (Owner_1411635F0*)new Object13_14115AAD0;
    Instance_141D20AF8::default_instance_ = (Message*)new Object14_14115AAD0;
    Instance_141D20B30::default_instance_ = (Message_141163FE0*)new Object15_14115AAD0;
    Instance_141D20B68::default_instance_ = (Message_141164A70*)new Object16_14115AAD0;
    Instance_141D20AE8::default_instance_ = (Message_141165190*)new Object17_14115AAD0;
    Instance_141D20B28::default_instance_ = (Message_141165C20*)new Object18_14115AAD0;
    Instance_141D20B78::default_instance_ = (void*)new Object19_14115AAD0;
    Instance_141D20B08::default_instance_ = (void*)new Object20_14115AAD0;
    Instance_141D20B38::default_instance_ = (Message_141167550*)new Object21_14115AAD0;
    Instance_141D20B10::default_instance_ = (Message_141168060*)new Object22_14115AAD0;
    Instance_141D20AE0::default_instance_ = (Message_141168A00*)new Object23_14115AAD0;
    Instance_141D20B70::default_instance_ = (Message_1411691A0*)new Object24_14115AAD0;
    Instance_141D20B60::default_instance_ = (Message_141169780*)new Object25_14115AAD0;
    Instance_141D20B40::default_instance_ = (Message_14116A0F0*)new Object26_14115AAD0;
    Instance_141D20AB8::default_instance_ = (Message_14116ADC0*)new Object27_14115AAD0;
    Instance_141D20AA0::default_instance_ = (Message_141D20AA0*)new Object28_14115AAD0;
    Instance_141D20AB0::default_instance_ = (Message_141D20AB0*)new Object29_14115AAD0;
    Instance_141D20A70::default_instance_ = (Message1411F1A90*)new Object30_14115AAD0;
    Instance_141D20A88::default_instance_ = (Message_14116D3A0*)new Object31_14115AAD0;
    Instance_141D20A78::default_instance_ = (Message1411F2EC0*)new Object32_14115AAD0;
    Instance_141D20A80::default_instance_ = (void*)new Object33_14115AAD0;
    Instance_141D20A90::default_instance_ = (Message1411F45D0*)new Object34_14115AAD0;
    Instance_141D20A68::default_instance_ = (Message1411F51E0*)new Object35_14115AAD0;
    Instance_141D20A60::default_instance_ = (Message1411F5C80*)new Object36_14115AAD0;
    Instance_141D20AC0::default_instance_ = (Message_141171590*)new Object37_14115AAD0;
    Instance_141D20AA8::default_instance_ = (Message_1411720B0*)new Object38_14115AAD0;
    ((Links1_14115AAD0*)Instance_141D20B00::default_instance_)->InitAsDefaultInstance();
    ((Links2_14115AAD0*)Instance_141D20B88::default_instance_)->InitAsDefaultInstance();
    ((Links3_14115AAD0*)Instance_141D20AC8::default_instance_)->InitAsDefaultInstance();
    ((Links4_14115AAD0*)Instance_141D20B58::default_instance_)->InitAsDefaultInstance();
    ((Links5_14115AAD0*)Instance_141D20AD8::default_instance_)->InitAsDefaultInstance();
    ((Links6_14115AAD0*)Instance_141D20B20::default_instance_)->InitAsDefaultInstance();
    ((Links7_14115AAD0*)Instance_141D20B50::default_instance_)->InitAsDefaultInstance();
    ((Links8_14115AAD0*)Instance_141D20A98::default_instance_)->InitAsDefaultInstance();
    ((Links9_14115AAD0*)Instance_141D20AD0::default_instance_)->InitAsDefaultInstance();
    ((Links10_14115AAD0*)Instance_141D20AF0::default_instance_)->InitAsDefaultInstance();
    ((Links11_14115AAD0*)Instance_141D20B80::default_instance_)->InitAsDefaultInstance();
    ((Links12_14115AAD0*)Instance_141D20B48::default_instance_)->InitAsDefaultInstance();
    ((Links13_14115AAD0*)Instance_141D20AF8::default_instance_)->InitAsDefaultInstance();
    ((Links14_14115AAD0*)Instance_141D20B30::default_instance_)->InitAsDefaultInstance();
    ((Links15_14115AAD0*)Instance_141D20B68::default_instance_)->InitAsDefaultInstance();
    ((Links16_14115AAD0*)Instance_141D20AE8::default_instance_)->InitAsDefaultInstance();
    ((Links17_14115AAD0*)Instance_141D20B28::default_instance_)->InitAsDefaultInstance();
    ((Links18_14115AAD0*)Instance_141D20B78::default_instance_)->InitAsDefaultInstance();
    ((Links19_14115AAD0*)Instance_141D20B08::default_instance_)->InitAsDefaultInstance();
    ((Links20_14115AAD0*)Instance_141D20B38::default_instance_)->InitAsDefaultInstance();
    ((Links21_14115AAD0*)Instance_141D20B10::default_instance_)->InitAsDefaultInstance();
    ((Links22_14115AAD0*)Instance_141D20AE0::default_instance_)->InitAsDefaultInstance();
    ((Links23_14115AAD0*)Instance_141D20B70::default_instance_)->InitAsDefaultInstance();
    ((Links24_14115AAD0*)Instance_141D20B60::default_instance_)->InitAsDefaultInstance();
    ((Links25_14115AAD0*)Instance_141D20B40::default_instance_)->InitAsDefaultInstance();
    ((Links26_14115AAD0*)Instance_141D20AB8::default_instance_)->InitAsDefaultInstance();
    ((Links27_14115AAD0*)Instance_141D20AA0::default_instance_)->InitAsDefaultInstance();
    ((Links28_14115AAD0*)Instance_141D20AB0::default_instance_)->InitAsDefaultInstance();
    ((Links29_14115AAD0*)Instance_141D20A70::default_instance_)->InitAsDefaultInstance();
    ((Links30_14115AAD0*)Instance_141D20A88::default_instance_)->InitAsDefaultInstance();
    ((Links31_14115AAD0*)Instance_141D20A78::default_instance_)->InitAsDefaultInstance();
    ((Links32_14115AAD0*)Instance_141D20A80::default_instance_)->InitAsDefaultInstance();
    ((Links33_14115AAD0*)Instance_141D20A90::default_instance_)->InitAsDefaultInstance();
    ((Links34_14115AAD0*)Instance_141D20A68::default_instance_)->InitAsDefaultInstance();
    ((Links35_14115AAD0*)Instance_141D20A60::default_instance_)->InitAsDefaultInstance();
    ((Links36_14115AAD0*)Instance_141D20AC0::default_instance_)->InitAsDefaultInstance();
    ((Links37_14115AAD0*)Instance_141D20AA8::default_instance_)->InitAsDefaultInstance();
    sub_00000001409F2570(&sub_000000014115A430);
}
