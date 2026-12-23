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
struct String_140035890;
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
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
        sub_000000014005F130((String_140035890*)((void*)&message_), (const char*)((void*)szText), (__int64)(N - 1));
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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto();   // 0x000000014121D380
// the messages' descriptors, reflections, default instances and field offsets
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141F671E8
struct Message_14121E4C0;
struct Message_141E0FF68
{
    static Message_14121E4C0* default_instance_;   // 0x0000000141E0FF68
};
extern const int g_00000001417E0A10[];   // 0x00000001417E0A10
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeRequest_reflection_;   // 0x0000000141F671F0
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141F67168
struct Defaults_14121ECE0;
struct Message_141E0FF48
{
    static Defaults_14121ECE0* default_instance_;   // 0x0000000141E0FF48
};
extern int g_0000000141749290[];   // 0x0000000141749290
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsubscribeRequest_reflection_;   // 0x0000000141F671A8
extern const ::google::protobuf::Descriptor* UpdateRequest_descriptor_;   // 0x0000000141F671B8
struct Message_141E0FF58
{
    static void* default_instance_;   // 0x0000000141E0FF58
};
extern const int g_00000001417E0968[];   // 0x00000001417E0968
extern const ::google::protobuf::internal::GeneratedMessageReflection* UpdateRequest_reflection_;   // 0x0000000141F67190
extern const ::google::protobuf::Descriptor* QueryRequest_descriptor_;   // 0x0000000141F671A0
struct Message;
struct Message_141E0FF60
{
    static Message* default_instance_;   // 0x0000000141E0FF60
};
extern const int g_000000014176F9E0[];   // 0x000000014176F9E0
extern const ::google::protobuf::internal::GeneratedMessageReflection* QueryRequest_reflection_;   // 0x0000000141F671B0
extern const ::google::protobuf::Descriptor* QueryResponse_descriptor_;   // 0x0000000141F671D8
struct Deletable_0000000140714120;
extern Deletable_0000000140714120* g_0000000141E0FF80;   // 0x0000000141E0FF80
extern int g_0000000141749CD4[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* QueryResponse_reflection_;   // 0x0000000141F671E0
extern const ::google::protobuf::Descriptor* BatchSubscribeRequest_descriptor_;   // 0x0000000141F67178
struct Message141221330;
struct Message_141E0FF50
{
    static Message141221330* default_instance_;   // 0x0000000141E0FF50
};
extern const int g_00000001417E08B8[];   // 0x00000001417E08B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* BatchSubscribeRequest_reflection_;   // 0x0000000141F671D0
extern const ::google::protobuf::Descriptor* SubscribeResult_descriptor_;   // 0x0000000141F67188
struct Message_141E0FF88
{
    static Message* default_instance_;   // 0x0000000141E0FF88
};
extern const int g_000000014174A138[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeResult_reflection_;   // 0x0000000141F671F8
extern const ::google::protobuf::Descriptor* BatchSubscribeResponse_descriptor_;   // 0x0000000141F67180
extern Deletable_0000000140714120* g_0000000141E0FF78;   // 0x0000000141E0FF78
extern const int g_0000000141749CD4_2[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* BatchSubscribeResponse_reflection_;   // 0x0000000141F67170
extern const ::google::protobuf::Descriptor* BatchUnsubscribeRequest_descriptor_;   // 0x0000000141F671C0
extern void* BatchUnsubscribeRequest_reflection_;   // 0x0000000141F671C8
struct Message141222990;
extern Message141222990* BatchUnsubscribeRequest_default_instance_;   // 0x0000000141E0FF70
extern const int g_000000014176F9E0_2[];   // 0x000000014176F9E0

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x000000014121C700
void sub_000000014121C700()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto();
    const FileDescriptor_140712050* file = DescriptorPool_140712050::generated_pool()->FindFileByName(ProtoName_140712050("bgs/low/pb/client/presence_service.proto"));
#line 67 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\presence_service.pb.cc"
    GOOGLE_CHECK(file != NULL);
    SubscribeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(0);
    GeneratedMessageReflection_140712050* pReflection1 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SubscribeRequest_descriptor_, (Message_140712050* const&)Message_141E0FF68::default_instance_, (const int*)g_00000001417E0A10, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x58);
    void* pDescriptor1 = (void*)file->message_type(1);
    SubscribeRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection1;
    UnsubscribeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor1;
    GeneratedMessageReflection_140712050* pReflection3 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)UnsubscribeRequest_descriptor_, (Message_140712050* const&)Message_141E0FF48::default_instance_, (const int*)g_0000000141749290, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor3 = (void*)file->message_type(2);
    UnsubscribeRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection3;
    UpdateRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor3;
    GeneratedMessageReflection_140712050* pReflection5 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)UpdateRequest_descriptor_, (Message_140712050* const&)Message_141E0FF58::default_instance_, (const int*)g_00000001417E0968, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x48);
    void* pDescriptor5 = (void*)file->message_type(3);
    UpdateRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection5;
    QueryRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor5;
    GeneratedMessageReflection_140712050* pReflection7 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)QueryRequest_descriptor_, (Message_140712050* const&)Message_141E0FF60::default_instance_, (const int*)g_000000014176F9E0, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x40);
    void* pDescriptor7 = (void*)file->message_type(4);
    QueryRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection7;
    QueryResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor7;
    GeneratedMessageReflection_140712050* pReflection9 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)QueryResponse_descriptor_, (Message_140712050* const&)g_0000000141E0FF80, (const int*)g_0000000141749CD4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor9 = (void*)file->message_type(5);
    QueryResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection9;
    BatchSubscribeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor9;
    GeneratedMessageReflection_140712050* pReflection11 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)BatchSubscribeRequest_descriptor_, (Message_140712050* const&)Message_141E0FF50::default_instance_, (const int*)g_00000001417E08B8, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x68);
    void* pDescriptor11 = (void*)file->message_type(6);
    BatchSubscribeRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection11;
    SubscribeResult_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor11;
    GeneratedMessageReflection_140712050* pReflection13 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SubscribeResult_descriptor_, (Message_140712050* const&)Message_141E0FF88::default_instance_, (const int*)g_000000014174A138, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor13 = (void*)file->message_type(7);
    SubscribeResult_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection13;
    BatchSubscribeResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor13;
    GeneratedMessageReflection_140712050* pReflection15 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)BatchSubscribeResponse_descriptor_, (Message_140712050* const&)g_0000000141E0FF78, (const int*)g_0000000141749CD4_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor15 = (void*)file->message_type(8);
    BatchSubscribeResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection15;
    BatchUnsubscribeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor15;
    BatchUnsubscribeRequest_reflection_ = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)BatchUnsubscribeRequest_descriptor_, (Message_140712050* const&)BatchUnsubscribeRequest_default_instance_, (const int*)g_000000014176F9E0_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x40);
}
