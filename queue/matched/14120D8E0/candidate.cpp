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
// Message_141E0FE60::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FE60
{
static Message* default_instance_;   // 0x0000000141E0FE60
}
// Message_141E0FEC0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FEC0
{
static Message* default_instance_;   // 0x0000000141E0FEC0
}
// Message_141E0FF18::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FF18
{
static Message* default_instance_;   // 0x0000000141E0FF18
}
// Message_141E0FEE8::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FEE8
{
static Message* default_instance_;   // 0x0000000141E0FEE8
}
// Message_141E0FF40::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FF40
{
static Message* default_instance_;   // 0x0000000141E0FF40
}
// Message_141E0FE68::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FE68
{
static Message* default_instance_;   // 0x0000000141E0FE68
}
// Message_141212210::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141212210;
namespace Instance_141E0FEB8
{
static Message_141212210* default_instance_;   // 0x0000000141E0FEB8
}
// Message_141E0FE70::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FE70
{
static Message* default_instance_;   // 0x0000000141E0FE70
}
// Message_141E0FF20::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FF20
{
static Message* default_instance_;   // 0x0000000141E0FF20
}
// Message_141E0FE90::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FE90
{
static Message* default_instance_;   // 0x0000000141E0FE90
}
// Message_141E0FF10::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FF10
{
static Message* default_instance_;   // 0x0000000141E0FF10
}
// Message_141E0FEF8::default_instance_, file-local here: the link knew that nobody takes its address
namespace Instance_141E0FEF8
{
static void* default_instance_;   // 0x0000000141E0FEF8
}
// Message_141E0FE80::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141E0FE80;
namespace Instance_141E0FE80
{
static Message_141E0FE80* default_instance_;   // 0x0000000141E0FE80
}
// Message_141E0FF08::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FF08
{
static Message* default_instance_;   // 0x0000000141E0FF08
}
// Message_141E0FE88::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141E0FE88;
namespace Instance_141E0FE88
{
static Message_141E0FE88* default_instance_;   // 0x0000000141E0FE88
}
// Message_141E0FEA0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FEA0
{
static Message* default_instance_;   // 0x0000000141E0FEA0
}
// Message_141E0FE78::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FE78
{
static Message* default_instance_;   // 0x0000000141E0FE78
}
// Message_141E0FF30::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141E0FF30;
namespace Instance_141E0FF30
{
static Message_141E0FF30* default_instance_;   // 0x0000000141E0FF30
}
// Message_141E0FED8::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FED8
{
static Message* default_instance_;   // 0x0000000141E0FED8
}
// Message_141E0FEA8::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141E0FEA8;
namespace Instance_141E0FEA8
{
static Message_141E0FEA8* default_instance_;   // 0x0000000141E0FEA8
}
// Message_141E0FF28::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FF28
{
static Message* default_instance_;   // 0x0000000141E0FF28
}
// Message_141E0FEB0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FEB0
{
static Message* default_instance_;   // 0x0000000141E0FEB0
}
// Message_141219DB0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141219DB0;
namespace Instance_141E0FEF0
{
static Message_141219DB0* default_instance_;   // 0x0000000141E0FEF0
}
// Message_141E0FF38::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0FF38
{
static Message* default_instance_;   // 0x0000000141E0FF38
}
// Settings_141177410::default_instance_, file-local here: the link knew that nobody takes its address
struct Settings_141177410;
namespace Instance_141E0F918
{
static Settings_141177410* default_instance_;   // 0x0000000141E0F918
}
// Message_141185B40::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141185B40;
namespace Instance_141E0F940
{
static Message_141185B40* default_instance_;   // 0x0000000141E0F940
}
// Message_141E0F930::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0F930
{
static Message* default_instance_;   // 0x0000000141E0F930
}
// Message_1411831D0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411831D0;
namespace Instance_141E0F880
{
static Message_1411831D0* default_instance_;   // 0x0000000141E0F880
}
// Message_141E0F820::default_instance_, file-local here: the link knew that nobody takes its address
struct Object_14118C490;
namespace Instance_141E0F820
{
static Object_14118C490* default_instance_;   // 0x0000000141E0F820
}
// Message_141E0F8F8::default_instance_, file-local here: the link knew that nobody takes its address
struct Object_14118D7B0;
namespace Instance_141E0F8F8
{
static Object_14118D7B0* default_instance_;   // 0x0000000141E0F8F8
}
// Message_1411841A0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411841A0;
namespace Instance_141E0F8B0
{
static Message_1411841A0* default_instance_;   // 0x0000000141E0F8B0
}

struct Message;
struct ProtoString_1413B9650;
struct Message_141212210;
struct Message_141E0FE80;
struct Message_141E0FE88;
struct Message_141E0FF30;
struct Message_141E0FEA8;
struct Message_141219DB0;
struct Settings_141177410;
struct Deletable_00000001411C5270;
struct Message_141185B40;
struct Message_1411831D0;
struct Object_14118C490;
struct Object_14118D7B0;
struct Message_1411841A0;
struct Message_141E0FE60;
struct Message_141E0FEC0;
struct Message_141E0FF18;
struct Message_141E0FEE8;
struct Message_141E0FF40;
struct Message_141E0FE68;
struct Message_141E0FE70;
struct Message_141E0FF20;
struct Message_141E0FE90;
struct Message_141E0FF10;
struct Message_141E0FEF8;
struct Message_141E0FF08;
struct Message_141E0FEA0;
struct Message_141E0FE78;
struct Message_141E0FED8;
struct Message_141E0FF28;
struct Message_141E0FEB0;
struct Message_141E0FF38;
struct Message_141E0F930;
struct Message_141E0F820;
struct Message_141E0F8F8;
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x0000000141173F50
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();   // 0x00000001411C52E0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x000000014126A2D0
extern const char g_00000001417DD150[];   // 0x00000001417DD150
void sub_000000014120CE00(void* p1, void* p2);   // 0x000000014120CE00
extern const char g_00000001417DFA90[];   // 0x00000001417DFA90
extern const char g_00000001417DF408[];   // 0x00000001417DF408
extern const char g_00000001417DEEB0[];   // 0x00000001417DEEB0
extern void* g_00000001417DF4A0[];   // 0x00000001417DF4A0
// file-local here: the link knew that nobody takes the address of a default instance pointer
static void* g_0000000141E0FED0;   // 0x0000000141E0FED0
extern void* g_00000001417DF5D0[];   // 0x00000001417DF5D0
static void* g_0000000141E0FEE0;   // 0x0000000141E0FEE0
extern void* g_00000001417DECE8[];   // 0x00000001417DECE8
extern const char g_00000001417DEF48[];   // 0x00000001417DEF48
extern const char g_00000001417DEAF0[];   // 0x00000001417DEAF0
extern const char g_00000001417DF110[];   // 0x00000001417DF110
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
static void* g_0000000141E0FF00;   // 0x0000000141E0FF00
extern char g_00000001417DFB28[];   // 0x00000001417DFB28
extern const char g_00000001417DF370[];   // 0x00000001417DF370
extern const char g_00000001417DF9F8[];   // 0x00000001417DF9F8
extern void* g_00000001417DEE18[];   // 0x00000001417DEE18
static void* g_0000000141E0FE98;   // 0x0000000141E0FE98
extern const char g_00000001417DF240[];   // 0x00000001417DF240
extern const char g_00000001417DED80[];   // 0x00000001417DED80
extern void* g_00000001417DEC38[];   // 0x00000001417DEC38
extern const char g_00000001417DF830[];   // 0x00000001417DF830
extern const char g_00000001417DF960[];   // 0x00000001417DF960
extern const char g_00000001417DF668[];   // 0x00000001417DF668
extern const char g_00000001417DEFE0[];   // 0x00000001417DEFE0
extern void* g_00000001417DF2D8[];   // 0x00000001417DF2D8
static void* g_0000000141E0FEC8;   // 0x0000000141E0FEC8
extern const char g_00000001417DEA58[];   // 0x00000001417DEA58
extern const char g_00000001417DF798[];   // 0x00000001417DF798
extern const char g_00000001417DF8C8[];   // 0x00000001417DF8C8
extern const char g_00000001417DEB88[];   // 0x00000001417DEB88
extern const char g_00000001417DF700[];   // 0x00000001417DF700
extern const char g_00000001417DF538[];   // 0x00000001417DF538
extern const char g_00000001417DF1A8[];   // 0x00000001417DF1A8
extern const char g_00000001417DF078[];   // 0x00000001417DF078
static void* g_0000000141E0F8C8;   // 0x0000000141E0F8C8
static void* g_0000000141E0F8E0;   // 0x0000000141E0F8E0
static Deletable_00000001411C5270* g_0000000141E0FB80;   // 0x0000000141E0FB80
static void* g_0000000141E0F868;   // 0x0000000141E0F868
static void* g_0000000141E0F8F0;   // 0x0000000141E0F8F0
static void* g_0000000141E0F850;   // 0x0000000141E0F850
static void* g_0000000141E0F8B8;   // 0x0000000141E0F8B8
static void* g_0000000141E0F8C0;   // 0x0000000141E0F8C0
static void* g_0000000141E0F8D8;   // 0x0000000141E0F8D8
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_000000014120D3D0();   // 0x000000014120D3D0

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object1_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    bool n20;
    char pad21[0x7];
    Object1_14120D8E0()
    {
        pVtbl = g_00000001417DFA90;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        n20 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object2_14120D8E0()
    {
        pVtbl = g_00000001417DF408;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    bool n28;
    char pad29[0x7];
    Object3_14120D8E0()
    {
        pVtbl = g_00000001417DEEB0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object4_14120D8E0()
    {
        pVtbl = (const char*)g_00000001417DF4A0;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object5_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object5_14120D8E0()
    {
        pVtbl = (const char*)g_00000001417DF5D0;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    Object6_14120D8E0()
    {
        pVtbl = g_00000001417DECE8;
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

struct Object7_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object7_14120D8E0()
    {
        pVtbl = (char*)g_00000001417DEF48;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object8_14120D8E0()
    {
        pVtbl = g_00000001417DEAF0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object9_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object9_14120D8E0()
    {
        pVtbl = g_00000001417DF110;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object10_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    Object10_14120D8E0()
    {
        pVtbl = g_00000001417DFB28;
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

struct Object11_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object11_14120D8E0()
    {
        pVtbl = g_00000001417DF370;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object12_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object12_14120D8E0()
    {
        pVtbl = g_00000001417DF9F8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object13_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object13_14120D8E0()
    {
        pVtbl = (const char*)g_00000001417DEE18;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object14_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object14_14120D8E0()
    {
        pVtbl = g_00000001417DF240;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object15_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object15_14120D8E0()
    {
        pVtbl = g_00000001417DED80;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object16_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object16_14120D8E0()
    {
        pVtbl = g_00000001417DEC38;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p28 = (void*)pEmpty;
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object17_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object17_14120D8E0()
    {
        pVtbl = g_00000001417DF830;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object18_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object18_14120D8E0()
    {
        pVtbl = g_00000001417DF960;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object19_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object19_14120D8E0()
    {
        pVtbl = g_00000001417DF668;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object20_14120D8E0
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
    Object20_14120D8E0()
    {
        pVtbl = g_00000001417DEFE0;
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

struct Object21_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object21_14120D8E0()
    {
        pVtbl = (const char*)g_00000001417DF2D8;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object22_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object22_14120D8E0()
    {
        pVtbl = g_00000001417DEA58;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object23_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object23_14120D8E0()
    {
        pVtbl = g_00000001417DF798;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object24_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object24_14120D8E0()
    {
        pVtbl = g_00000001417DF8C8;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object25_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object25_14120D8E0()
    {
        pVtbl = g_00000001417DEB88;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object26_14120D8E0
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
    Object26_14120D8E0()
    {
        pVtbl = g_00000001417DF700;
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

struct Object27_14120D8E0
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
    Object27_14120D8E0()
    {
        pVtbl = g_00000001417DF538;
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

struct Object28_14120D8E0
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
    Object28_14120D8E0()
    {
        pVtbl = g_00000001417DF1A8;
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

struct Object29_14120D8E0
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object29_14120D8E0()
    {
        pVtbl = g_00000001417DF078;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141E0F918::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141E0F918::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
        if (g_0000000141E0F868 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F868;
        if (g_0000000141E0F8F0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141E0F8F0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141E0F940::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141E0F940::default_instance_;
        if (g_0000000141E0F8F0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8F0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links7_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0FB80;
        if (g_0000000141E0F850 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F850;
        if (g_0000000141E0F8B8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141E0F8B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links8_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141E0F930::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141E0F930::default_instance_;
        if (g_0000000141E0F8B8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links9_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links10_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links11_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141E0F880::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141E0F880::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links12_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links13_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links14_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links15_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8D8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links16_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links17_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links18_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141E0F820::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141E0F820::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links19_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0FB80;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links20_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141E0F8F8::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141E0F8F8::default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links21_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141E0F940::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141E0F940::default_instance_;
        if (g_0000000141E0F8F0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F8F0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links22_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141E0F930::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141E0F930::default_instance_;
        if (g_0000000141E0F8B8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F8B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links23_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8F0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141E0F8F0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links24_14120D8E0
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8E0;
        if (Instance_141E0F8B0::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)Instance_141E0F8B0::default_instance_;
    }
};

// 0x000000014120D8E0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_service_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 733 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\account_service.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 734
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();
    sub_0000000140A808C0(g_00000001417DD150, 6221);
    InternalRegisterGeneratedFile("bgs/low/pb/client/account_service.proto", (void (*)(void*, void*))&sub_000000014120CE00);
    Instance_141E0FE60::default_instance_ = (Message*)new Object1_14120D8E0;
    Instance_141E0FEC0::default_instance_ = (Message*)new Object2_14120D8E0;
    Instance_141E0FF18::default_instance_ = (Message*)new Object3_14120D8E0;
    g_0000000141E0FED0 = (void*)new Object4_14120D8E0;
    g_0000000141E0FEE0 = (void*)new Object5_14120D8E0;
    Instance_141E0FEE8::default_instance_ = (Message*)new Object6_14120D8E0;
    Instance_141E0FF40::default_instance_ = (Message*)new Object7_14120D8E0;
    Instance_141E0FE68::default_instance_ = (Message*)new Object8_14120D8E0;
    g_0000000141E0FF00 = (void*)new Object9_14120D8E0;
    Instance_141E0FEB8::default_instance_ = (Message_141212210*)new Object10_14120D8E0;
    Instance_141E0FE70::default_instance_ = (Message*)new Object11_14120D8E0;
    Instance_141E0FF20::default_instance_ = (Message*)new Object12_14120D8E0;
    g_0000000141E0FE98 = (void*)new Object13_14120D8E0;
    Instance_141E0FE90::default_instance_ = (Message*)new Object14_14120D8E0;
    Instance_141E0FF10::default_instance_ = (Message*)new Object15_14120D8E0;
    Instance_141E0FEF8::default_instance_ = (void*)new Object16_14120D8E0;
    Instance_141E0FE80::default_instance_ = (Message_141E0FE80*)new Object17_14120D8E0;
    Instance_141E0FF08::default_instance_ = (Message*)new Object18_14120D8E0;
    Instance_141E0FE88::default_instance_ = (Message_141E0FE88*)new Object19_14120D8E0;
    Instance_141E0FEA0::default_instance_ = (Message*)new Object20_14120D8E0;
    g_0000000141E0FEC8 = (void*)new Object21_14120D8E0;
    Instance_141E0FE78::default_instance_ = (Message*)new Object22_14120D8E0;
    Instance_141E0FF30::default_instance_ = (Message_141E0FF30*)new Object23_14120D8E0;
    Instance_141E0FED8::default_instance_ = (Message*)new Object24_14120D8E0;
    Instance_141E0FEA8::default_instance_ = (Message_141E0FEA8*)new Object25_14120D8E0;
    Instance_141E0FF28::default_instance_ = (Message*)new Object26_14120D8E0;
    Instance_141E0FEB0::default_instance_ = (Message*)new Object27_14120D8E0;
    Instance_141E0FEF0::default_instance_ = (Message_141219DB0*)new Object28_14120D8E0;
    Instance_141E0FF38::default_instance_ = (Message*)new Object29_14120D8E0;
    ((Links1_14120D8E0*)Instance_141E0FE60::default_instance_)->InitAsDefaultInstance();
    ((Links2_14120D8E0*)Instance_141E0FEC0::default_instance_)->InitAsDefaultInstance();
    ((Links3_14120D8E0*)Instance_141E0FF18::default_instance_)->InitAsDefaultInstance();
    ((Links4_14120D8E0*)Instance_141E0FEE8::default_instance_)->InitAsDefaultInstance();
    ((Links5_14120D8E0*)Instance_141E0FF40::default_instance_)->InitAsDefaultInstance();
    ((Links6_14120D8E0*)Instance_141E0FE68::default_instance_)->InitAsDefaultInstance();
    ((Links7_14120D8E0*)Instance_141E0FEB8::default_instance_)->InitAsDefaultInstance();
    ((Links8_14120D8E0*)Instance_141E0FE70::default_instance_)->InitAsDefaultInstance();
    ((Links9_14120D8E0*)Instance_141E0FF20::default_instance_)->InitAsDefaultInstance();
    ((Links10_14120D8E0*)Instance_141E0FE90::default_instance_)->InitAsDefaultInstance();
    ((Links11_14120D8E0*)Instance_141E0FF10::default_instance_)->InitAsDefaultInstance();
    ((Links12_14120D8E0*)Instance_141E0FEF8::default_instance_)->InitAsDefaultInstance();
    ((Links13_14120D8E0*)Instance_141E0FE80::default_instance_)->InitAsDefaultInstance();
    ((Links14_14120D8E0*)Instance_141E0FF08::default_instance_)->InitAsDefaultInstance();
    ((Links15_14120D8E0*)Instance_141E0FE88::default_instance_)->InitAsDefaultInstance();
    ((Links16_14120D8E0*)Instance_141E0FEA0::default_instance_)->InitAsDefaultInstance();
    ((Links17_14120D8E0*)Instance_141E0FE78::default_instance_)->InitAsDefaultInstance();
    ((Links18_14120D8E0*)Instance_141E0FF30::default_instance_)->InitAsDefaultInstance();
    ((Links19_14120D8E0*)Instance_141E0FED8::default_instance_)->InitAsDefaultInstance();
    ((Links20_14120D8E0*)Instance_141E0FEA8::default_instance_)->InitAsDefaultInstance();
    ((Links21_14120D8E0*)Instance_141E0FF28::default_instance_)->InitAsDefaultInstance();
    ((Links22_14120D8E0*)Instance_141E0FEB0::default_instance_)->InitAsDefaultInstance();
    ((Links23_14120D8E0*)Instance_141E0FEF0::default_instance_)->InitAsDefaultInstance();
    ((Links24_14120D8E0*)Instance_141E0FF38::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_000000014120D3D0);
}
