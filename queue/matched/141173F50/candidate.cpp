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
// Object_141176EC0::default_instance_, file-local here: the link knew that nobody takes its address
struct Settings_141177410;
namespace Instance_141E0F918
{
static Settings_141177410* default_instance_;   // 0x0000000141E0F918
}
// Object_141177760::default_instance_, file-local here: the link knew that nobody takes its address
namespace Instance_141E0F938
{
static void* default_instance_;   // 0x0000000141E0F938
}
// Object_14117B750::default_instance_, file-local here: the link knew that nobody takes its address
struct Owner_17BEC0;
namespace Instance_141E0F928
{
static Owner_17BEC0* default_instance_;   // 0x0000000141E0F928
}
// Message_14117C750::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_14117C750;
namespace Instance_141E0F908
{
static Message_14117C750* default_instance_;   // 0x0000000141E0F908
}
// Object_1411837A0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411831D0;
namespace Instance_141E0F880
{
static Message_1411831D0* default_instance_;   // 0x0000000141E0F880
}
// Message_1411840D0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_1411841A0;
namespace Instance_141E0F8B0
{
static Message_1411841A0* default_instance_;   // 0x0000000141E0F8B0
}
// Object_1411867A0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message_141185B40;
namespace Instance_141E0F940
{
static Message_141185B40* default_instance_;   // 0x0000000141E0F940
}
// Object_141187960::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0F920
{
static Message* default_instance_;   // 0x0000000141E0F920
}
// Object_141188480::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0F930
{
static Message* default_instance_;   // 0x0000000141E0F930
}
// Object_141188FE0::default_instance_, file-local here: the link knew that nobody takes its address
struct Message;
namespace Instance_141E0F818
{
static Message* default_instance_;   // 0x0000000141E0F818
}
// Object_14118C490::default_instance_, file-local here: the link knew that nobody takes its address
struct Object_14118C490;
namespace Instance_141E0F820
{
static Object_14118C490* default_instance_;   // 0x0000000141E0F820
}
// Object_14118D7B0::default_instance_, file-local here: the link knew that nobody takes its address
struct Object_14118D7B0;
namespace Instance_141E0F8F8
{
static Object_14118D7B0* default_instance_;   // 0x0000000141E0F8F8
}

struct ProtoString_1413B9650;
struct Settings_141177410;
struct Owner_17BEC0;
struct Message_14117C750;
struct Message_1411831D0;
struct Message_1411841A0;
struct Message_141185B40;
struct Message;
struct Object_14118C490;
struct Object_14118D7B0;
struct Deletable_00000001411C5270;
struct Object_141176EC0;
struct Object_141177760;
struct Object_14117B750;
struct Message_14117C650;
struct Object_1411837A0;
struct Message_1411840D0;
struct Object_1411867A0;
struct Object_141187960;
struct Object_141188480;
struct Object_141188FE0;
struct Message_14117C650
{
    Message_14117C650();   // 0x000000014117C650
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    char aData[0x80];
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();   // 0x00000001411C52E0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fmessage_options_2eproto();   // 0x0000000141296770
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();   // 0x000000014128EEF0
extern const char g_00000001417C8BE0[];   // 0x00000001417C8BE0
void* sub_0000000141173090(void*,void*);   // 0x0000000141173090
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
// file-local here: the link knew that nobody takes the address of a default instance pointer
static void* g_0000000141E0F8C8;   // 0x0000000141E0F8C8
extern char g_00000001417CC1E0[];   // 0x00000001417CC1E0
static void* g_0000000141E0F848;   // 0x0000000141E0F848
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
static void* g_0000000141E0F8E0;   // 0x0000000141E0F8E0
extern const char g_00000001417CA948[];   // 0x00000001417CA948
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_00000001417CAB10[];   // 0x00000001417CAB10
extern char g_00000001417CB828[];   // 0x00000001417CB828
static void* g_0000000141E0F8D0;   // 0x0000000141E0F8D0
extern char g_00000001417CC0B0[];   // 0x00000001417CC0B0
static void* g_0000000141E0F8E8;   // 0x0000000141E0F8E8
extern const char g_00000001417CBEE8[];   // 0x00000001417CBEE8
static void* g_0000000141E0F8F0;   // 0x0000000141E0F8F0
extern const char g_00000001417CBAB8[];   // 0x00000001417CBAB8
static void* g_0000000141E0F8B8;   // 0x0000000141E0F8B8
extern const char g_00000001417CC018[];   // 0x00000001417CC018
static void* g_0000000141E0F868;   // 0x0000000141E0F868
extern const char g_00000001417CAC80[];   // 0x00000001417CAC80
static void* g_0000000141E0F850;   // 0x0000000141E0F850
extern char g_00000001417CBB50[];   // 0x00000001417CBB50
extern const char g_00000001417CB378[];   // 0x00000001417CB378
static void* g_0000000141E0F898;   // 0x0000000141E0F898
extern const char g_00000001417CAD18[];   // 0x00000001417CAD18
static void* g_0000000141E0F828;   // 0x0000000141E0F828
extern const char g_00000001417CABC8[];   // 0x00000001417CABC8
static void* ParentalControlInfo_default_instance_;   // 0x0000000141E0F8A8
extern const char g_00000001417CB0A8[];   // 0x00000001417CB0A8
static void* PlayScheduleRestriction_default_instance_;   // 0x0000000141E0F890
extern const char g_00000001417CADB0[];   // 0x00000001417CADB0
static void* GameLevelInfo_default_instance_;   // 0x0000000141E0F910
extern const char g_00000001417CC148[];   // 0x00000001417CC148
static void* g_0000000141E0F860;   // 0x0000000141E0F860
extern const char g_00000001417CB010[];   // 0x00000001417CB010
static void* g_0000000141E0F8C0;   // 0x0000000141E0F8C0
extern char g_00000001417CAE48[];   // 0x00000001417CAE48
static void* g_0000000141E0F8A0;   // 0x0000000141E0F8A0
extern const char g_00000001417CBA20[];   // 0x00000001417CBA20
static void* RAFInfo_default_instance_;   // 0x0000000141E0F830
extern const char g_00000001417CB790[];   // 0x00000001417CB790
extern const char g_00000001417CB230[];   // 0x00000001417CB230
extern const char g_00000001417CB580[];   // 0x00000001417CB580
static void* g_0000000141E0F888;   // 0x0000000141E0F888
extern const char g_00000001417CB988[];   // 0x00000001417CB988
static void* g_0000000141E0F8D8;   // 0x0000000141E0F8D8
extern const char g_00000001417CA9E0[];   // 0x00000001417CA9E0
static void* g_0000000141E0F840;   // 0x0000000141E0F840
extern const char g_00000001417CBC18[];   // 0x00000001417CBC18
static void* g_0000000141E0F870;   // 0x0000000141E0F870
extern const char g_00000001417CB630[];   // 0x00000001417CB630
extern const char g_00000001417CB8D0[];   // 0x00000001417CB8D0
extern const char g_00000001417CBD00[];   // 0x00000001417CBD00
extern const char g_00000001417CB2E0[];   // 0x00000001417CB2E0
extern const char g_00000001417CB140[];   // 0x00000001417CB140
static void* AuthorizedData_default_instance_;   // 0x0000000141E0F838
extern void* g_00000001417CAF78[];   // 0x00000001417CAF78
static void* g_0000000141E0F878;   // 0x0000000141E0F878
static void* g_0000000141F663B0;   // 0x0000000141F663B0
extern const char g_00000001417CAA78[];   // 0x00000001417CAA78
static void* IgrAddress_default_instance_;   // 0x0000000141E0F900
extern const char g_00000001417CB4D0[];   // 0x00000001417CB4D0
static void* g_0000000141E0F810;   // 0x0000000141E0F810
extern const char g_00000001417CB6D8[];   // 0x00000001417CB6D8
extern char g_00000001417CBE30[];   // 0x00000001417CBE30
static void* g_0000000141E0F858;   // 0x0000000141E0F858
extern const char g_00000001417CAEE0[];   // 0x00000001417CAEE0
static Deletable_00000001411C5270* g_0000000141E0FB80;   // 0x0000000141E0FB80
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280
void sub_0000000141173850();   // 0x0000000141173850
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x0000000141173F50

void sub_0000000140A808C0(const void* pEncoded, int nSize);   // 0x0000000140A808C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A69E20(void* pFactory, const char* szFile, void (*pfnRegister)(void*, void*));   // 0x0000000140A69E20
inline void InternalRegisterGeneratedFile(const char* szFile, void (*pfnRegister)(void*, void*))
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A69E20(pFactory, szFile, pfnRegister);
}


struct Object1_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    char pad1C[0x4];
    Object1_141173F50()
    {
        pVtbl = g_00000001417CBD98;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object2_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    int n20;
    char pad24[0x4];
    Object2_141173F50()
    {
        pVtbl = g_00000001417CC1E0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object3_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    int n20;
    char pad24[0x4];
    Object3_141173F50()
    {
        pVtbl = g_00000001417CBF80;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object4_141173F50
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
    Object4_141173F50()
    {
        pVtbl = g_00000001417CA948;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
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

struct Object5_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object5_141173F50()
    {
        pVtbl = g_00000001417CAB10;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object6_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    Object6_141173F50()
    {
        pVtbl = g_00000001417CB828;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object7_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    Object7_141173F50()
    {
        pVtbl = g_00000001417CC0B0;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object8_141173F50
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
    Object8_141173F50()
    {
        pVtbl = g_00000001417CBEE8;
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

struct Object9_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    int n20;
    int n24;
    Object9_141173F50()
    {
        pVtbl = g_00000001417CBAB8;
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

struct Object10_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object10_141173F50()
    {
        pVtbl = g_00000001417CC018;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object11_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    bool n1C;
    char pad1D[0x3];
    Object11_141173F50()
    {
        pVtbl = g_00000001417CAC80;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n18 = 0;
        n1C = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object12_141173F50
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
    Object12_141173F50()
    {
        pVtbl = g_00000001417CBB50;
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

struct Object13_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    char pad28[0x8];
    Object13_141173F50()
    {
        pVtbl = g_00000001417CB378;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object15_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    Object15_141173F50()
    {
        pVtbl = g_00000001417CAD18;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n18 = 0;
        n1C = 1;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object16_141173F50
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
    Object16_141173F50()
    {
        pVtbl = g_00000001417CABC8;
        p08 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        p20 = nullptr;
        n38 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object17_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object17_141173F50()
    {
        pVtbl = g_00000001417CB0A8;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p28 = (void*)pEmpty;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object18_141173F50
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
    Object18_141173F50()
    {
        pVtbl = g_00000001417CADB0;
        p08 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        n38 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = (void*)pEmpty;
        p18 = nullptr;
        n48 = 0;
        p40 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object19_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    short n20;
    bool n22;
    char pad23[0x5];
    Object19_141173F50()
    {
        pVtbl = g_00000001417CC148;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
        p18 = nullptr;
        n22 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object20_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    int n20;
    int n24;
    Object20_141173F50()
    {
        pVtbl = g_00000001417CB010;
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

struct Object21_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object21_141173F50()
    {
        pVtbl = g_00000001417CAE48;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = nullptr;
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object22_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object22_141173F50()
    {
        pVtbl = g_00000001417CBA20;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object23_141173F50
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
    Object23_141173F50()
    {
        pVtbl = g_00000001417CB790;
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

struct Object24_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    Object24_141173F50()
    {
        pVtbl = g_00000001417CB230;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object25_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    int n28;
    char pad2C[0x4];
    Object25_141173F50()
    {
        pVtbl = g_00000001417CB580;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        p20 = (void*)pEmpty;
        n28 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object26_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    void* p20;
    Object26_141173F50()
    {
        pVtbl = g_00000001417CB988;
        p08 = nullptr;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        p20 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object27_141173F50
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
    Object27_141173F50()
    {
        pVtbl = g_00000001417CA9E0;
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

struct Object28_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    bool n1C;
    char pad1D[0x3];
    Object28_141173F50()
    {
        pVtbl = g_00000001417CBC18;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n18 = 0;
        n1C = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object29_141173F50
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
    Object29_141173F50()
    {
        pVtbl = g_00000001417CB630;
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

struct Object30_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object30_141173F50()
    {
        pVtbl = g_00000001417CB8D0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object31_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    Object31_141173F50()
    {
        pVtbl = g_00000001417CBD00;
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

struct Object32_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object32_141173F50()
    {
        pVtbl = g_00000001417CB2E0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object33_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    void* p28;
    Object33_141173F50()
    {
        pVtbl = g_00000001417CB140;
        p08 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object34_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    char pad18[0x8];
    int n20;
    char pad24[0x4];
    Object34_141173F50()
    {
        pVtbl = (const char*)g_00000001417CAF78;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object35_141173F50
{
    char a00[16];
    unsigned aHasBits[1];
    int nCachedSize;
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object36_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    int n20;
    char pad24[0x4];
    Object36_141173F50()
    {
        pVtbl = g_00000001417CAA78;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = (void*)pEmpty;
        n20 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object37_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    char pad1C[0x4];
    Object37_141173F50()
    {
        pVtbl = g_00000001417CB4D0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n18 = 0;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object38_141173F50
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
    Object38_141173F50()
    {
        pVtbl = g_00000001417CB6D8;
        p08 = nullptr;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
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

struct Object39_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    bool n20;
    char pad21[0x7];
    Object39_141173F50()
    {
        pVtbl = g_00000001417CBE30;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
        p18 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Object40_141173F50
{
    const void* pVtbl;
    void* p08;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    Object40_141173F50()
    {
        pVtbl = g_00000001417CAEE0;
        p08 = nullptr;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = nullptr;
        p20 = nullptr;
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

// Points the default instance at the default instances of its message fields.
struct Links1_141173F50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links2_141173F50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8C8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8C8;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links3_141173F50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0FB80 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0FB80;
        if (g_0000000141E0F868 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F868;
        if (g_0000000141E0F8F0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141E0F8F0;
        if (g_0000000141E0F850 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x38) = (void*)g_0000000141E0F850;
        if (g_0000000141E0F8B8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x40) = (void*)g_0000000141E0F8B8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links4_141173F50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F898 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x78) = (void*)g_0000000141E0F898;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links5_141173F50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F888 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F888;
        if (g_0000000141E0F878 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)g_0000000141E0F878;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links6_141173F50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F8D8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F8D8;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links7_141173F50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141E0F908::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141E0F908::default_instance_;
        if (g_0000000141E0F828 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F828;
        if (ParentalControlInfo_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)ParentalControlInfo_default_instance_;
        if (g_0000000141E0F870 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x78) = (void*)g_0000000141E0F870;
        if (PlayScheduleRestriction_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x80) = (void*)PlayScheduleRestriction_default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links8_141173F50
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
struct Links9_141173F50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (GameLevelInfo_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)GameLevelInfo_default_instance_;
        if (g_0000000141E0F860 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F860;
        if (g_0000000141E0F8A0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x28) = (void*)g_0000000141E0F8A0;
        if (RAFInfo_default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x30) = (void*)RAFInfo_default_instance_;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links10_141173F50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (Instance_141E0F930::default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)Instance_141E0F930::default_instance_;
        if (g_0000000141E0F8B8 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F8B8;
        if (g_0000000141E0F8E0 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)g_0000000141F663B0 + 0x0) = (void*)g_0000000141E0F8E0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links11_141173F50
{
    __forceinline void InitAsDefaultInstance()
    {
        *(void**)((char*)this + 0x10) = (void*)g_0000000141DEAF58;
        *(int*)((char*)g_0000000141F663B0 + 0x8) = 0;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links12_141173F50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F810 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x60) = (void*)g_0000000141E0F810;
    }
};

// Points the default instance at the default instances of its message fields.
struct Links13_141173F50
{
    __forceinline void InitAsDefaultInstance()
    {
        if (g_0000000141E0F858 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x18) = (void*)g_0000000141E0F858;
        if (g_0000000141E0F858 == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
        *(void**)((char*)this + 0x20) = (void*)g_0000000141E0F858;
    }
};

// 0x0000000141173F50
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto()
{
    static bool already_here = false;
    if (already_here)
        return;
    already_here = true;

#line 1075 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\account_types.pb.cc"
    GOOGLE_CHECK(::google::protobuf::internal::IsStartupProtobufLibraryStarted());
#line 1076
    GOOGLE_CHECK(!::google::protobuf::internal::IsStartupProtobufLibraryComplete());
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fmessage_options_2eproto();
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();
    sub_0000000140A808C0(g_00000001417C8BE0, 7386);
    InternalRegisterGeneratedFile("bgs/low/pb/client/account_types.proto", (void (*)(void*, void*))&sub_0000000141173090);
    g_0000000141E0F8C8 = (void*)new Object1_141173F50;
    g_0000000141E0F848 = (void*)new Object2_141173F50;
    g_0000000141E0F8E0 = (void*)new Object3_141173F50;
    Instance_141E0F918::default_instance_ = (Settings_141177410*)new Object4_141173F50;
    Instance_141E0F938::default_instance_ = (void*)new Object5_141173F50;
    g_0000000141E0F8D0 = (void*)new Object6_141173F50;
    g_0000000141E0F8E8 = (void*)new Object7_141173F50;
    g_0000000141E0F8F0 = (void*)new Object8_141173F50;
    g_0000000141E0F8B8 = (void*)new Object9_141173F50;
    g_0000000141E0F868 = (void*)new Object10_141173F50;
    g_0000000141E0F850 = (void*)new Object11_141173F50;
    Instance_141E0F928::default_instance_ = (Owner_17BEC0*)new Object12_141173F50;
    g_0000000141E0F898 = (void*)new Object13_141173F50;
    Instance_141E0F908::default_instance_ = (Message_14117C750*)new Message_14117C650;
    g_0000000141E0F828 = (void*)new Object15_141173F50;
    ParentalControlInfo_default_instance_ = (void*)new Object16_141173F50;
    PlayScheduleRestriction_default_instance_ = (void*)new Object17_141173F50;
    GameLevelInfo_default_instance_ = (void*)new Object18_141173F50;
    g_0000000141E0F860 = (void*)new Object19_141173F50;
    g_0000000141E0F8C0 = (void*)new Object20_141173F50;
    g_0000000141E0F8A0 = (void*)new Object21_141173F50;
    RAFInfo_default_instance_ = (void*)new Object22_141173F50;
    Instance_141E0F880::default_instance_ = (Message_1411831D0*)new Object23_141173F50;
    Instance_141E0F8B0::default_instance_ = (Message_1411841A0*)new Object24_141173F50;
    g_0000000141E0F888 = (void*)new Object25_141173F50;
    g_0000000141E0F8D8 = (void*)new Object26_141173F50;
    g_0000000141E0F840 = (void*)new Object27_141173F50;
    g_0000000141E0F870 = (void*)new Object28_141173F50;
    Instance_141E0F940::default_instance_ = (Message_141185B40*)new Object29_141173F50;
    Instance_141E0F920::default_instance_ = (Message*)new Object30_141173F50;
    Instance_141E0F930::default_instance_ = (Message*)new Object31_141173F50;
    Instance_141E0F818::default_instance_ = (Message*)new Object32_141173F50;
    AuthorizedData_default_instance_ = (void*)new Object33_141173F50;
    g_0000000141E0F878 = (void*)new Object34_141173F50;
    g_0000000141F663B0 = (void*)new Object35_141173F50();
    IgrAddress_default_instance_ = (void*)new Object36_141173F50;
    g_0000000141E0F810 = (void*)new Object37_141173F50;
    Instance_141E0F820::default_instance_ = (Object_14118C490*)new Object38_141173F50;
    g_0000000141E0F858 = (void*)new Object39_141173F50;
    Instance_141E0F8F8::default_instance_ = (Object_14118D7B0*)new Object40_141173F50;
    ((Links1_141173F50*)Instance_141E0F918::default_instance_)->InitAsDefaultInstance();
    ((Links2_141173F50*)Instance_141E0F938::default_instance_)->InitAsDefaultInstance();
    ((Links3_141173F50*)Instance_141E0F928::default_instance_)->InitAsDefaultInstance();
    ((Links4_141173F50*)Instance_141E0F908::default_instance_)->InitAsDefaultInstance();
    ((Links5_141173F50*)Instance_141E0F880::default_instance_)->InitAsDefaultInstance();
    ((Links6_141173F50*)Instance_141E0F8B0::default_instance_)->InitAsDefaultInstance();
    ((Links7_141173F50*)Instance_141E0F940::default_instance_)->InitAsDefaultInstance();
    ((Links8_141173F50*)Instance_141E0F920::default_instance_)->InitAsDefaultInstance();
    ((Links9_141173F50*)Instance_141E0F930::default_instance_)->InitAsDefaultInstance();
    ((Links10_141173F50*)Instance_141E0F818::default_instance_)->InitAsDefaultInstance();
    ((Links11_141173F50*)g_0000000141F663B0)->InitAsDefaultInstance();
    ((Links12_141173F50*)Instance_141E0F820::default_instance_)->InitAsDefaultInstance();
    ((Links13_141173F50*)Instance_141E0F8F8::default_instance_)->InitAsDefaultInstance();
    sub_0000000140A6C280(&sub_0000000141173850);
}
