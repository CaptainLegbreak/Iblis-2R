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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();   // 0x000000014123C6C0
// the messages' descriptors, reflections, default instances and field offsets
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141F67468
struct Message_14123C360;
extern Message_14123C360* g_0000000141E10098;   // 0x0000000141E10098
extern const int g_000000014173B81C[];   // 0x000000014173B81C
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeRequest_reflection_;   // 0x0000000141F67470
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141F67378
extern Message_14123C360* g_0000000141E10040;   // 0x0000000141E10040
extern const int g_000000014173B81C_2[];   // 0x000000014173B81C
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsubscribeRequest_reflection_;   // 0x0000000141F67400
extern const ::google::protobuf::Descriptor* GetSentInvitationsRequest_descriptor_;   // 0x0000000141F67410
extern Message_14123C360* g_0000000141E100B8;   // 0x0000000141E100B8
extern int g_0000000141749CD4[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSentInvitationsRequest_reflection_;   // 0x0000000141F673F0
extern const ::google::protobuf::Descriptor* GetSentInvitationsResponse_descriptor_;   // 0x0000000141F67428
extern Message_14123C360* g_0000000141E10068;   // 0x0000000141E10068
extern const int g_00000001417CE7D8[];   // 0x00000001417CE7D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSentInvitationsResponse_reflection_;   // 0x0000000141F67390
extern const ::google::protobuf::Descriptor* GetReceivedInvitationsRequest_descriptor_;   // 0x0000000141F673C8
extern Message_14123C360* g_0000000141E10090;   // 0x0000000141E10090
extern const int g_0000000141749CD4_2[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetReceivedInvitationsRequest_reflection_;   // 0x0000000141F67460
extern const ::google::protobuf::Descriptor* GetReceivedInvitationsResponse_descriptor_;   // 0x0000000141F67408
extern Message_14123C360* g_0000000141E100C0;   // 0x0000000141E100C0
extern const int g_00000001417CE7D8_2[];   // 0x00000001417CE7D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetReceivedInvitationsResponse_reflection_;   // 0x0000000141F67450
extern const ::google::protobuf::Descriptor* GetFriendsRequest_descriptor_;   // 0x0000000141F67380
struct Message_14123EB70;
extern Message_14123EB70* GetFriendsRequest_default_instance_;   // 0x0000000141E10038
extern const int g_000000014174A138[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetFriendsRequest_reflection_;   // 0x0000000141F67478
extern const ::google::protobuf::Descriptor* GetFriendsResponse_descriptor_;   // 0x0000000141F67388
extern Message_14123C360* g_0000000141E10050;   // 0x0000000141E10050
extern const int g_00000001417CE7D8_3[];   // 0x00000001417CE7D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetFriendsResponse_reflection_;   // 0x0000000141F673A0
extern const ::google::protobuf::Descriptor* IsFriendRequest_descriptor_;   // 0x0000000141F673B8
extern Message_14123C360* g_0000000141E10070;   // 0x0000000141E10070
extern const int g_0000000141749CD4_3[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* IsFriendRequest_reflection_;   // 0x0000000141F67458
extern const ::google::protobuf::Descriptor* IsFriendResponse_descriptor_;   // 0x0000000141F673F8
extern Message_14123C360* g_0000000141E10048;   // 0x0000000141E10048
extern const int g_0000000141749CD4_4[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* IsFriendResponse_reflection_;   // 0x0000000141F67430
extern const ::google::protobuf::Descriptor* ViewFriendsRequest_descriptor_;   // 0x0000000141F67498
extern Message_14123C360* g_0000000141E10060;   // 0x0000000141E10060
extern const int g_000000014174A138_2[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* ViewFriendsRequest_reflection_;   // 0x0000000141F67480
extern const ::google::protobuf::Descriptor* ViewFriendsResponse_descriptor_;   // 0x0000000141F67420
extern Message_14123C360* g_0000000141E10078;   // 0x0000000141E10078
extern const int g_00000001417CE7D8_4[];   // 0x00000001417CE7D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ViewFriendsResponse_reflection_;   // 0x0000000141F673C0
extern const ::google::protobuf::Descriptor* SendInvitationRequest_descriptor_;   // 0x0000000141F67440
struct Message_141240880;
struct Message_141E10030
{
    static Message_141240880* default_instance_;   // 0x0000000141E10030
};
extern const int g_000000014174A138_3[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendInvitationRequest_reflection_;   // 0x0000000141F673D8
extern const ::google::protobuf::Descriptor* RevokeInvitationRequest_descriptor_;   // 0x0000000141F67438
extern Message_14123C360* g_0000000141E10058;   // 0x0000000141E10058
extern const int g_0000000141749CD4_5[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* RevokeInvitationRequest_reflection_;   // 0x0000000141F67368
extern const ::google::protobuf::Descriptor* RevokeAllInvitationsRequest_descriptor_;   // 0x0000000141F67448
extern Message_14123C360* g_0000000141E10088;   // 0x0000000141E10088
extern const int g_000000014173B81C_3[];   // 0x000000014173B81C
extern const ::google::protobuf::internal::GeneratedMessageReflection* RevokeAllInvitationsRequest_reflection_;   // 0x0000000141F67398
extern const ::google::protobuf::Descriptor* AcceptInvitationRequest_descriptor_;   // 0x0000000141F673D0
extern void* AcceptInvitationRequest_default_instance_;   // 0x0000000141E100A8
extern const int g_000000014174A138_4[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* AcceptInvitationRequest_reflection_;   // 0x0000000141F67370
extern const ::google::protobuf::Descriptor* IgnoreInvitationRequest_descriptor_;   // 0x0000000141F67490
extern Message_14123C360* g_0000000141E10080;   // 0x0000000141E10080
extern const int g_0000000141749CD4_6[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* IgnoreInvitationRequest_reflection_;   // 0x0000000141F673E8
extern const ::google::protobuf::Descriptor* RemoveFriendRequest_descriptor_;   // 0x0000000141F673A8
extern Message_14123C360* g_0000000141E100B0;   // 0x0000000141E100B0
extern const int g_0000000141749CD4_7[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* RemoveFriendRequest_reflection_;   // 0x0000000141F673B0
extern const ::google::protobuf::Descriptor* UpdateFriendStateRequest_descriptor_;   // 0x0000000141F67488
extern void* UpdateFriendStateRequest_reflection_;   // 0x0000000141F67418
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
    SubscribeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(0);
    GeneratedMessageReflection_140712050* pReflection1 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SubscribeRequest_descriptor_, (Message_140712050* const&)g_0000000141E10098, (const int*)g_000000014173B81C, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x18);
    void* pDescriptor1 = (void*)file->message_type(1);
    SubscribeRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection1;
    UnsubscribeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor1;
    GeneratedMessageReflection_140712050* pReflection3 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)UnsubscribeRequest_descriptor_, (Message_140712050* const&)g_0000000141E10040, (const int*)g_000000014173B81C_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x18);
    void* pDescriptor3 = (void*)file->message_type(2);
    UnsubscribeRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection3;
    GetSentInvitationsRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor3;
    GeneratedMessageReflection_140712050* pReflection5 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetSentInvitationsRequest_descriptor_, (Message_140712050* const&)g_0000000141E100B8, (const int*)g_0000000141749CD4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor5 = (void*)file->message_type(3);
    GetSentInvitationsRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection5;
    GetSentInvitationsResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor5;
    GeneratedMessageReflection_140712050* pReflection7 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetSentInvitationsResponse_descriptor_, (Message_140712050* const&)g_0000000141E10068, (const int*)g_00000001417CE7D8, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x38);
    void* pDescriptor7 = (void*)file->message_type(4);
    GetSentInvitationsResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection7;
    GetReceivedInvitationsRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor7;
    GeneratedMessageReflection_140712050* pReflection9 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetReceivedInvitationsRequest_descriptor_, (Message_140712050* const&)g_0000000141E10090, (const int*)g_0000000141749CD4_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor9 = (void*)file->message_type(5);
    GetReceivedInvitationsRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection9;
    GetReceivedInvitationsResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor9;
    GeneratedMessageReflection_140712050* pReflection11 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetReceivedInvitationsResponse_descriptor_, (Message_140712050* const&)g_0000000141E100C0, (const int*)g_00000001417CE7D8_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x38);
    void* pDescriptor11 = (void*)file->message_type(6);
    GetReceivedInvitationsResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection11;
    GetFriendsRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor11;
    GeneratedMessageReflection_140712050* pReflection13 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetFriendsRequest_descriptor_, (Message_140712050* const&)GetFriendsRequest_default_instance_, (const int*)g_000000014174A138, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor13 = (void*)file->message_type(7);
    GetFriendsRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection13;
    GetFriendsResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor13;
    GeneratedMessageReflection_140712050* pReflection15 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetFriendsResponse_descriptor_, (Message_140712050* const&)g_0000000141E10050, (const int*)g_00000001417CE7D8_3, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x38);
    void* pDescriptor15 = (void*)file->message_type(8);
    GetFriendsResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection15;
    IsFriendRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor15;
    GeneratedMessageReflection_140712050* pReflection17 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)IsFriendRequest_descriptor_, (Message_140712050* const&)g_0000000141E10070, (const int*)g_0000000141749CD4_3, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor17 = (void*)file->message_type(9);
    IsFriendRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection17;
    IsFriendResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor17;
    GeneratedMessageReflection_140712050* pReflection19 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)IsFriendResponse_descriptor_, (Message_140712050* const&)g_0000000141E10048, (const int*)g_0000000141749CD4_4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor19 = (void*)file->message_type(10);
    IsFriendResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection19;
    ViewFriendsRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor19;
    GeneratedMessageReflection_140712050* pReflection21 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)ViewFriendsRequest_descriptor_, (Message_140712050* const&)g_0000000141E10060, (const int*)g_000000014174A138_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor21 = (void*)file->message_type(11);
    ViewFriendsRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection21;
    ViewFriendsResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor21;
    GeneratedMessageReflection_140712050* pReflection23 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)ViewFriendsResponse_descriptor_, (Message_140712050* const&)g_0000000141E10078, (const int*)g_00000001417CE7D8_4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x38);
    void* pDescriptor23 = (void*)file->message_type(12);
    ViewFriendsResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection23;
    SendInvitationRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor23;
    GeneratedMessageReflection_140712050* pReflection25 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SendInvitationRequest_descriptor_, (Message_140712050* const&)Message_141E10030::default_instance_, (const int*)g_000000014174A138_3, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor25 = (void*)file->message_type(13);
    SendInvitationRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection25;
    RevokeInvitationRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor25;
    GeneratedMessageReflection_140712050* pReflection27 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)RevokeInvitationRequest_descriptor_, (Message_140712050* const&)g_0000000141E10058, (const int*)g_0000000141749CD4_5, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor27 = (void*)file->message_type(14);
    RevokeInvitationRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection27;
    RevokeAllInvitationsRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor27;
    GeneratedMessageReflection_140712050* pReflection29 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)RevokeAllInvitationsRequest_descriptor_, (Message_140712050* const&)g_0000000141E10088, (const int*)g_000000014173B81C_3, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x18);
    void* pDescriptor29 = (void*)file->message_type(15);
    RevokeAllInvitationsRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection29;
    AcceptInvitationRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor29;
    GeneratedMessageReflection_140712050* pReflection31 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)AcceptInvitationRequest_descriptor_, (Message_140712050* const&)AcceptInvitationRequest_default_instance_, (const int*)g_000000014174A138_4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor31 = (void*)file->message_type(16);
    AcceptInvitationRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection31;
    IgnoreInvitationRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor31;
    GeneratedMessageReflection_140712050* pReflection33 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)IgnoreInvitationRequest_descriptor_, (Message_140712050* const&)g_0000000141E10080, (const int*)g_0000000141749CD4_6, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor33 = (void*)file->message_type(17);
    IgnoreInvitationRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection33;
    RemoveFriendRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor33;
    GeneratedMessageReflection_140712050* pReflection35 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)RemoveFriendRequest_descriptor_, (Message_140712050* const&)g_0000000141E100B0, (const int*)g_0000000141749CD4_7, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor35 = (void*)file->message_type(18);
    RemoveFriendRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection35;
    UpdateFriendStateRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor35;
    UpdateFriendStateRequest_reflection_ = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)UpdateFriendStateRequest_descriptor_, (Message_140712050* const&)Message_141E100A0::default_instance_, (const int*)g_000000014174A138_5, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
}
