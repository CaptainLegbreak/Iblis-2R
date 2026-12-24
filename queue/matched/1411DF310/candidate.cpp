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
struct String_140035890;
struct String_140035890
{
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
};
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

#define GOOGLE_CHECK_NE(A, B) GOOGLE_CHECK((A) != (B))
#define GOOGLE_CHECK(EXPRESSION) \
    (EXPRESSION) ? (void)0 : LogFinisher_ProtoMerge() = LogMessage_ProtoMerge(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

namespace google { namespace protobuf { namespace internal {
extern bool g_0000000141DEAADA;   // 0x0000000141DEAADA
extern bool g_0000000141DEAADB;   // 0x0000000141DEAADB
inline bool IsStartupProtobufLibraryStarted() { return g_0000000141DEAADA; }
inline bool IsStartupProtobufLibraryComplete() { return g_0000000141DEAADB; }
} } }
// Message_141E0FCF0::default_instance_, file-local here: the link knew that nobody takes its address
namespace Instance_141E0FCF0
{
static void* default_instance_;   // 0x0000000141E0FCF0
}
// Message_141E0FD68::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FD68
{
static Message* default_instance_;   // 0x0000000141E0FD68
}
// Message1411E2A20::default_instance_, file-local here: the link knew that nobody takes its address
struct Message1411E2A20;
namespace Instance_141E0FD70
{
static Message1411E2A20* default_instance_;   // 0x0000000141E0FD70
}
// Message_141E0FD20::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FD20
{
static Message* default_instance_;   // 0x0000000141E0FD20
}
// Message_141E0FD98::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FD98
{
static Message* default_instance_;   // 0x0000000141E0FD98
}
// Message_141E0FD48::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FD48
{
static Message* default_instance_;   // 0x0000000141E0FD48
}
// Message_141E0FD08::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FD08
{
static Message* default_instance_;   // 0x0000000141E0FD08
}
// Message_141E0FCD0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FCD0
{
static Message* default_instance_;   // 0x0000000141E0FCD0
}
// Message_141E0FD78::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FD78
{
static Message* default_instance_;   // 0x0000000141E0FD78
}
// Message1411E5FD0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message1411E5FD0;
namespace Instance_141E0FDB0
{
static Message1411E5FD0* default_instance_;   // 0x0000000141E0FDB0
}
// Message_141E0FD60::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FD60
{
static Message* default_instance_;   // 0x0000000141E0FD60
}
// Owner_1411E7E30::default_instance_, file-local here: the link knew that nobody takes its address
struct Owner_1411E7E30;
namespace Instance_141E0FD10
{
static Owner_1411E7E30* default_instance_;   // 0x0000000141E0FD10
}
// Message_141E0FD90::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FD90
{
static Message* default_instance_;   // 0x0000000141E0FD90
}
// Message_1411E8820::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411E8820;
namespace Instance_141E0FD88
{
static Message_1411E8820* default_instance_;   // 0x0000000141E0FD88
}
// Message_1411E92B0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411E92B0;
namespace Instance_141E0FD28
{
static Message_1411E92B0* default_instance_;   // 0x0000000141E0FD28
}
// Message_1411E99D0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411E99D0;
namespace Instance_141E0FDA0
{
static Message_1411E99D0* default_instance_;   // 0x0000000141E0FDA0
}
// Message_1411EA460::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411EA460;
namespace Instance_141E0FD40
{
static Message_1411EA460* default_instance_;   // 0x0000000141E0FD40
}
// Message_141E0FD50::default_instance_, file-local here: the link knew that nobody takes its address
namespace Instance_141E0FD50
{
static void* default_instance_;   // 0x0000000141E0FD50
}
// Message_141E0FCF8::default_instance_, file-local here: the link knew that nobody takes its address
namespace Instance_141E0FCF8
{
static void* default_instance_;   // 0x0000000141E0FCF8
}
// Message_1411EBD90::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411EBD90;
namespace Instance_141E0FD80
{
static Message_1411EBD90* default_instance_;   // 0x0000000141E0FD80
}
// Message_1411EC8A0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411EC8A0;
namespace Instance_141E0FD38
{
static Message_1411EC8A0* default_instance_;   // 0x0000000141E0FD38
}
// Message_1411ED240::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411ED240;
namespace Instance_141E0FDA8
{
static Message_1411ED240* default_instance_;   // 0x0000000141E0FDA8
}
// Message_1411ED9E0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411ED9E0;
namespace Instance_141E0FD58
{
static Message_1411ED9E0* default_instance_;   // 0x0000000141E0FD58
}
// Message_1411EDFC0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411EDFC0;
namespace Instance_141E0FD18
{
static Message_1411EDFC0* default_instance_;   // 0x0000000141E0FD18
}
// Message_1411EE930::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411EE930;
namespace Instance_141E0FD00
{
static Message_1411EE930* default_instance_;   // 0x0000000141E0FD00
}
// Message_1411EF600::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411EF600;
namespace Instance_141E0FCB0
{
static Message_1411EF600* default_instance_;   // 0x0000000141E0FCB0
}
// Message_141E0FC98::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141E0FC98;
namespace Instance_141E0FC98
{
static Message_141E0FC98* default_instance_;   // 0x0000000141E0FC98
}
// Message_141E0FCA0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141E0FCA0;
namespace Instance_141E0FCA0
{
static Message_141E0FCA0* default_instance_;   // 0x0000000141E0FCA0
}
// Message1411F1A90::default_instance_, file-local here: the link knew that nobody takes its address
struct Message1411F1A90;
namespace Instance_141E0FC88
{
static Message1411F1A90* default_instance_;   // 0x0000000141E0FC88
}
// Message_1411F1BE0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411F1BE0;
namespace Instance_141E0FCD8
{
static Message_1411F1BE0* default_instance_;   // 0x0000000141E0FCD8
}
// Message1411F2EC0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message1411F2EC0;
namespace Instance_141E0FCE8
{
static Message1411F2EC0* default_instance_;   // 0x0000000141E0FCE8
}
// Message_141E0FCC8::default_instance_, file-local here: the link knew that nobody takes its address
namespace Instance_141E0FCC8
{
static void* default_instance_;   // 0x0000000141E0FCC8
}
// Message1411F45D0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message1411F45D0;
namespace Instance_141E0FCE0
{
static Message1411F45D0* default_instance_;   // 0x0000000141E0FCE0
}
// Message1411F51E0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message1411F51E0;
namespace Instance_141E0FCB8
{
static Message1411F51E0* default_instance_;   // 0x0000000141E0FCB8
}
// Message1411F5C80::default_instance_, file-local here: the link knew that nobody takes its address
struct Message1411F5C80;
namespace Instance_141E0FC90
{
static Message1411F5C80* default_instance_;   // 0x0000000141E0FC90
}
// Message_1411F5DD0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411F5DD0;
namespace Instance_141E0FCC0
{
static Message_1411F5DD0* default_instance_;   // 0x0000000141E0FCC0
}
// Message_1411F68F0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411F68F0;
namespace Instance_141E0FCA8
{
static Message_1411F68F0* default_instance_;   // 0x0000000141E0FCA8
}
// Settings_1411A1450::default_instance_, file-local here: the link knew that nobody takes its address
struct Settings_1411A1450;
namespace Instance_141E0FA20
{
static Settings_1411A1450* default_instance_;   // 0x0000000141E0FA20
}
// Message_141E0F9B8::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0F9B8
{
static Message* default_instance_;   // 0x0000000141E0F9B8
}
// Object_1411A67E0::default_instance_, file-local here: the link knew that nobody takes its address
struct Object_1411A67E0;
namespace Instance_141E0F9E0
{
static Object_1411A67E0* default_instance_;   // 0x0000000141E0F9E0
}
// Message_1411A2150::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411A2150;
namespace Instance_141E0FA30
{
static Message_1411A2150* default_instance_;   // 0x0000000141E0FA30
}
// Message_141E0FA08::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FA08
{
static Message* default_instance_;   // 0x0000000141E0FA08
}
// Message_141E0FA38::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FA38
{
static Message* default_instance_;   // 0x0000000141E0FA38
}
// Message_141E0F9D8::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0F9D8
{
static Message* default_instance_;   // 0x0000000141E0F9D8
}
// Message_141E0F9C8::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0F9C8
{
static Message* default_instance_;   // 0x0000000141E0F9C8
}
// Message_1411A8B20::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411A8B20;
namespace Instance_141E0FA40
{
static Message_1411A8B20* default_instance_;   // 0x0000000141E0FA40
}
// Message1411AB810::default_instance_, file-local here: the link knew that nobody takes its address
struct Message1411AB810;
namespace Instance_141E0FA18
{
static Message1411AB810* default_instance_;   // 0x0000000141E0FA18
}
// Message_141E0F9B0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0F9B0
{
static Message* default_instance_;   // 0x0000000141E0F9B0
}
// Message_141E0F9D0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0F9D0
{
static Message* default_instance_;   // 0x0000000141E0F9D0
}
// D2Object140C60CA0Strc::default_instance_, file-local here: the link knew that nobody takes its address
struct D2Object140C60CA0Strc;
namespace Instance_141E0F9A8
{
static D2Object140C60CA0Strc* default_instance_;   // 0x0000000141E0F9A8
}
// Message1411AC380::default_instance_, file-local here: the link knew that nobody takes its address
struct Message1411AC380;
namespace Instance_141E0F9E8
{
static Message1411AC380* default_instance_;   // 0x0000000141E0F9E8
}

struct Message;
struct Message1411E2A20;
struct Message_1411DEC70;
struct Message1411E5FD0;
struct Owner_1411E7E30;
struct Message_1411E8820;
struct Message_1411E92B0;
struct Message_1411E99D0;
struct Message_1411EA460;
struct Message_1411EBD90;
struct Message_1411EC8A0;
struct Message_1411ED240;
struct Message_1411ED9E0;
struct Message_1411EDFC0;
struct Message_1411EE930;
struct ProtoString_1413B9650;
struct Message_1411EF600;
struct Message_141E0FC98;
struct Message_141E0FCA0;
struct Message1411F1A90;
struct Message_1411F1BE0;
struct Message1411F2EC0;
struct Message1411F45D0;
struct Message1411F51E0;
struct Message1411F5C80;
struct Message_1411F5DD0;
struct Message_1411F68F0;
struct Settings_1411A1450;
struct Object_1411A67E0;
struct Message_1411A2150;
struct Message_1411A8B20;
struct Message1411AB810;
struct D2Object140C60CA0Strc;
struct Message1411AC380;
struct Message_141E0FCF0;
struct Message_141E0FD68;
struct Message_141E0FD20;
struct Message_141E0FD98;
struct Message_141E0FD48;
struct Message_141E0FD08;
struct Message_141E0FCD0;
struct Message_141E0FD78;
struct Message_141E0FD60;
struct Message_141E0FD90;
struct Message_141E0FD50;
struct Message_141E0FCF8;
struct Message_141E0FCC8;
struct Message_141E0F9B8;
struct Message_141E0FA08;
struct Message_141E0FA38;
struct Message_141E0F9D8;
struct Message_141E0F9C8;
struct Message_141E0F9B0;
struct Message_141E0F9D0;
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();   // 0x000000014119BDC0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x000000014126A2D0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fmessage_types_2eproto();   // 0x00000001412A63B0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();   // 0x00000001412A44F0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fvoice_types_2eproto();   // 0x00000001412A6DD0
extern const char g_00000001417D5D70[];   // 0x00000001417D5D70
void* sub_00000001411DE4E0(void* p1, void* p2);   // 0x00000001411DE4E0
extern void* g_00000001417D9CA0[];   // 0x00000001417D9CA0
extern char g_00000001417DA340[];   // 0x00000001417DA340
extern const char g_00000001417D94D0[];   // 0x00000001417D94D0
extern const char g_00000001417D9990[];   // 0x00000001417D9990
extern const char g_00000001417D9698[];   // 0x00000001417D9698
extern const char g_00000001417DA048[];   // 0x00000001417DA048
// file-local here: the link knew that nobody takes the address of a default instance pointer
static Message_1411DEC70* g_0000000141E0FD30;   // 0x0000000141E0FD30
extern const char g_00000001417D9270[];   // 0x00000001417D9270
extern void* g_00000001417D9FB0[];   // 0x00000001417D9FB0
extern const char g_00000001417D98F8[];   // 0x00000001417D98F8
extern char g_00000001417D9F18[];   // 0x00000001417D9F18
extern const char g_00000001417D9B70[];   // 0x00000001417D9B70
extern char g_00000001417DA2A8[];   // 0x00000001417DA2A8
extern void* g_00000001417DA508[];   // 0x00000001417DA508
extern char g_00000001417D97C8[];   // 0x00000001417D97C8
extern void* g_00000001417D9730[];   // 0x00000001417D9730
extern const char g_00000001417DA210[];   // 0x00000001417DA210
extern void* g_00000001417D9AD8[];   // 0x00000001417D9AD8
extern char g_00000001417D93A0[];   // 0x00000001417D93A0
extern void* g_00000001417D9308[];   // 0x00000001417D9308
extern void* g_00000001417D9600[];   // 0x00000001417D9600
extern const char g_00000001417D9E80[];   // 0x00000001417D9E80
extern const char g_00000001417D9C08[];   // 0x00000001417D9C08
extern const char g_00000001417D9A28[];   // 0x00000001417D9A28
extern const char g_00000001417DA5A0[];   // 0x00000001417DA5A0
extern const char g_00000001417D9438[];   // 0x00000001417D9438
extern const char g_00000001417DA638[];   // 0x00000001417DA638
extern const char g_00000001417D9DE8[];   // 0x00000001417D9DE8
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417D9D38[];   // 0x00000001417D9D38
extern const char g_00000001417D9568[];   // 0x00000001417D9568
extern const char g_00000001417DA3D8[];   // 0x00000001417DA3D8
extern void* g_00000001417DA0E0[];   // 0x00000001417DA0E0
extern void* g_00000001417DA178[];   // 0x00000001417DA178
extern void* g_00000001417DA768[];   // 0x00000001417DA768
extern const char g_00000001417DA6D0[];   // 0x00000001417DA6D0
extern const char g_00000001417D9860[];   // 0x00000001417D9860
extern const char g_00000001417D9140[];   // 0x00000001417D9140
extern char g_00000001417DA470[];   // 0x00000001417DA470
extern char g_00000001417D91D8[];   // 0x00000001417D91D8
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x0000000141173F50
static void* g_0000000141E0F8E0;   // 0x0000000141E0F8E0
static void* SendMessageOptions_default_instance_;   // 0x0000000141E0FA10
static void* g_0000000141DDCE70;   // 0x0000000141E10498
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_00000001411DEC70();   // 0x00000001411DEC70

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object1_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object1_1411DF310()
    {
        pVtbl = g_00000001417D9CA0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object2_1411DF310()
    {
        pVtbl = g_00000001417DA340;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object3_1411DF310()
    {
        pVtbl = g_00000001417D94D0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object4_1411DF310()
    {
        pVtbl = g_00000001417D9990;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object5_1411DF310()
    {
        pVtbl = g_00000001417D9698;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_1411DF310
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
    Object6_1411DF310()
    {
        pVtbl = g_00000001417DA048;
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

struct Object7_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object7_1411DF310()
    {
        pVtbl = g_00000001417D9270;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object8_1411DF310()
    {
        pVtbl = g_00000001417D9FB0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object9_1411DF310()
    {
        pVtbl = g_00000001417D98F8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object10_1411DF310()
    {
        pVtbl = g_00000001417D9F18;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object11_1411DF310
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
    Object11_1411DF310()
    {
        pVtbl = g_00000001417D9B70;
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

struct Object12_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object12_1411DF310()
    {
        pVtbl = g_00000001417DA2A8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        n28 = 1;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object13_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object13_1411DF310()
    {
        pVtbl = (const char*)g_00000001417DA508;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object14_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object14_1411DF310()
    {
        pVtbl = g_00000001417D97C8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object15_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object15_1411DF310()
    {
        pVtbl = (const char*)g_00000001417D9730;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object16_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object16_1411DF310()
    {
        pVtbl = (char*)g_00000001417DA210;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object17_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object17_1411DF310()
    {
        pVtbl = (const char*)g_00000001417D9AD8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object18_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object18_1411DF310()
    {
        pVtbl = g_00000001417D93A0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object19_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object19_1411DF310()
    {
        pVtbl = (const char*)g_00000001417D9308;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object20_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object20_1411DF310()
    {
        pVtbl = g_00000001417D9600;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object21_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object21_1411DF310()
    {
        pVtbl = g_00000001417D9E80;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object22_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object22_1411DF310()
    {
        pVtbl = g_00000001417D9C08;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object23_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object23_1411DF310()
    {
        pVtbl = g_00000001417D9A28;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object24_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object24_1411DF310()
    {
        pVtbl = g_00000001417DA5A0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object25_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object25_1411DF310()
    {
        pVtbl = g_00000001417D9438;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object26_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object26_1411DF310()
    {
        pVtbl = g_00000001417DA638;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object27_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object27_1411DF310()
    {
        pVtbl = g_00000001417D9DE8;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object28_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    Object28_1411DF310()
    {
        pVtbl = g_00000001417D9D38;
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

struct Object29_1411DF310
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
    Object29_1411DF310()
    {
        pVtbl = g_00000001417D9568;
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

struct Object30_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    Object30_1411DF310()
    {
        pVtbl = g_00000001417DA3D8;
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

struct Object31_1411DF310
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
    Object31_1411DF310()
    {
        pVtbl = g_00000001417DA0E0;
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

struct Object32_1411DF310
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
    Object32_1411DF310()
    {
        pVtbl = g_00000001417DA178;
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

struct Object33_1411DF310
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
    Object33_1411DF310()
    {
        pVtbl = g_00000001417DA768;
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

struct Object34_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    Object34_1411DF310()
    {
        pVtbl = g_00000001417DA6D0;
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

struct Object35_1411DF310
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
    Object35_1411DF310()
    {
        pVtbl = g_00000001417D9860;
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

struct Object36_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    Object36_1411DF310()
    {
        pVtbl = g_00000001417D9140;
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

struct Object37_1411DF310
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
    Object37_1411DF310()
    {
        pVtbl = g_00000001417DA470;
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

struct Object38_1411DF310
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object38_1411DF310()
    {
        pVtbl = g_00000001417D91D8;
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
struct Links1_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0FA20::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0FA20::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141E0F9E0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141E0F9E0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0FA30::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0FA30::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0FA08::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0FA08::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links7_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links8_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141E0F9E0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141E0F9E0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links9_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links10_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links11_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links12_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
        if (SendMessageOptions_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)SendMessageOptions_default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links13_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links14_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
        if (Instance_141E0FA38::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141E0FA38::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links15_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links16_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links17_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
        if (Instance_141E0F9D8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141E0F9D8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links18_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
        if (Instance_141E0F9C8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141E0F9C8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links19_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
        if (Instance_141E0F9C8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141E0F9C8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links20_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0FA40::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0FA40::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links21_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links22_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links23_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links24_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0FA18::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0FA18::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links25_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links26_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141DDCE70 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fvoice_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141DDCE70;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links27_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141E0F9B8::default_instance_;
        if (Instance_141E0F9B0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)Instance_141E0F9B0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links28_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141E0F9B8::default_instance_;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links29_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141E0F9B8::default_instance_;
        if (Instance_141E0F9D8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)Instance_141E0F9D8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links30_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links31_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links32_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links33_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141E0F9B8::default_instance_;
        if (Instance_141E0F9D0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)Instance_141E0F9D0::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links34_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141E0F9B8::default_instance_;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links35_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141E0F9B8::default_instance_;
        if (Instance_141E0F9A8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)Instance_141E0F9A8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links36_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9B8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141E0F9B8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links37_1411DF310
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F9E8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)Instance_141E0F9E8::default_instance_;
    }
};

// 0x00000001411DF310
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_service_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 981 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\channel_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 982
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fmessage_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fvoice_types_2eproto();
    sub_0000000140A808C0(g_00000001417D5D70, 13203);
    InternalRegisterGeneratedFile("bgs/low/pb/client/api/client/v2/channel_service.proto", (void (*)(void*, void*))&sub_00000001411DE4E0);
    Instance_141E0FCF0::default_instance_ = (void*)new Object1_1411DF310;
    Instance_141E0FD68::default_instance_ = (Message*)new Object2_1411DF310;
    Instance_141E0FD70::default_instance_ = (Message1411E2A20*)new Object3_1411DF310;
    Instance_141E0FD20::default_instance_ = (Message*)new Object4_1411DF310;
    Instance_141E0FD98::default_instance_ = (Message*)new Object5_1411DF310;
    g_0000000141E0FD30 = (Message_1411DEC70*)new Object6_1411DF310;
    Instance_141E0FD48::default_instance_ = (Message*)new Object7_1411DF310;
    Instance_141E0FD08::default_instance_ = (Message*)new Object8_1411DF310;
    Instance_141E0FCD0::default_instance_ = (Message*)new Object9_1411DF310;
    Instance_141E0FD78::default_instance_ = (Message*)new Object10_1411DF310;
    Instance_141E0FDB0::default_instance_ = (Message1411E5FD0*)new Object11_1411DF310;
    Instance_141E0FD60::default_instance_ = (Message*)new Object12_1411DF310;
    Instance_141E0FD10::default_instance_ = (Owner_1411E7E30*)new Object13_1411DF310;
    Instance_141E0FD90::default_instance_ = (Message*)new Object14_1411DF310;
    Instance_141E0FD88::default_instance_ = (Message_1411E8820*)new Object15_1411DF310;
    Instance_141E0FD28::default_instance_ = (Message_1411E92B0*)new Object16_1411DF310;
    Instance_141E0FDA0::default_instance_ = (Message_1411E99D0*)new Object17_1411DF310;
    Instance_141E0FD40::default_instance_ = (Message_1411EA460*)new Object18_1411DF310;
    Instance_141E0FD50::default_instance_ = (void*)new Object19_1411DF310;
    Instance_141E0FCF8::default_instance_ = (void*)new Object20_1411DF310;
    Instance_141E0FD80::default_instance_ = (Message_1411EBD90*)new Object21_1411DF310;
    Instance_141E0FD38::default_instance_ = (Message_1411EC8A0*)new Object22_1411DF310;
    Instance_141E0FDA8::default_instance_ = (Message_1411ED240*)new Object23_1411DF310;
    Instance_141E0FD58::default_instance_ = (Message_1411ED9E0*)new Object24_1411DF310;
    Instance_141E0FD18::default_instance_ = (Message_1411EDFC0*)new Object25_1411DF310;
    Instance_141E0FD00::default_instance_ = (Message_1411EE930*)new Object26_1411DF310;
    Instance_141E0FCB0::default_instance_ = (Message_1411EF600*)new Object27_1411DF310;
    Instance_141E0FC98::default_instance_ = (Message_141E0FC98*)new Object28_1411DF310;
    Instance_141E0FCA0::default_instance_ = (Message_141E0FCA0*)new Object29_1411DF310;
    Instance_141E0FC88::default_instance_ = (Message1411F1A90*)new Object30_1411DF310;
    Instance_141E0FCD8::default_instance_ = (Message_1411F1BE0*)new Object31_1411DF310;
    Instance_141E0FCE8::default_instance_ = (Message1411F2EC0*)new Object32_1411DF310;
    Instance_141E0FCC8::default_instance_ = (void*)new Object33_1411DF310;
    Instance_141E0FCE0::default_instance_ = (Message1411F45D0*)new Object34_1411DF310;
    Instance_141E0FCB8::default_instance_ = (Message1411F51E0*)new Object35_1411DF310;
    Instance_141E0FC90::default_instance_ = (Message1411F5C80*)new Object36_1411DF310;
    Instance_141E0FCC0::default_instance_ = (Message_1411F5DD0*)new Object37_1411DF310;
    Instance_141E0FCA8::default_instance_ = (Message_1411F68F0*)new Object38_1411DF310;
    ((Links1_1411DF310*)Instance_141E0FCF0::default_instance_)->InitAsDefaultInstance();
    ((Links2_1411DF310*)Instance_141E0FD68::default_instance_)->InitAsDefaultInstance();
    ((Links3_1411DF310*)Instance_141E0FD70::default_instance_)->InitAsDefaultInstance();
    ((Links4_1411DF310*)Instance_141E0FD20::default_instance_)->InitAsDefaultInstance();
    ((Links5_1411DF310*)Instance_141E0FD98::default_instance_)->InitAsDefaultInstance();
    ((Links6_1411DF310*)Instance_141E0FD48::default_instance_)->InitAsDefaultInstance();
    ((Links7_1411DF310*)Instance_141E0FD08::default_instance_)->InitAsDefaultInstance();
    ((Links8_1411DF310*)Instance_141E0FCD0::default_instance_)->InitAsDefaultInstance();
    ((Links9_1411DF310*)Instance_141E0FD78::default_instance_)->InitAsDefaultInstance();
    ((Links10_1411DF310*)Instance_141E0FDB0::default_instance_)->InitAsDefaultInstance();
    ((Links11_1411DF310*)Instance_141E0FD60::default_instance_)->InitAsDefaultInstance();
    ((Links12_1411DF310*)Instance_141E0FD10::default_instance_)->InitAsDefaultInstance();
    ((Links13_1411DF310*)Instance_141E0FD90::default_instance_)->InitAsDefaultInstance();
    ((Links14_1411DF310*)Instance_141E0FD88::default_instance_)->InitAsDefaultInstance();
    ((Links15_1411DF310*)Instance_141E0FD28::default_instance_)->InitAsDefaultInstance();
    ((Links16_1411DF310*)Instance_141E0FDA0::default_instance_)->InitAsDefaultInstance();
    ((Links17_1411DF310*)Instance_141E0FD40::default_instance_)->InitAsDefaultInstance();
    ((Links18_1411DF310*)Instance_141E0FD50::default_instance_)->InitAsDefaultInstance();
    ((Links19_1411DF310*)Instance_141E0FCF8::default_instance_)->InitAsDefaultInstance();
    ((Links20_1411DF310*)Instance_141E0FD80::default_instance_)->InitAsDefaultInstance();
    ((Links21_1411DF310*)Instance_141E0FD38::default_instance_)->InitAsDefaultInstance();
    ((Links22_1411DF310*)Instance_141E0FDA8::default_instance_)->InitAsDefaultInstance();
    ((Links23_1411DF310*)Instance_141E0FD58::default_instance_)->InitAsDefaultInstance();
    ((Links24_1411DF310*)Instance_141E0FD18::default_instance_)->InitAsDefaultInstance();
    ((Links25_1411DF310*)Instance_141E0FD00::default_instance_)->InitAsDefaultInstance();
    ((Links26_1411DF310*)Instance_141E0FCB0::default_instance_)->InitAsDefaultInstance();
    ((Links27_1411DF310*)Instance_141E0FC98::default_instance_)->InitAsDefaultInstance();
    ((Links28_1411DF310*)Instance_141E0FCA0::default_instance_)->InitAsDefaultInstance();
    ((Links29_1411DF310*)Instance_141E0FC88::default_instance_)->InitAsDefaultInstance();
    ((Links30_1411DF310*)Instance_141E0FCD8::default_instance_)->InitAsDefaultInstance();
    ((Links31_1411DF310*)Instance_141E0FCE8::default_instance_)->InitAsDefaultInstance();
    ((Links32_1411DF310*)Instance_141E0FCC8::default_instance_)->InitAsDefaultInstance();
    ((Links33_1411DF310*)Instance_141E0FCE0::default_instance_)->InitAsDefaultInstance();
    ((Links34_1411DF310*)Instance_141E0FCB8::default_instance_)->InitAsDefaultInstance();
    ((Links35_1411DF310*)Instance_141E0FC90::default_instance_)->InitAsDefaultInstance();
    ((Links36_1411DF310*)Instance_141E0FCC0::default_instance_)->InitAsDefaultInstance();
    ((Links37_1411DF310*)Instance_141E0FCA8::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_00000001411DEC70);
}
