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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();   // 0x00000001411321F0
// the messages' descriptors, reflections, default instances and field offsets
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* CreateSessionRequest_descriptor_;   // 0x0000000141E775E0
struct Message;
struct Message_141D208B8
{
    static Message* default_instance_;   // 0x0000000141D208B8
};
extern const int g_00000001416E4210[];   // 0x00000001416E4210
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* CreateSessionRequest_reflection_;   // 0x0000000141E77638
extern const ::google::protobuf::Descriptor* CreateSessionResponse_descriptor_;   // 0x0000000141E77670
struct Message_141131E10;
extern Message_141131E10* g_0000000141D208A0;   // 0x0000000141D208A0
extern const int g_000000014165D550[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* CreateSessionResponse_reflection_;   // 0x0000000141E77608
extern const ::google::protobuf::Descriptor* UpdateSessionRequest_descriptor_;   // 0x0000000141E775F0
struct Message_141D208A8
{
    static Message* default_instance_;   // 0x0000000141D208A8
};
extern int g_000000014165C690[];   // 0x000000014165C690
extern const ::google::protobuf::internal::GeneratedMessageReflection* UpdateSessionRequest_reflection_;   // 0x0000000141E775C8
extern const ::google::protobuf::Descriptor* DestroySessionRequest_descriptor_;   // 0x0000000141E77558
struct Message_141D208D8
{
    static Message* default_instance_;   // 0x0000000141D208D8
};
extern const int g_000000014165D550_2[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* DestroySessionRequest_reflection_;   // 0x0000000141E775F8
extern const ::google::protobuf::Descriptor* GetSessionStateByBenefactorRequest_descriptor_;   // 0x0000000141E77618
struct Message_141D208B0
{
    static Message* default_instance_;   // 0x0000000141D208B0
};
extern const int g_0000000141683010[];   // 0x0000000141683010
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSessionStateByBenefactorRequest_reflection_;   // 0x0000000141E77550
extern const ::google::protobuf::Descriptor* GetSessionStateByBenefactorResponse_descriptor_;   // 0x0000000141E77678
struct Default_141136E20;
struct Message_141D208E0
{
    static Default_141136E20* default_instance_;   // 0x0000000141D208E0
};
extern const int g_0000000141682508[];   // 0x0000000141682508
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSessionStateByBenefactorResponse_reflection_;   // 0x0000000141E77548
extern const ::google::protobuf::Descriptor* MarkSessionsAliveRequest_descriptor_;   // 0x0000000141E77598
extern Message_141131E10* g_0000000141D208C8;   // 0x0000000141D208C8
extern int g_000000014165D0F0[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* MarkSessionsAliveRequest_reflection_;   // 0x0000000141E77660
extern const ::google::protobuf::Descriptor* MarkSessionsAliveResponse_descriptor_;   // 0x0000000141E775A8
extern Message_141131E10* g_0000000141D208F8;   // 0x0000000141D208F8
extern const int g_000000014165D0F0_2[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* MarkSessionsAliveResponse_reflection_;   // 0x0000000141E775C0
extern const ::google::protobuf::Descriptor* GetSessionStateRequest_descriptor_;   // 0x0000000141E77538
struct Message_141D208E8
{
    static Message* default_instance_;   // 0x0000000141D208E8
};
extern const int g_000000014165D550_3[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSessionStateRequest_reflection_;   // 0x0000000141E77540
extern const ::google::protobuf::Descriptor* GetSessionStateResponse_descriptor_;   // 0x0000000141E775B0
struct Message_141D20880
{
    static void* default_instance_;   // 0x0000000141D20880
};
extern const int g_000000014165D550_4[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSessionStateResponse_reflection_;   // 0x0000000141E775D0
extern const ::google::protobuf::Descriptor* GetSignedSessionStateRequest_descriptor_;   // 0x0000000141E77658
struct Message_141D208F0
{
    static Message* default_instance_;   // 0x0000000141D208F0
};
extern const int g_000000014165D0F0_3[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSignedSessionStateRequest_reflection_;   // 0x0000000141E775B8
extern const ::google::protobuf::Descriptor* GetSignedSessionStateResponse_descriptor_;   // 0x0000000141E77568
extern Message_141131E10* g_0000000141D20910;   // 0x0000000141D20910
extern const int g_000000014165D0F0_4[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSignedSessionStateResponse_reflection_;   // 0x0000000141E77690
extern const ::google::protobuf::Descriptor* RefreshSessionKeyRequest_descriptor_;   // 0x0000000141E77620
extern Message_141131E10* RefreshSessionKeyRequest_default_instance_;   // 0x0000000141D20900
extern const int g_000000014165D550_5[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* RefreshSessionKeyRequest_reflection_;   // 0x0000000141E77588
extern const ::google::protobuf::Descriptor* RefreshSessionKeyResponse_descriptor_;   // 0x0000000141E77688
extern Message_141131E10* g_0000000141D208D0;   // 0x0000000141D208D0
extern const int g_000000014165D0F0_5[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* RefreshSessionKeyResponse_reflection_;   // 0x0000000141E77580
extern const ::google::protobuf::Descriptor* GetGameSessionInfoRequest_descriptor_;   // 0x0000000141E77590
struct Message_141D20890
{
    static Message* default_instance_;   // 0x0000000141D20890
};
extern const int g_000000014165D0F0_6[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetGameSessionInfoRequest_reflection_;   // 0x0000000141E77698
extern const ::google::protobuf::Descriptor* GetGameSessionInfoResponse_descriptor_;   // 0x0000000141E77610
struct Message_141D20908
{
    static Message* default_instance_;   // 0x0000000141D20908
};
extern const int g_000000014165D0F0_7[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetGameSessionInfoResponse_reflection_;   // 0x0000000141E775D8
extern const ::google::protobuf::Descriptor* SessionCreatedNotification_descriptor_;   // 0x0000000141E775A0
struct Message_141D20920
{
    static Message* default_instance_;   // 0x0000000141D20920
};
extern const int g_00000001416E4A90[];   // 0x00000001416E4A90
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionCreatedNotification_reflection_;   // 0x0000000141E77630
extern const ::google::protobuf::Descriptor* SessionDestroyedNotification_descriptor_;   // 0x0000000141E77650
struct Message_141D20928
{
    static Message* default_instance_;   // 0x0000000141D20928
};
extern const int g_00000001416E4200[];   // 0x00000001416E4200
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionDestroyedNotification_reflection_;   // 0x0000000141E77578
extern const ::google::protobuf::Descriptor* SessionUpdatedNotification_descriptor_;   // 0x0000000141E77680
struct Message_141D20888
{
    static Message* default_instance_;   // 0x0000000141D20888
};
extern const int g_0000000141683010_2[];   // 0x0000000141683010
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionUpdatedNotification_reflection_;   // 0x0000000141E77560
extern const ::google::protobuf::Descriptor* SessionGameTimeWarningNotification_descriptor_;   // 0x0000000141E77628
struct Message_141D20898
{
    static Message* default_instance_;   // 0x0000000141D20898
};
extern const int g_0000000141660FB8[];   // 0x0000000141660FB8
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionGameTimeWarningNotification_reflection_;   // 0x0000000141E77600
extern const ::google::protobuf::Descriptor* SessionQueueUpdatedNotification_descriptor_;   // 0x0000000141E77648
struct Message_141D20918
{
    static Message* default_instance_;   // 0x0000000141D20918
};
extern const int g_000000014166B5A0[];   // 0x000000014166B5A0
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionQueueUpdatedNotification_reflection_;   // 0x0000000141E77640
extern const ::google::protobuf::Descriptor* SessionQueueEndNotification_descriptor_;   // 0x0000000141E77570
extern void* SessionQueueEndNotification_reflection_;   // 0x0000000141E77668
struct Message_141D208C0
{
    static Message* default_instance_;   // 0x0000000141D208C0
};
extern const int g_000000014165C690_2[];   // 0x000000014165C690

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x0000000141130700
void sub_0000000141130700()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
    const FileDescriptor_1406A2350* file = DescriptorPool_1406A2350::generated_pool()->FindFileByName(ProtoName_1406A2350("bgs/low/pb/client/session_service.proto"));
#line 106 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\session_service.pb.cc"
    GOOGLE_CHECK(file != NULL);
    CreateSessionRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(0);
    GeneratedMessageReflection_1406A2350* pReflection1 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)CreateSessionRequest_descriptor_, (Message_1406A2350* const&)Message_141D208B8::default_instance_, (const int*)g_00000001416E4210, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x60);
    void* pDescriptor1 = (void*)file->message_type(1);
    CreateSessionRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection1;
    CreateSessionResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor1;
    GeneratedMessageReflection_1406A2350* pReflection3 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)CreateSessionResponse_descriptor_, (Message_1406A2350* const&)g_0000000141D208A0, (const int*)g_000000014165D550, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x28);
    void* pDescriptor3 = (void*)file->message_type(2);
    CreateSessionResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection3;
    UpdateSessionRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor3;
    GeneratedMessageReflection_1406A2350* pReflection5 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)UpdateSessionRequest_descriptor_, (Message_1406A2350* const&)Message_141D208A8::default_instance_, (const int*)g_000000014165C690, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor5 = (void*)file->message_type(3);
    UpdateSessionRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection5;
    DestroySessionRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor5;
    GeneratedMessageReflection_1406A2350* pReflection7 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)DestroySessionRequest_descriptor_, (Message_1406A2350* const&)Message_141D208D8::default_instance_, (const int*)g_000000014165D550_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x28);
    void* pDescriptor7 = (void*)file->message_type(4);
    DestroySessionRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection7;
    GetSessionStateByBenefactorRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor7;
    GeneratedMessageReflection_1406A2350* pReflection9 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetSessionStateByBenefactorRequest_descriptor_, (Message_1406A2350* const&)Message_141D208B0::default_instance_, (const int*)g_0000000141683010, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor9 = (void*)file->message_type(5);
    GetSessionStateByBenefactorRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection9;
    GetSessionStateByBenefactorResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor9;
    GeneratedMessageReflection_1406A2350* pReflection11 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetSessionStateByBenefactorResponse_descriptor_, (Message_1406A2350* const&)Message_141D208E0::default_instance_, (const int*)g_0000000141682508, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x40);
    void* pDescriptor11 = (void*)file->message_type(6);
    GetSessionStateByBenefactorResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection11;
    MarkSessionsAliveRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor11;
    GeneratedMessageReflection_1406A2350* pReflection13 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)MarkSessionsAliveRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D208C8, (const int*)g_000000014165D0F0, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor13 = (void*)file->message_type(7);
    MarkSessionsAliveRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection13;
    MarkSessionsAliveResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor13;
    GeneratedMessageReflection_1406A2350* pReflection15 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)MarkSessionsAliveResponse_descriptor_, (Message_1406A2350* const&)g_0000000141D208F8, (const int*)g_000000014165D0F0_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor15 = (void*)file->message_type(8);
    MarkSessionsAliveResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection15;
    GetSessionStateRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor15;
    GeneratedMessageReflection_1406A2350* pReflection17 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetSessionStateRequest_descriptor_, (Message_1406A2350* const&)Message_141D208E8::default_instance_, (const int*)g_000000014165D550_3, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x28);
    void* pDescriptor17 = (void*)file->message_type(9);
    GetSessionStateRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection17;
    GetSessionStateResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor17;
    GeneratedMessageReflection_1406A2350* pReflection19 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetSessionStateResponse_descriptor_, (Message_1406A2350* const&)Message_141D20880::default_instance_, (const int*)g_000000014165D550_4, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x28);
    void* pDescriptor19 = (void*)file->message_type(10);
    GetSessionStateResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection19;
    GetSignedSessionStateRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor19;
    GeneratedMessageReflection_1406A2350* pReflection21 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetSignedSessionStateRequest_descriptor_, (Message_1406A2350* const&)Message_141D208F0::default_instance_, (const int*)g_000000014165D0F0_3, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor21 = (void*)file->message_type(11);
    GetSignedSessionStateRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection21;
    GetSignedSessionStateResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor21;
    GeneratedMessageReflection_1406A2350* pReflection23 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetSignedSessionStateResponse_descriptor_, (Message_1406A2350* const&)g_0000000141D20910, (const int*)g_000000014165D0F0_4, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor23 = (void*)file->message_type(12);
    GetSignedSessionStateResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection23;
    RefreshSessionKeyRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor23;
    GeneratedMessageReflection_1406A2350* pReflection25 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)RefreshSessionKeyRequest_descriptor_, (Message_1406A2350* const&)RefreshSessionKeyRequest_default_instance_, (const int*)g_000000014165D550_5, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x28);
    void* pDescriptor25 = (void*)file->message_type(13);
    RefreshSessionKeyRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection25;
    RefreshSessionKeyResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor25;
    GeneratedMessageReflection_1406A2350* pReflection27 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)RefreshSessionKeyResponse_descriptor_, (Message_1406A2350* const&)g_0000000141D208D0, (const int*)g_000000014165D0F0_5, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor27 = (void*)file->message_type(14);
    RefreshSessionKeyResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection27;
    GetGameSessionInfoRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor27;
    GeneratedMessageReflection_1406A2350* pReflection29 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetGameSessionInfoRequest_descriptor_, (Message_1406A2350* const&)Message_141D20890::default_instance_, (const int*)g_000000014165D0F0_6, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor29 = (void*)file->message_type(15);
    GetGameSessionInfoRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection29;
    GetGameSessionInfoResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor29;
    GeneratedMessageReflection_1406A2350* pReflection31 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetGameSessionInfoResponse_descriptor_, (Message_1406A2350* const&)Message_141D20908::default_instance_, (const int*)g_000000014165D0F0_7, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor31 = (void*)file->message_type(16);
    GetGameSessionInfoResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection31;
    SessionCreatedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor31;
    GeneratedMessageReflection_1406A2350* pReflection33 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SessionCreatedNotification_descriptor_, (Message_1406A2350* const&)Message_141D20920::default_instance_, (const int*)g_00000001416E4A90, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x40);
    void* pDescriptor33 = (void*)file->message_type(17);
    SessionCreatedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection33;
    SessionDestroyedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor33;
    GeneratedMessageReflection_1406A2350* pReflection35 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SessionDestroyedNotification_descriptor_, (Message_1406A2350* const&)Message_141D20928::default_instance_, (const int*)g_00000001416E4200, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor35 = (void*)file->message_type(18);
    SessionDestroyedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection35;
    SessionUpdatedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor35;
    GeneratedMessageReflection_1406A2350* pReflection37 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SessionUpdatedNotification_descriptor_, (Message_1406A2350* const&)Message_141D20888::default_instance_, (const int*)g_0000000141683010_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor37 = (void*)file->message_type(19);
    SessionUpdatedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection37;
    SessionGameTimeWarningNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor37;
    GeneratedMessageReflection_1406A2350* pReflection39 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SessionGameTimeWarningNotification_descriptor_, (Message_1406A2350* const&)Message_141D20898::default_instance_, (const int*)g_0000000141660FB8, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor39 = (void*)file->message_type(20);
    SessionGameTimeWarningNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection39;
    SessionQueueUpdatedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor39;
    GeneratedMessageReflection_1406A2350* pReflection41 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SessionQueueUpdatedNotification_descriptor_, (Message_1406A2350* const&)Message_141D20918::default_instance_, (const int*)g_000000014166B5A0, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x40);
    void* pDescriptor41 = (void*)file->message_type(21);
    SessionQueueUpdatedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection41;
    SessionQueueEndNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor41;
    SessionQueueEndNotification_reflection_ = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SessionQueueEndNotification_descriptor_, (Message_1406A2350* const&)Message_141D208C0::default_instance_, (const int*)g_000000014165C690_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
}
