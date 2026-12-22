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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();   // 0x000000014123C6C0
// the messages' descriptors, reflections, default instances and field offsets
extern void* g_0000000141F67468;   // 0x0000000141F67468
extern void* g_0000000141E10098;   // 0x0000000141E10098
extern const int g_000000014173B81C[];   // 0x000000014173B81C
extern void* g_0000000141F67470;   // 0x0000000141F67470
extern void* g_0000000141F67378;   // 0x0000000141F67378
extern void* g_0000000141E10040;   // 0x0000000141E10040
extern const int g_000000014173B81C_2[];   // 0x000000014173B81C
extern void* g_0000000141F67400;   // 0x0000000141F67400
extern void* g_0000000141F67410;   // 0x0000000141F67410
extern void* g_0000000141E100B8;   // 0x0000000141E100B8
extern int g_0000000141749CD4[];   // 0x0000000141749CD4
extern void* g_0000000141F673F0;   // 0x0000000141F673F0
extern void* g_0000000141F67428;   // 0x0000000141F67428
extern void* g_0000000141E10068;   // 0x0000000141E10068
extern const int g_00000001417CE7D8[];   // 0x00000001417CE7D8
extern void* g_0000000141F67390;   // 0x0000000141F67390
extern void* g_0000000141F673C8;   // 0x0000000141F673C8
extern void* g_0000000141E10090;   // 0x0000000141E10090
extern const int g_0000000141749CD4_2[];   // 0x0000000141749CD4
extern void* g_0000000141F67460;   // 0x0000000141F67460
extern void* g_0000000141F67408;   // 0x0000000141F67408
extern void* g_0000000141E100C0;   // 0x0000000141E100C0
extern const int g_00000001417CE7D8_2[];   // 0x00000001417CE7D8
extern void* g_0000000141F67450;   // 0x0000000141F67450
extern void* g_0000000141F67380;   // 0x0000000141F67380
struct Message_14123EB70;
extern Message_14123EB70* g_0000000141E10038;   // 0x0000000141E10038
extern const int g_000000014174A138[];   // 0x000000014174A138
extern void* g_0000000141F67478;   // 0x0000000141F67478
extern void* g_0000000141F67388;   // 0x0000000141F67388
extern void* g_0000000141E10050;   // 0x0000000141E10050
extern const int g_00000001417CE7D8_3[];   // 0x00000001417CE7D8
extern void* g_0000000141F673A0;   // 0x0000000141F673A0
extern void* g_0000000141F673B8;   // 0x0000000141F673B8
extern void* g_0000000141E10070;   // 0x0000000141E10070
extern const int g_0000000141749CD4_3[];   // 0x0000000141749CD4
extern void* g_0000000141F67458;   // 0x0000000141F67458
extern void* g_0000000141F673F8;   // 0x0000000141F673F8
extern void* g_0000000141E10048;   // 0x0000000141E10048
extern const int g_0000000141749CD4_4[];   // 0x0000000141749CD4
extern void* g_0000000141F67430;   // 0x0000000141F67430
extern void* g_0000000141F67498;   // 0x0000000141F67498
extern void* g_0000000141E10060;   // 0x0000000141E10060
extern const int g_000000014174A138_2[];   // 0x000000014174A138
extern void* g_0000000141F67480;   // 0x0000000141F67480
extern void* g_0000000141F67420;   // 0x0000000141F67420
extern void* g_0000000141E10078;   // 0x0000000141E10078
extern const int g_00000001417CE7D8_4[];   // 0x00000001417CE7D8
extern void* g_0000000141F673C0;   // 0x0000000141F673C0
extern void* g_0000000141F67440;   // 0x0000000141F67440
struct Message_141240880;
struct Message_141E10030
{
    static Message_141240880* default_instance_;   // 0x0000000141E10030
};
extern const int g_000000014174A138_3[];   // 0x000000014174A138
extern void* g_0000000141F673D8;   // 0x0000000141F673D8
extern void* g_0000000141F67438;   // 0x0000000141F67438
extern void* g_0000000141E10058;   // 0x0000000141E10058
extern const int g_0000000141749CD4_5[];   // 0x0000000141749CD4
extern void* g_0000000141F67368;   // 0x0000000141F67368
extern void* g_0000000141F67448;   // 0x0000000141F67448
extern void* g_0000000141E10088;   // 0x0000000141E10088
extern const int g_000000014173B81C_3[];   // 0x000000014173B81C
extern void* g_0000000141F67398;   // 0x0000000141F67398
extern void* g_0000000141F673D0;   // 0x0000000141F673D0
extern void* g_0000000141E100A8;   // 0x0000000141E100A8
extern const int g_000000014174A138_4[];   // 0x000000014174A138
extern void* g_0000000141F67370;   // 0x0000000141F67370
extern void* g_0000000141F67490;   // 0x0000000141F67490
extern void* g_0000000141E10080;   // 0x0000000141E10080
extern const int g_0000000141749CD4_6[];   // 0x0000000141749CD4
extern void* g_0000000141F673E8;   // 0x0000000141F673E8
extern void* g_0000000141F673A8;   // 0x0000000141F673A8
extern void* g_0000000141E100B0;   // 0x0000000141E100B0
extern const int g_0000000141749CD4_7[];   // 0x0000000141749CD4
extern void* g_0000000141F673B0;   // 0x0000000141F673B0
extern void* g_0000000141F67488;   // 0x0000000141F67488
extern void* g_0000000141F67418;   // 0x0000000141F67418
struct Message_141242E00;
struct Message_141E100A0
{
    static Message_141242E00* default_instance_;   // 0x0000000141E100A0
};
extern const int g_000000014174A138_5[];   // 0x000000014174A138

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x000000014123AF30
void sub_000000014123AF30()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
    const FileDescriptor_140712050* file = DescriptorPool_140712050::generated_pool()->FindFileByName(ProtoName_140712050("bgs/low/pb/client/api/client/v2/friends_service.proto"));
#line 98 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\friends_service.pb.cc"
    GOOGLE_CHECK(file != NULL);
    g_0000000141F67468 = (void*)file->message_type(0);
    GeneratedMessageReflection_140712050* pReflection1 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67468, (Message_140712050* const&)g_0000000141E10098, (const int*)g_000000014173B81C, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x18);
    void* pDescriptor1 = (void*)file->message_type(1);
    g_0000000141F67470 = pReflection1;
    g_0000000141F67378 = pDescriptor1;
    GeneratedMessageReflection_140712050* pReflection3 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67378, (Message_140712050* const&)g_0000000141E10040, (const int*)g_000000014173B81C_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x18);
    void* pDescriptor3 = (void*)file->message_type(2);
    g_0000000141F67400 = pReflection3;
    g_0000000141F67410 = pDescriptor3;
    GeneratedMessageReflection_140712050* pReflection5 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67410, (Message_140712050* const&)g_0000000141E100B8, (const int*)g_0000000141749CD4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor5 = (void*)file->message_type(3);
    g_0000000141F673F0 = pReflection5;
    g_0000000141F67428 = pDescriptor5;
    GeneratedMessageReflection_140712050* pReflection7 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67428, (Message_140712050* const&)g_0000000141E10068, (const int*)g_00000001417CE7D8, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x38);
    void* pDescriptor7 = (void*)file->message_type(4);
    g_0000000141F67390 = pReflection7;
    g_0000000141F673C8 = pDescriptor7;
    GeneratedMessageReflection_140712050* pReflection9 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F673C8, (Message_140712050* const&)g_0000000141E10090, (const int*)g_0000000141749CD4_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor9 = (void*)file->message_type(5);
    g_0000000141F67460 = pReflection9;
    g_0000000141F67408 = pDescriptor9;
    GeneratedMessageReflection_140712050* pReflection11 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67408, (Message_140712050* const&)g_0000000141E100C0, (const int*)g_00000001417CE7D8_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x38);
    void* pDescriptor11 = (void*)file->message_type(6);
    g_0000000141F67450 = pReflection11;
    g_0000000141F67380 = pDescriptor11;
    GeneratedMessageReflection_140712050* pReflection13 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67380, (Message_140712050* const&)g_0000000141E10038, (const int*)g_000000014174A138, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor13 = (void*)file->message_type(7);
    g_0000000141F67478 = pReflection13;
    g_0000000141F67388 = pDescriptor13;
    GeneratedMessageReflection_140712050* pReflection15 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67388, (Message_140712050* const&)g_0000000141E10050, (const int*)g_00000001417CE7D8_3, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x38);
    void* pDescriptor15 = (void*)file->message_type(8);
    g_0000000141F673A0 = pReflection15;
    g_0000000141F673B8 = pDescriptor15;
    GeneratedMessageReflection_140712050* pReflection17 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F673B8, (Message_140712050* const&)g_0000000141E10070, (const int*)g_0000000141749CD4_3, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor17 = (void*)file->message_type(9);
    g_0000000141F67458 = pReflection17;
    g_0000000141F673F8 = pDescriptor17;
    GeneratedMessageReflection_140712050* pReflection19 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F673F8, (Message_140712050* const&)g_0000000141E10048, (const int*)g_0000000141749CD4_4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor19 = (void*)file->message_type(10);
    g_0000000141F67430 = pReflection19;
    g_0000000141F67498 = pDescriptor19;
    GeneratedMessageReflection_140712050* pReflection21 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67498, (Message_140712050* const&)g_0000000141E10060, (const int*)g_000000014174A138_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor21 = (void*)file->message_type(11);
    g_0000000141F67480 = pReflection21;
    g_0000000141F67420 = pDescriptor21;
    GeneratedMessageReflection_140712050* pReflection23 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67420, (Message_140712050* const&)g_0000000141E10078, (const int*)g_00000001417CE7D8_4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x38);
    void* pDescriptor23 = (void*)file->message_type(12);
    g_0000000141F673C0 = pReflection23;
    g_0000000141F67440 = pDescriptor23;
    GeneratedMessageReflection_140712050* pReflection25 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67440, (Message_140712050* const&)Message_141E10030::default_instance_, (const int*)g_000000014174A138_3, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor25 = (void*)file->message_type(13);
    g_0000000141F673D8 = pReflection25;
    g_0000000141F67438 = pDescriptor25;
    GeneratedMessageReflection_140712050* pReflection27 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67438, (Message_140712050* const&)g_0000000141E10058, (const int*)g_0000000141749CD4_5, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor27 = (void*)file->message_type(14);
    g_0000000141F67368 = pReflection27;
    g_0000000141F67448 = pDescriptor27;
    GeneratedMessageReflection_140712050* pReflection29 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67448, (Message_140712050* const&)g_0000000141E10088, (const int*)g_000000014173B81C_3, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x18);
    void* pDescriptor29 = (void*)file->message_type(15);
    g_0000000141F67398 = pReflection29;
    g_0000000141F673D0 = pDescriptor29;
    GeneratedMessageReflection_140712050* pReflection31 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F673D0, (Message_140712050* const&)g_0000000141E100A8, (const int*)g_000000014174A138_4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor31 = (void*)file->message_type(16);
    g_0000000141F67370 = pReflection31;
    g_0000000141F67490 = pDescriptor31;
    GeneratedMessageReflection_140712050* pReflection33 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67490, (Message_140712050* const&)g_0000000141E10080, (const int*)g_0000000141749CD4_6, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor33 = (void*)file->message_type(17);
    g_0000000141F673E8 = pReflection33;
    g_0000000141F673A8 = pDescriptor33;
    GeneratedMessageReflection_140712050* pReflection35 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F673A8, (Message_140712050* const&)g_0000000141E100B0, (const int*)g_0000000141749CD4_7, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor35 = (void*)file->message_type(18);
    g_0000000141F673B0 = pReflection35;
    g_0000000141F67488 = pDescriptor35;
    g_0000000141F67418 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67488, (Message_140712050* const&)Message_141E100A0::default_instance_, (const int*)g_000000014174A138_5, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
}
