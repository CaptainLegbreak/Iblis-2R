// iblis: std:c++17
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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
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

#include <cstddef>
#define GOOGLE_CHECK(EXPRESSION) \
    (EXPRESSION) ? (void)0 : LogFinisher_ProtoMerge() = LogMessage_ProtoMerge(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

// google::protobuf (2.6): descriptors and the generated messages' reflection.
struct Descriptor_140712050
{
    char unk0x00[0x50];
    const Descriptor_140712050* nested_types_;      // 0x50
    char unk0x58[0x30];

    const Descriptor_140712050* nested_type(int nIndex) const { return nested_types_ + nIndex; }
};
struct FileDescriptor_140712050
{
    char unk0x00[0x50];
    const Descriptor_140712050* message_types_;     // 0x50

    const Descriptor_140712050* message_type(int nIndex) const { return message_types_ + nIndex; }
};
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct ProtoName_140712050
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    template <unsigned int N>
    __forceinline ProtoName_140712050(const char (&szText)[N])
    {
        sub_000000014005CDA0((String_140035890*)this, szText, N - 1);
    }
    __forceinline ~ProtoName_140712050()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pText = pData;
            sub_0000000140BB4BD0()->Free(pText);
        }
    }
};

struct DescriptorPool_140712050
{
    static const DescriptorPool_140712050* const& generated_pool();
    const FileDescriptor_140712050* FindFileByName(const ProtoName_140712050& tName) const;   // 0x0000000140A80A00
};
void sub_0000000140A80830();   // 0x0000000140A80830
extern const DescriptorPool_140712050* g_0000000141F25BB0;   // 0x0000000141F25BB0
__forceinline const DescriptorPool_140712050* const& DescriptorPool_140712050::generated_pool()
{
    sub_0000000140A80830();
    return g_0000000141F25BB0;
}
// MessageFactory::generated_factory()
void* sub_0000000140A69D80();   // 0x0000000140A69D80

struct Message_140712050;
extern void* g_000000014176BFB8[];   // 0x000000014176BFB8

struct GeneratedMessageReflection_140712050
{
    void** pVtbl;                                   // 0x00
    const Descriptor_140712050* descriptor_;        // 0x08
    const Message_140712050* default_instance_;     // 0x10
    const void* default_oneof_instance_;            // 0x18
    const int* offsets_;                            // 0x20
    int has_bits_offset_;                           // 0x28
    int oneof_case_offset_;                         // 0x2C
    int unknown_fields_offset_;                     // 0x30
    int extensions_offset_;                         // 0x34
    int object_size_;                               // 0x38
    const DescriptorPool_140712050* descriptor_pool_;   // 0x40
    void* message_factory_;                         // 0x48

    __forceinline GeneratedMessageReflection_140712050(const Descriptor_140712050* const& descriptor, Message_140712050* const& default_instance,
                                         const int offsets[], int has_bits_offset, int unknown_fields_offset, int extensions_offset,
                                         const DescriptorPool_140712050* const& descriptor_pool, void* factory, int object_size)
    {
        descriptor_ = descriptor;
        default_instance_ = default_instance;
        const DescriptorPool_140712050* p = descriptor_pool;
        pVtbl = g_000000014176BFB8;
        offsets_ = offsets;
        has_bits_offset_ = has_bits_offset;
        unknown_fields_offset_ = unknown_fields_offset;
        extensions_offset_ = extensions_offset;
        object_size_ = object_size;
        descriptor_pool_ = p == nullptr ? DescriptorPool_140712050::generated_pool() : p;
        message_factory_ = factory;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// protobuf_AddDesc of the file.
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_service_2eproto();   // 0x000000014120D8E0
// the messages' descriptors, reflections, default instances and field offsets
extern void* g_0000000141F67038;   // 0x0000000141F67038
struct Message;
struct Message_141E0FE60
{
    static Message* default_instance_;   // 0x0000000141E0FE60
};
extern const int g_000000014174A138[];   // 0x000000014174A138
extern void* g_0000000141F66FC8;   // 0x0000000141F66FC8
extern void* g_0000000141F67010;   // 0x0000000141F67010
struct Message_141E0FEC0
{
    static Message* default_instance_;   // 0x0000000141E0FEC0
};
extern int g_0000000141749CD4[];   // 0x0000000141749CD4
extern void* g_0000000141F66FD0;   // 0x0000000141F66FD0
extern void* g_0000000141F67108;   // 0x0000000141F67108
struct Message_141E0FF18
{
    static Message* default_instance_;   // 0x0000000141E0FF18
};
extern int g_0000000141749290[];   // 0x0000000141749290
extern void* g_0000000141F66FA8;   // 0x0000000141F66FA8
extern void* g_0000000141F66FF0;   // 0x0000000141F66FF0
extern void* g_0000000141E0FED0;   // 0x0000000141E0FED0
extern const int g_0000000141749CD4_2[];   // 0x0000000141749CD4
extern void* g_0000000141F66FF8;   // 0x0000000141F66FF8
extern void* g_0000000141F67030;   // 0x0000000141F67030
extern void* g_0000000141E0FEE0;   // 0x0000000141E0FEE0
extern const int g_0000000141749CD4_3[];   // 0x0000000141749CD4
extern void* g_0000000141F67090;   // 0x0000000141F67090
extern void* g_0000000141F67040;   // 0x0000000141F67040
extern Message* g_0000000141E0FEE8;   // 0x0000000141E0FEE8
extern const int g_00000001417DEC20[];   // 0x00000001417DEC20
extern void* g_0000000141F67128;   // 0x0000000141F67128
extern void* g_0000000141F67120;   // 0x0000000141F67120
extern Message* g_0000000141E0FF40;   // 0x0000000141E0FF40
extern const int g_000000014174A138_2[];   // 0x000000014174A138
extern void* g_0000000141F66FB8;   // 0x0000000141F66FB8
extern void* g_0000000141F670A0;   // 0x0000000141F670A0
struct Message_141E0FE68
{
    static Message* default_instance_;   // 0x0000000141E0FE68
};
extern const int g_0000000141749CD4_4[];   // 0x0000000141749CD4
extern void* g_0000000141F670C8;   // 0x0000000141F670C8
extern void* g_0000000141F67100;   // 0x0000000141F67100
extern void* g_0000000141E0FF00;   // 0x0000000141E0FF00
extern const int g_0000000141749CD4_5[];   // 0x0000000141749CD4
extern void* g_0000000141F670D0;   // 0x0000000141F670D0
extern void* g_0000000141F66FD8;   // 0x0000000141F66FD8
struct Message_141212210;
struct Message_141E0FEB8
{
    static Message_141212210* default_instance_;   // 0x0000000141E0FEB8
};
extern int g_0000000141748AB8[];   // 0x0000000141748AB8
extern void* g_0000000141F67158;   // 0x0000000141F67158
extern void* g_0000000141F670B0;   // 0x0000000141F670B0
extern Message* g_0000000141E0FE70;   // 0x0000000141E0FE70
extern const int g_000000014174A138_3[];   // 0x000000014174A138
extern void* g_0000000141F67000;   // 0x0000000141F67000
extern void* g_0000000141F67148;   // 0x0000000141F67148
struct Message_141E0FF20
{
    static Message* default_instance_;   // 0x0000000141E0FF20
};
extern const int g_00000001417DECD0[];   // 0x00000001417DECD0
extern void* g_0000000141F67110;   // 0x0000000141F67110
extern void* g_0000000141F670F0;   // 0x0000000141F670F0
extern void* g_0000000141E0FE98;   // 0x0000000141E0FE98
extern const int g_0000000141749CD4_6[];   // 0x0000000141749CD4
extern void* g_0000000141F67118;   // 0x0000000141F67118
extern void* g_0000000141F66FE8;   // 0x0000000141F66FE8
struct Message_141E0FE90
{
    static Message* default_instance_;   // 0x0000000141E0FE90
};
extern const int g_0000000141749CD4_7[];   // 0x0000000141749CD4
extern void* g_0000000141F67160;   // 0x0000000141F67160
extern void* g_0000000141F67058;   // 0x0000000141F67058
struct Message_141E0FF10
{
    static Message* default_instance_;   // 0x0000000141E0FF10
};
extern const int g_0000000141749CD4_8[];   // 0x0000000141749CD4
extern void* g_0000000141F67020;   // 0x0000000141F67020
extern void* g_0000000141F670C0;   // 0x0000000141F670C0
extern void* g_0000000141E0FEF8;   // 0x0000000141E0FEF8
extern const int g_0000000141749290_2[];   // 0x0000000141749290
extern void* g_0000000141F67138;   // 0x0000000141F67138
extern void* g_0000000141F67050;   // 0x0000000141F67050
struct Message_141E0FE80
{
    static void* default_instance_;   // 0x0000000141E0FE80
};
extern const int g_0000000141749CD4_9[];   // 0x0000000141749CD4
extern void* g_0000000141F67048;   // 0x0000000141F67048
extern void* g_0000000141F67008;   // 0x0000000141F67008
struct Message_141E0FF08
{
    static Message* default_instance_;   // 0x0000000141E0FF08
};
extern const int g_0000000141749CD4_10[];   // 0x0000000141749CD4
extern void* g_0000000141F67140;   // 0x0000000141F67140
extern void* g_0000000141F67078;   // 0x0000000141F67078
struct Message_141E0FE88
{
    static void* default_instance_;   // 0x0000000141E0FE88
};
extern const int g_0000000141749CD4_11[];   // 0x0000000141749CD4
extern void* g_0000000141F67060;   // 0x0000000141F67060
extern void* g_0000000141F67070;   // 0x0000000141F67070
struct Message_141E0FEA0
{
    static Message* default_instance_;   // 0x0000000141E0FEA0
};
extern const int g_000000014176F9E0[];   // 0x000000014176F9E0
extern void* g_0000000141F670E0;   // 0x0000000141F670E0
extern void* g_0000000141F66F90;   // 0x0000000141F66F90
extern void* g_0000000141E0FEC8;   // 0x0000000141E0FEC8
extern const int g_0000000141749CD4_12[];   // 0x0000000141749CD4
extern void* g_0000000141F670E8;   // 0x0000000141F670E8
extern void* g_0000000141F66F98;   // 0x0000000141F66F98
struct Message_141E0FE78
{
    static Message* default_instance_;   // 0x0000000141E0FE78
};
extern const int g_0000000141749CD4_13[];   // 0x0000000141749CD4
extern void* g_0000000141F66FE0;   // 0x0000000141F66FE0
extern void* g_0000000141F66FC0;   // 0x0000000141F66FC0
struct Message_141E0FF30
{
    static void* default_instance_;   // 0x0000000141E0FF30
};
extern const int g_0000000141749CD4_14[];   // 0x0000000141749CD4
extern void* g_0000000141F670F8;   // 0x0000000141F670F8
extern void* g_0000000141F670B8;   // 0x0000000141F670B8
struct Message_141E0FED8
{
    static Message* default_instance_;   // 0x0000000141E0FED8
};
extern const int g_0000000141749CD4_15[];   // 0x0000000141749CD4
extern void* g_0000000141F66FA0;   // 0x0000000141F66FA0
extern void* g_0000000141F67088;   // 0x0000000141F67088
struct Message_141E0FEA8
{
    static void* default_instance_;   // 0x0000000141E0FEA8
};
extern const int g_0000000141749CD4_16[];   // 0x0000000141749CD4
extern void* g_0000000141F67068;   // 0x0000000141F67068
extern void* g_0000000141F67098;   // 0x0000000141F67098
extern Message* g_0000000141E0FF28;   // 0x0000000141E0FF28
extern const int g_0000000141748AB8_2[];   // 0x0000000141748AB8
extern void* g_0000000141F67150;   // 0x0000000141F67150
extern void* g_0000000141F670A8;   // 0x0000000141F670A8
extern Message* g_0000000141E0FEB0;   // 0x0000000141E0FEB0
extern const int g_0000000141748AB8_3[];   // 0x0000000141748AB8
extern void* g_0000000141F67080;   // 0x0000000141F67080
extern void* g_0000000141F67130;   // 0x0000000141F67130
struct Message_141219DB0;
struct Message_141E0FEF0
{
    static Message_141219DB0* default_instance_;   // 0x0000000141E0FEF0
};
extern const int g_00000001417DEA48[];   // 0x00000001417DEA48
extern void* g_0000000141F670D8;   // 0x0000000141F670D8
extern void* g_0000000141F67018;   // 0x0000000141F67018
extern void* g_0000000141F66FB0;   // 0x0000000141F66FB0
struct Message_141E0FF38
{
    static Message* default_instance_;   // 0x0000000141E0FF38
};
extern const int g_000000014174A138_4[];   // 0x000000014174A138

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x000000014120B640
void sub_000000014120B640()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_service_2eproto();
    const FileDescriptor_140712050* file = DescriptorPool_140712050::generated_pool()->FindFileByName(ProtoName_140712050("bgs/low/pb/client/account_service.proto"));
#line 127 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\account_service.pb.cc"
    GOOGLE_CHECK(file != NULL);
    g_0000000141F67038 = (void*)file->message_type(0);
    GeneratedMessageReflection_140712050* pReflection1 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67038, (Message_140712050* const&)Message_141E0FE60::default_instance_, (const int*)g_000000014174A138, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor1 = (void*)file->message_type(1);
    g_0000000141F66FC8 = pReflection1;
    g_0000000141F67010 = pDescriptor1;
    GeneratedMessageReflection_140712050* pReflection3 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67010, (Message_140712050* const&)Message_141E0FEC0::default_instance_, (const int*)g_0000000141749CD4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor3 = (void*)file->message_type(2);
    g_0000000141F66FD0 = pReflection3;
    g_0000000141F67108 = pDescriptor3;
    GeneratedMessageReflection_140712050* pReflection5 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67108, (Message_140712050* const&)Message_141E0FF18::default_instance_, (const int*)g_0000000141749290, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor5 = (void*)file->message_type(3);
    g_0000000141F66FA8 = pReflection5;
    g_0000000141F66FF0 = pDescriptor5;
    GeneratedMessageReflection_140712050* pReflection7 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F66FF0, (Message_140712050* const&)g_0000000141E0FED0, (const int*)g_0000000141749CD4_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor7 = (void*)file->message_type(4);
    g_0000000141F66FF8 = pReflection7;
    g_0000000141F67030 = pDescriptor7;
    GeneratedMessageReflection_140712050* pReflection9 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67030, (Message_140712050* const&)g_0000000141E0FEE0, (const int*)g_0000000141749CD4_3, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor9 = (void*)file->message_type(5);
    g_0000000141F67090 = pReflection9;
    g_0000000141F67040 = pDescriptor9;
    GeneratedMessageReflection_140712050* pReflection11 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67040, (Message_140712050* const&)g_0000000141E0FEE8, (const int*)g_00000001417DEC20, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x38);
    void* pDescriptor11 = (void*)file->message_type(6);
    g_0000000141F67128 = pReflection11;
    g_0000000141F67120 = pDescriptor11;
    GeneratedMessageReflection_140712050* pReflection13 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67120, (Message_140712050* const&)g_0000000141E0FF40, (const int*)g_000000014174A138_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor13 = (void*)file->message_type(7);
    g_0000000141F66FB8 = pReflection13;
    g_0000000141F670A0 = pDescriptor13;
    GeneratedMessageReflection_140712050* pReflection15 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F670A0, (Message_140712050* const&)Message_141E0FE68::default_instance_, (const int*)g_0000000141749CD4_4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor15 = (void*)file->message_type(8);
    g_0000000141F670C8 = pReflection15;
    g_0000000141F67100 = pDescriptor15;
    GeneratedMessageReflection_140712050* pReflection17 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67100, (Message_140712050* const&)g_0000000141E0FF00, (const int*)g_0000000141749CD4_5, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor17 = (void*)file->message_type(9);
    g_0000000141F670D0 = pReflection17;
    g_0000000141F66FD8 = pDescriptor17;
    GeneratedMessageReflection_140712050* pReflection19 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F66FD8, (Message_140712050* const&)Message_141E0FEB8::default_instance_, (const int*)g_0000000141748AB8, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x38);
    void* pDescriptor19 = (void*)file->message_type(10);
    g_0000000141F67158 = pReflection19;
    g_0000000141F670B0 = pDescriptor19;
    GeneratedMessageReflection_140712050* pReflection21 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F670B0, (Message_140712050* const&)g_0000000141E0FE70, (const int*)g_000000014174A138_3, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor21 = (void*)file->message_type(11);
    g_0000000141F67000 = pReflection21;
    g_0000000141F67148 = pDescriptor21;
    GeneratedMessageReflection_140712050* pReflection23 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67148, (Message_140712050* const&)Message_141E0FF20::default_instance_, (const int*)g_00000001417DECD0, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor23 = (void*)file->message_type(12);
    g_0000000141F67110 = pReflection23;
    g_0000000141F670F0 = pDescriptor23;
    GeneratedMessageReflection_140712050* pReflection25 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F670F0, (Message_140712050* const&)g_0000000141E0FE98, (const int*)g_0000000141749CD4_6, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor25 = (void*)file->message_type(13);
    g_0000000141F67118 = pReflection25;
    g_0000000141F66FE8 = pDescriptor25;
    GeneratedMessageReflection_140712050* pReflection27 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F66FE8, (Message_140712050* const&)Message_141E0FE90::default_instance_, (const int*)g_0000000141749CD4_7, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor27 = (void*)file->message_type(14);
    g_0000000141F67160 = pReflection27;
    g_0000000141F67058 = pDescriptor27;
    GeneratedMessageReflection_140712050* pReflection29 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67058, (Message_140712050* const&)Message_141E0FF10::default_instance_, (const int*)g_0000000141749CD4_8, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor29 = (void*)file->message_type(15);
    g_0000000141F67020 = pReflection29;
    g_0000000141F670C0 = pDescriptor29;
    GeneratedMessageReflection_140712050* pReflection31 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F670C0, (Message_140712050* const&)g_0000000141E0FEF8, (const int*)g_0000000141749290_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor31 = (void*)file->message_type(16);
    g_0000000141F67138 = pReflection31;
    g_0000000141F67050 = pDescriptor31;
    GeneratedMessageReflection_140712050* pReflection33 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67050, (Message_140712050* const&)Message_141E0FE80::default_instance_, (const int*)g_0000000141749CD4_9, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor33 = (void*)file->message_type(17);
    g_0000000141F67048 = pReflection33;
    g_0000000141F67008 = pDescriptor33;
    GeneratedMessageReflection_140712050* pReflection35 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67008, (Message_140712050* const&)Message_141E0FF08::default_instance_, (const int*)g_0000000141749CD4_10, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor35 = (void*)file->message_type(18);
    g_0000000141F67140 = pReflection35;
    g_0000000141F67078 = pDescriptor35;
    GeneratedMessageReflection_140712050* pReflection37 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67078, (Message_140712050* const&)Message_141E0FE88::default_instance_, (const int*)g_0000000141749CD4_11, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor37 = (void*)file->message_type(19);
    g_0000000141F67060 = pReflection37;
    g_0000000141F67070 = pDescriptor37;
    GeneratedMessageReflection_140712050* pReflection39 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67070, (Message_140712050* const&)Message_141E0FEA0::default_instance_, (const int*)g_000000014176F9E0, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x40);
    void* pDescriptor39 = (void*)file->message_type(20);
    g_0000000141F670E0 = pReflection39;
    g_0000000141F66F90 = pDescriptor39;
    GeneratedMessageReflection_140712050* pReflection41 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F66F90, (Message_140712050* const&)g_0000000141E0FEC8, (const int*)g_0000000141749CD4_12, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor41 = (void*)file->message_type(21);
    g_0000000141F670E8 = pReflection41;
    g_0000000141F66F98 = pDescriptor41;
    GeneratedMessageReflection_140712050* pReflection43 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F66F98, (Message_140712050* const&)Message_141E0FE78::default_instance_, (const int*)g_0000000141749CD4_13, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor43 = (void*)file->message_type(22);
    g_0000000141F66FE0 = pReflection43;
    g_0000000141F66FC0 = pDescriptor43;
    GeneratedMessageReflection_140712050* pReflection45 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F66FC0, (Message_140712050* const&)Message_141E0FF30::default_instance_, (const int*)g_0000000141749CD4_14, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor45 = (void*)file->message_type(23);
    g_0000000141F670F8 = pReflection45;
    g_0000000141F670B8 = pDescriptor45;
    GeneratedMessageReflection_140712050* pReflection47 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F670B8, (Message_140712050* const&)Message_141E0FED8::default_instance_, (const int*)g_0000000141749CD4_15, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor47 = (void*)file->message_type(24);
    g_0000000141F66FA0 = pReflection47;
    g_0000000141F67088 = pDescriptor47;
    GeneratedMessageReflection_140712050* pReflection49 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67088, (Message_140712050* const&)Message_141E0FEA8::default_instance_, (const int*)g_0000000141749CD4_16, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor49 = (void*)file->message_type(25);
    g_0000000141F67068 = pReflection49;
    g_0000000141F67098 = pDescriptor49;
    GeneratedMessageReflection_140712050* pReflection51 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67098, (Message_140712050* const&)g_0000000141E0FF28, (const int*)g_0000000141748AB8_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x38);
    void* pDescriptor51 = (void*)file->message_type(26);
    g_0000000141F67150 = pReflection51;
    g_0000000141F670A8 = pDescriptor51;
    GeneratedMessageReflection_140712050* pReflection53 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F670A8, (Message_140712050* const&)g_0000000141E0FEB0, (const int*)g_0000000141748AB8_3, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x38);
    void* pDescriptor53 = (void*)file->message_type(27);
    g_0000000141F67080 = pReflection53;
    g_0000000141F67130 = pDescriptor53;
    GeneratedMessageReflection_140712050* pReflection55 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67130, (Message_140712050* const&)Message_141E0FEF0::default_instance_, (const int*)g_00000001417DEA48, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x40);
    void* pDescriptor55 = (void*)file->message_type(28);
    g_0000000141F670D8 = pReflection55;
    g_0000000141F67018 = pDescriptor55;
    g_0000000141F66FB0 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67018, (Message_140712050* const&)Message_141E0FF38::default_instance_, (const int*)g_000000014174A138_4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
}
