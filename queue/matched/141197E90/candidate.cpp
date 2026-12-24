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

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
struct String_1400357E0
{
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
void sub_00000001409F2240();   // 0x00000001409F2240

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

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

#include <cstddef>
#define GOOGLE_CHECK(EXPRESSION) \
    (EXPRESSION) ? (void)0 : LogFinisher_ProtoMerge() = LogMessage_ProtoMerge(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

// google::protobuf (2.6): descriptors and the generated messages' reflection.
struct Descriptor_1406A2350
{
    char unk0x00[0x50];
    const Descriptor_1406A2350* nested_types_;      // 0x50
    char unk0x58[0x30];

    const Descriptor_1406A2350* nested_type(int nIndex) const { return nested_types_ + nIndex; }
};
struct FileDescriptor_1406A2350
{
    char unk0x00[0x50];
    const Descriptor_1406A2350* message_types_;     // 0x50

    const Descriptor_1406A2350* message_type(int nIndex) const { return message_types_ + nIndex; }
};
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct ProtoName_1406A2350
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    template <unsigned int N>
    __forceinline ProtoName_1406A2350(const char (&szText)[N])
    {
        sub_000000014005CDB0((String_1400357E0*)this, szText, N - 1);
    }
    __forceinline ~ProtoName_1406A2350()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pText = pData;
            sub_0000000140B3AC60()->Free(pText);
        }
    }
};

struct DescriptorPool_1406A2350
{
    static const DescriptorPool_1406A2350* const& generated_pool();
    const FileDescriptor_1406A2350* FindFileByName(const ProtoName_1406A2350& tName) const;   // 0x0000000140A06C70
};
void sub_0000000140A06AA0();   // 0x0000000140A06AA0
extern const DescriptorPool_1406A2350* g_0000000141E36940;   // 0x0000000141E36940
__forceinline const DescriptorPool_1406A2350* const& DescriptorPool_1406A2350::generated_pool()
{
    sub_0000000140A06AA0();
    return g_0000000141E36940;
}
// MessageFactory::generated_factory()
void* sub_00000001409F0070();   // 0x00000001409F0070

struct Message_1406A2350;
extern void* g_000000014167EDC8[];   // 0x000000014167EDC8

struct GeneratedMessageReflection_1406A2350
{
    void** pVtbl;                                   // 0x00
    const Descriptor_1406A2350* descriptor_;        // 0x08
    const Message_1406A2350* default_instance_;     // 0x10
    const void* default_oneof_instance_;            // 0x18
    const int* offsets_;                            // 0x20
    int has_bits_offset_;                           // 0x28
    int oneof_case_offset_;                         // 0x2C
    int unknown_fields_offset_;                     // 0x30
    int extensions_offset_;                         // 0x34
    int object_size_;                               // 0x38
    const DescriptorPool_1406A2350* descriptor_pool_;   // 0x40
    void* message_factory_;                         // 0x48

    __forceinline GeneratedMessageReflection_1406A2350(const Descriptor_1406A2350* const& descriptor, Message_1406A2350* const& default_instance,
                                         const int offsets[], int has_bits_offset, int unknown_fields_offset, int extensions_offset,
                                         const DescriptorPool_1406A2350* const& descriptor_pool, void* factory, int object_size)
    {
        descriptor_ = descriptor;
        default_instance_ = default_instance;
        const DescriptorPool_1406A2350* p = descriptor_pool;
        pVtbl = g_000000014167EDC8;
        offsets_ = offsets;
        has_bits_offset_ = has_bits_offset;
        unknown_fields_offset_ = unknown_fields_offset;
        extensions_offset_ = extensions_offset;
        object_size_ = object_size;
        descriptor_pool_ = p == nullptr ? DescriptorPool_1406A2350::generated_pool() : p;
        message_factory_ = factory;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// protobuf_AddDesc of the file.
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto();   // 0x0000000141198B10
// the messages' descriptors, reflections, default instances and field offsets
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141E77F78
struct Message_141199C50;
struct Message_141D20D38
{
    static Message_141199C50* default_instance_;   // 0x0000000141D20D38
};
extern const int g_00000001416F3330[];   // 0x00000001416F3330
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeRequest_reflection_;   // 0x0000000141E77F80
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141E77EF8
struct Defaults_14119A470;
struct Message_141D20D40
{
    static Defaults_14119A470* default_instance_;   // 0x0000000141D20D40
};
extern int g_000000014165C690[];   // 0x000000014165C690
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsubscribeRequest_reflection_;   // 0x0000000141E77F38
extern const ::google::protobuf::Descriptor* UpdateRequest_descriptor_;   // 0x0000000141E77F48
struct Message_141D20D48
{
    static void* default_instance_;   // 0x0000000141D20D48
};
extern const int g_00000001416F3510[];   // 0x00000001416F3510
extern const ::google::protobuf::internal::GeneratedMessageReflection* UpdateRequest_reflection_;   // 0x0000000141E77F20
extern const ::google::protobuf::Descriptor* QueryRequest_descriptor_;   // 0x0000000141E77F30
struct Message;
struct Message_141D20D58
{
    static Message* default_instance_;   // 0x0000000141D20D58
};
extern const int g_0000000141682508[];   // 0x0000000141682508
extern const ::google::protobuf::internal::GeneratedMessageReflection* QueryRequest_reflection_;   // 0x0000000141E77F40
extern const ::google::protobuf::Descriptor* QueryResponse_descriptor_;   // 0x0000000141E77F68
struct Deletable_00000001406A4420;
extern Deletable_00000001406A4420* g_0000000141D20D30;   // 0x0000000141D20D30
extern int g_000000014165D0F0[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* QueryResponse_reflection_;   // 0x0000000141E77F70
extern const ::google::protobuf::Descriptor* BatchSubscribeRequest_descriptor_;   // 0x0000000141E77F08
struct Message141221330;
struct Message_141D20D50
{
    static Message141221330* default_instance_;   // 0x0000000141D20D50
};
extern const int g_00000001416F2F88[];   // 0x00000001416F2F88
extern const ::google::protobuf::internal::GeneratedMessageReflection* BatchSubscribeRequest_reflection_;   // 0x0000000141E77F60
extern const ::google::protobuf::Descriptor* SubscribeResult_descriptor_;   // 0x0000000141E77F18
struct Message_141D20D28
{
    static Message* default_instance_;   // 0x0000000141D20D28
};
extern const int g_000000014165D550[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeResult_reflection_;   // 0x0000000141E77F88
extern const ::google::protobuf::Descriptor* BatchSubscribeResponse_descriptor_;   // 0x0000000141E77F10
extern Deletable_00000001406A4420* g_0000000141D20D20;   // 0x0000000141D20D20
extern const int g_000000014165D0F0_2[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* BatchSubscribeResponse_reflection_;   // 0x0000000141E77F00
extern const ::google::protobuf::Descriptor* BatchUnsubscribeRequest_descriptor_;   // 0x0000000141E77F50
extern void* BatchUnsubscribeRequest_reflection_;   // 0x0000000141E77F58
struct Message141222990;
extern Message141222990* BatchUnsubscribeRequest_default_instance_;   // 0x0000000141D20D60
extern const int g_0000000141682508_2[];   // 0x0000000141682508

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x0000000141197E90
void sub_0000000141197E90()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto();
    const FileDescriptor_1406A2350* file = DescriptorPool_1406A2350::generated_pool()->FindFileByName(ProtoName_1406A2350("bgs/low/pb/client/presence_service.proto"));
#line 67 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\presence_service.pb.cc"
    GOOGLE_CHECK(file != NULL);
    SubscribeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(0);
    GeneratedMessageReflection_1406A2350* pReflection1 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SubscribeRequest_descriptor_, (Message_1406A2350* const&)Message_141D20D38::default_instance_, (const int*)g_00000001416F3330, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x58);
    void* pDescriptor1 = (void*)file->message_type(1);
    SubscribeRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection1;
    UnsubscribeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor1;
    GeneratedMessageReflection_1406A2350* pReflection3 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)UnsubscribeRequest_descriptor_, (Message_1406A2350* const&)Message_141D20D40::default_instance_, (const int*)g_000000014165C690, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor3 = (void*)file->message_type(2);
    UnsubscribeRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection3;
    UpdateRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor3;
    GeneratedMessageReflection_1406A2350* pReflection5 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)UpdateRequest_descriptor_, (Message_1406A2350* const&)Message_141D20D48::default_instance_, (const int*)g_00000001416F3510, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x48);
    void* pDescriptor5 = (void*)file->message_type(3);
    UpdateRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection5;
    QueryRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor5;
    GeneratedMessageReflection_1406A2350* pReflection7 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)QueryRequest_descriptor_, (Message_1406A2350* const&)Message_141D20D58::default_instance_, (const int*)g_0000000141682508, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x40);
    void* pDescriptor7 = (void*)file->message_type(4);
    QueryRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection7;
    QueryResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor7;
    GeneratedMessageReflection_1406A2350* pReflection9 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)QueryResponse_descriptor_, (Message_1406A2350* const&)g_0000000141D20D30, (const int*)g_000000014165D0F0, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor9 = (void*)file->message_type(5);
    QueryResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection9;
    BatchSubscribeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor9;
    GeneratedMessageReflection_1406A2350* pReflection11 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)BatchSubscribeRequest_descriptor_, (Message_1406A2350* const&)Message_141D20D50::default_instance_, (const int*)g_00000001416F2F88, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x68);
    void* pDescriptor11 = (void*)file->message_type(6);
    BatchSubscribeRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection11;
    SubscribeResult_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor11;
    GeneratedMessageReflection_1406A2350* pReflection13 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SubscribeResult_descriptor_, (Message_1406A2350* const&)Message_141D20D28::default_instance_, (const int*)g_000000014165D550, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x28);
    void* pDescriptor13 = (void*)file->message_type(7);
    SubscribeResult_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection13;
    BatchSubscribeResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor13;
    GeneratedMessageReflection_1406A2350* pReflection15 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)BatchSubscribeResponse_descriptor_, (Message_1406A2350* const&)g_0000000141D20D20, (const int*)g_000000014165D0F0_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor15 = (void*)file->message_type(8);
    BatchSubscribeResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection15;
    BatchUnsubscribeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor15;
    BatchUnsubscribeRequest_reflection_ = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)BatchUnsubscribeRequest_descriptor_, (Message_1406A2350* const&)BatchUnsubscribeRequest_default_instance_, (const int*)g_0000000141682508_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x40);
}
