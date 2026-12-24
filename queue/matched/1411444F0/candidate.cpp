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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto();   // 0x0000000141145290
// the messages' descriptors, reflections, default instances and field offsets
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* LogonRequest_descriptor_;   // 0x0000000141E777B0
struct Deletable_00000001406A4420;
extern Deletable_00000001406A4420* g_0000000141D20998;   // 0x0000000141D20998
extern const int g_00000001416E6B00[];   // 0x00000001416E6B00
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogonRequest_reflection_;   // 0x0000000141E777E0
extern const ::google::protobuf::Descriptor* LogonResult_descriptor_;   // 0x0000000141E777E8
struct Message_141148770;
struct Message_141D20978
{
    static Message_141148770* default_instance_;   // 0x0000000141D20978
};
extern const int g_00000001416E6870[];   // 0x00000001416E6870
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogonResult_reflection_;   // 0x0000000141E77750
extern const ::google::protobuf::Descriptor* LogonUpdateRequest_descriptor_;   // 0x0000000141E777C8
extern Deletable_00000001406A4420* g_0000000141D20988;   // 0x0000000141D20988
extern int g_000000014165D0F0[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogonUpdateRequest_reflection_;   // 0x0000000141E777D0
extern const ::google::protobuf::Descriptor* LogonQueueUpdateRequest_descriptor_;   // 0x0000000141E777B8
extern Deletable_00000001406A4420* g_0000000141D20980;   // 0x0000000141D20980
extern const int g_0000000141664DF8[];   // 0x0000000141664DF8
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogonQueueUpdateRequest_reflection_;   // 0x0000000141E77780
extern const ::google::protobuf::Descriptor* ServerStateChangeRequest_descriptor_;   // 0x0000000141E777A0
extern Deletable_00000001406A4420* g_0000000141D209A0;   // 0x0000000141D209A0
extern const int g_0000000141661E38[];   // 0x0000000141661E38
extern const ::google::protobuf::internal::GeneratedMessageReflection* ServerStateChangeRequest_reflection_;   // 0x0000000141E77770
extern const ::google::protobuf::Descriptor* VersionInfo_descriptor_;   // 0x0000000141E77760
extern Deletable_00000001406A4420* VersionInfo_default_instance_;   // 0x0000000141D209A8
extern const int g_00000001416E6D00[];   // 0x00000001416E6D00
extern const ::google::protobuf::internal::GeneratedMessageReflection* VersionInfo_reflection_;   // 0x0000000141E77758
extern const ::google::protobuf::Descriptor* VersionInfoNotification_descriptor_;   // 0x0000000141E77790
struct Message_141D209B0
{
    static void* default_instance_;   // 0x0000000141D209B0
};
extern const int g_000000014165D0F0_2[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* VersionInfoNotification_reflection_;   // 0x0000000141E777C0
extern const ::google::protobuf::Descriptor* GenerateWebCredentialsRequest_descriptor_;   // 0x0000000141E77778
extern Deletable_00000001406A4420* g_0000000141D209C0;   // 0x0000000141D209C0
extern const int g_000000014165D0F0_3[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GenerateWebCredentialsRequest_reflection_;   // 0x0000000141E77798
extern const ::google::protobuf::Descriptor* GenerateWebCredentialsResponse_descriptor_;   // 0x0000000141E777D8
extern Deletable_00000001406A4420* g_0000000141D209B8;   // 0x0000000141D209B8
extern const int g_000000014165D0F0_4[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GenerateWebCredentialsResponse_reflection_;   // 0x0000000141E77768
extern const ::google::protobuf::Descriptor* VerifyWebCredentialsRequest_descriptor_;   // 0x0000000141E777A8
extern void* VerifyWebCredentialsRequest_reflection_;   // 0x0000000141E777F0
extern Deletable_00000001406A4420* g_0000000141D20990;   // 0x0000000141D20990
extern const int g_000000014165D0F0_5[];   // 0x000000014165D0F0

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x00000001411444F0
void sub_00000001411444F0()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto();
    const FileDescriptor_1406A2350* file = DescriptorPool_1406A2350::generated_pool()->FindFileByName(ProtoName_1406A2350("bgs/low/pb/client/authentication_service.proto"));
#line 70 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\authentication_service.pb.cc"
    GOOGLE_CHECK(file != NULL);
    LogonRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(0);
    GeneratedMessageReflection_1406A2350* pReflection1 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)LogonRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D20998, (const int*)g_00000001416E6B00, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x70);
    void* pDescriptor1 = (void*)file->message_type(1);
    LogonRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection1;
    LogonResult_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor1;
    GeneratedMessageReflection_1406A2350* pReflection3 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)LogonResult_descriptor_, (Message_1406A2350* const&)Message_141D20978::default_instance_, (const int*)g_00000001416E6870, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x80);
    void* pDescriptor3 = (void*)file->message_type(2);
    LogonResult_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection3;
    LogonUpdateRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor3;
    GeneratedMessageReflection_1406A2350* pReflection5 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)LogonUpdateRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D20988, (const int*)g_000000014165D0F0, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor5 = (void*)file->message_type(3);
    LogonUpdateRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection5;
    LogonQueueUpdateRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor5;
    GeneratedMessageReflection_1406A2350* pReflection7 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)LogonQueueUpdateRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D20980, (const int*)g_0000000141664DF8, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor7 = (void*)file->message_type(4);
    LogonQueueUpdateRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection7;
    ServerStateChangeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor7;
    GeneratedMessageReflection_1406A2350* pReflection9 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ServerStateChangeRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D209A0, (const int*)g_0000000141661E38, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x28);
    void* pDescriptor9 = (void*)file->message_type(5);
    ServerStateChangeRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection9;
    VersionInfo_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor9;
    GeneratedMessageReflection_1406A2350* pReflection11 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)VersionInfo_descriptor_, (Message_1406A2350* const&)VersionInfo_default_instance_, (const int*)g_00000001416E6D00, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor11 = (void*)file->message_type(6);
    VersionInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection11;
    VersionInfoNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor11;
    GeneratedMessageReflection_1406A2350* pReflection13 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)VersionInfoNotification_descriptor_, (Message_1406A2350* const&)Message_141D209B0::default_instance_, (const int*)g_000000014165D0F0_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor13 = (void*)file->message_type(7);
    VersionInfoNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection13;
    GenerateWebCredentialsRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor13;
    GeneratedMessageReflection_1406A2350* pReflection15 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GenerateWebCredentialsRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D209C0, (const int*)g_000000014165D0F0_3, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor15 = (void*)file->message_type(8);
    GenerateWebCredentialsRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection15;
    GenerateWebCredentialsResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor15;
    GeneratedMessageReflection_1406A2350* pReflection17 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GenerateWebCredentialsResponse_descriptor_, (Message_1406A2350* const&)g_0000000141D209B8, (const int*)g_000000014165D0F0_4, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor17 = (void*)file->message_type(9);
    GenerateWebCredentialsResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection17;
    VerifyWebCredentialsRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor17;
    VerifyWebCredentialsRequest_reflection_ = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)VerifyWebCredentialsRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D20990, (const int*)g_000000014165D0F0_5, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
}
