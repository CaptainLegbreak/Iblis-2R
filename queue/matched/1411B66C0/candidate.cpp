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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();   // 0x00000001411B7E50
// the messages' descriptors, reflections, default instances and field offsets
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141E781F8
struct Message_1411B7AF0;
extern Message_1411B7AF0* g_0000000141D20E38;   // 0x0000000141D20E38
extern const int g_000000014164EBE0[];   // 0x000000014164EBE0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeRequest_reflection_;   // 0x0000000141E78200
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141E78108
extern Message_1411B7AF0* g_0000000141D20E70;   // 0x0000000141D20E70
extern const int g_000000014164EBE0_2[];   // 0x000000014164EBE0
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsubscribeRequest_reflection_;   // 0x0000000141E78190
extern const ::google::protobuf::Descriptor* GetSentInvitationsRequest_descriptor_;   // 0x0000000141E781A0
extern Message_1411B7AF0* g_0000000141D20E20;   // 0x0000000141D20E20
extern int g_000000014165D0F0[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSentInvitationsRequest_reflection_;   // 0x0000000141E78180
extern const ::google::protobuf::Descriptor* GetSentInvitationsResponse_descriptor_;   // 0x0000000141E781B8
extern Message_1411B7AF0* g_0000000141D20E10;   // 0x0000000141D20E10
extern const int g_00000001416E1460[];   // 0x00000001416E1460
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSentInvitationsResponse_reflection_;   // 0x0000000141E78120
extern const ::google::protobuf::Descriptor* GetReceivedInvitationsRequest_descriptor_;   // 0x0000000141E78158
extern Message_1411B7AF0* g_0000000141D20E40;   // 0x0000000141D20E40
extern const int g_000000014165D0F0_2[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetReceivedInvitationsRequest_reflection_;   // 0x0000000141E781F0
extern const ::google::protobuf::Descriptor* GetReceivedInvitationsResponse_descriptor_;   // 0x0000000141E78198
extern Message_1411B7AF0* g_0000000141D20E28;   // 0x0000000141D20E28
extern const int g_00000001416E1460_2[];   // 0x00000001416E1460
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetReceivedInvitationsResponse_reflection_;   // 0x0000000141E781E0
extern const ::google::protobuf::Descriptor* GetFriendsRequest_descriptor_;   // 0x0000000141E78110
struct Message_1411BA300;
extern Message_1411BA300* GetFriendsRequest_default_instance_;   // 0x0000000141D20E78
extern const int g_000000014165D550[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetFriendsRequest_reflection_;   // 0x0000000141E78208
extern const ::google::protobuf::Descriptor* GetFriendsResponse_descriptor_;   // 0x0000000141E78118
extern Message_1411B7AF0* g_0000000141D20E80;   // 0x0000000141D20E80
extern const int g_00000001416E1460_3[];   // 0x00000001416E1460
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetFriendsResponse_reflection_;   // 0x0000000141E78130
extern const ::google::protobuf::Descriptor* IsFriendRequest_descriptor_;   // 0x0000000141E78148
extern Message_1411B7AF0* g_0000000141D20E58;   // 0x0000000141D20E58
extern const int g_000000014165D0F0_3[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* IsFriendRequest_reflection_;   // 0x0000000141E781E8
extern const ::google::protobuf::Descriptor* IsFriendResponse_descriptor_;   // 0x0000000141E78188
extern Message_1411B7AF0* g_0000000141D20E88;   // 0x0000000141D20E88
extern const int g_000000014165D0F0_4[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* IsFriendResponse_reflection_;   // 0x0000000141E781C0
extern const ::google::protobuf::Descriptor* ViewFriendsRequest_descriptor_;   // 0x0000000141E78228
extern Message_1411B7AF0* g_0000000141D20E90;   // 0x0000000141D20E90
extern const int g_000000014165D550_2[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* ViewFriendsRequest_reflection_;   // 0x0000000141E78210
extern const ::google::protobuf::Descriptor* ViewFriendsResponse_descriptor_;   // 0x0000000141E781B0
extern Message_1411B7AF0* g_0000000141D20E18;   // 0x0000000141D20E18
extern const int g_00000001416E1460_4[];   // 0x00000001416E1460
extern const ::google::protobuf::internal::GeneratedMessageReflection* ViewFriendsResponse_reflection_;   // 0x0000000141E78150
extern const ::google::protobuf::Descriptor* SendInvitationRequest_descriptor_;   // 0x0000000141E781D0
struct Message_1411BBEE0;
struct Message_141D20E08
{
    static Message_1411BBEE0* default_instance_;   // 0x0000000141D20E08
};
extern const int g_000000014165D550_3[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendInvitationRequest_reflection_;   // 0x0000000141E78168
extern const ::google::protobuf::Descriptor* RevokeInvitationRequest_descriptor_;   // 0x0000000141E781C8
extern Message_1411B7AF0* g_0000000141D20E98;   // 0x0000000141D20E98
extern const int g_000000014165D0F0_5[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* RevokeInvitationRequest_reflection_;   // 0x0000000141E780F8
extern const ::google::protobuf::Descriptor* RevokeAllInvitationsRequest_descriptor_;   // 0x0000000141E781D8
extern Message_1411B7AF0* g_0000000141D20E30;   // 0x0000000141D20E30
extern const int g_000000014164EBE0_3[];   // 0x000000014164EBE0
extern const ::google::protobuf::internal::GeneratedMessageReflection* RevokeAllInvitationsRequest_reflection_;   // 0x0000000141E78128
extern const ::google::protobuf::Descriptor* AcceptInvitationRequest_descriptor_;   // 0x0000000141E78160
extern void* AcceptInvitationRequest_default_instance_;   // 0x0000000141D20E50
extern const int g_000000014165D550_4[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* AcceptInvitationRequest_reflection_;   // 0x0000000141E78100
extern const ::google::protobuf::Descriptor* IgnoreInvitationRequest_descriptor_;   // 0x0000000141E78220
extern Message_1411B7AF0* g_0000000141D20E60;   // 0x0000000141D20E60
extern const int g_000000014165D0F0_6[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* IgnoreInvitationRequest_reflection_;   // 0x0000000141E78178
extern const ::google::protobuf::Descriptor* RemoveFriendRequest_descriptor_;   // 0x0000000141E78138
extern Message_1411B7AF0* g_0000000141D20E68;   // 0x0000000141D20E68
extern const int g_000000014165D0F0_7[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* RemoveFriendRequest_reflection_;   // 0x0000000141E78140
extern const ::google::protobuf::Descriptor* UpdateFriendStateRequest_descriptor_;   // 0x0000000141E78218
extern void* UpdateFriendStateRequest_reflection_;   // 0x0000000141E781A8
struct Message_1411BE460;
struct Message_141D20E48
{
    static Message_1411BE460* default_instance_;   // 0x0000000141D20E48
};
extern const int g_000000014165D550_5[];   // 0x000000014165D550

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x00000001411B66C0
void sub_00000001411B66C0()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
    const FileDescriptor_1406A2350* file = DescriptorPool_1406A2350::generated_pool()->FindFileByName(ProtoName_1406A2350("bgs/low/pb/client/api/client/v2/friends_service.proto"));
#line 98 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\friends_service.pb.cc"
    GOOGLE_CHECK(file != NULL);
    SubscribeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(0);
    GeneratedMessageReflection_1406A2350* pReflection1 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SubscribeRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D20E38, (const int*)g_000000014164EBE0, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x18);
    void* pDescriptor1 = (void*)file->message_type(1);
    SubscribeRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection1;
    UnsubscribeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor1;
    GeneratedMessageReflection_1406A2350* pReflection3 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)UnsubscribeRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D20E70, (const int*)g_000000014164EBE0_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x18);
    void* pDescriptor3 = (void*)file->message_type(2);
    UnsubscribeRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection3;
    GetSentInvitationsRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor3;
    GeneratedMessageReflection_1406A2350* pReflection5 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetSentInvitationsRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D20E20, (const int*)g_000000014165D0F0, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor5 = (void*)file->message_type(3);
    GetSentInvitationsRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection5;
    GetSentInvitationsResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor5;
    GeneratedMessageReflection_1406A2350* pReflection7 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetSentInvitationsResponse_descriptor_, (Message_1406A2350* const&)g_0000000141D20E10, (const int*)g_00000001416E1460, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x38);
    void* pDescriptor7 = (void*)file->message_type(4);
    GetSentInvitationsResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection7;
    GetReceivedInvitationsRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor7;
    GeneratedMessageReflection_1406A2350* pReflection9 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetReceivedInvitationsRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D20E40, (const int*)g_000000014165D0F0_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor9 = (void*)file->message_type(5);
    GetReceivedInvitationsRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection9;
    GetReceivedInvitationsResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor9;
    GeneratedMessageReflection_1406A2350* pReflection11 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetReceivedInvitationsResponse_descriptor_, (Message_1406A2350* const&)g_0000000141D20E28, (const int*)g_00000001416E1460_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x38);
    void* pDescriptor11 = (void*)file->message_type(6);
    GetReceivedInvitationsResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection11;
    GetFriendsRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor11;
    GeneratedMessageReflection_1406A2350* pReflection13 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetFriendsRequest_descriptor_, (Message_1406A2350* const&)GetFriendsRequest_default_instance_, (const int*)g_000000014165D550, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x28);
    void* pDescriptor13 = (void*)file->message_type(7);
    GetFriendsRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection13;
    GetFriendsResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor13;
    GeneratedMessageReflection_1406A2350* pReflection15 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetFriendsResponse_descriptor_, (Message_1406A2350* const&)g_0000000141D20E80, (const int*)g_00000001416E1460_3, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x38);
    void* pDescriptor15 = (void*)file->message_type(8);
    GetFriendsResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection15;
    IsFriendRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor15;
    GeneratedMessageReflection_1406A2350* pReflection17 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)IsFriendRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D20E58, (const int*)g_000000014165D0F0_3, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor17 = (void*)file->message_type(9);
    IsFriendRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection17;
    IsFriendResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor17;
    GeneratedMessageReflection_1406A2350* pReflection19 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)IsFriendResponse_descriptor_, (Message_1406A2350* const&)g_0000000141D20E88, (const int*)g_000000014165D0F0_4, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor19 = (void*)file->message_type(10);
    IsFriendResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection19;
    ViewFriendsRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor19;
    GeneratedMessageReflection_1406A2350* pReflection21 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ViewFriendsRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D20E90, (const int*)g_000000014165D550_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x28);
    void* pDescriptor21 = (void*)file->message_type(11);
    ViewFriendsRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection21;
    ViewFriendsResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor21;
    GeneratedMessageReflection_1406A2350* pReflection23 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ViewFriendsResponse_descriptor_, (Message_1406A2350* const&)g_0000000141D20E18, (const int*)g_00000001416E1460_4, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x38);
    void* pDescriptor23 = (void*)file->message_type(12);
    ViewFriendsResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection23;
    SendInvitationRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor23;
    GeneratedMessageReflection_1406A2350* pReflection25 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SendInvitationRequest_descriptor_, (Message_1406A2350* const&)Message_141D20E08::default_instance_, (const int*)g_000000014165D550_3, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x28);
    void* pDescriptor25 = (void*)file->message_type(13);
    SendInvitationRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection25;
    RevokeInvitationRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor25;
    GeneratedMessageReflection_1406A2350* pReflection27 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)RevokeInvitationRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D20E98, (const int*)g_000000014165D0F0_5, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor27 = (void*)file->message_type(14);
    RevokeInvitationRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection27;
    RevokeAllInvitationsRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor27;
    GeneratedMessageReflection_1406A2350* pReflection29 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)RevokeAllInvitationsRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D20E30, (const int*)g_000000014164EBE0_3, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x18);
    void* pDescriptor29 = (void*)file->message_type(15);
    RevokeAllInvitationsRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection29;
    AcceptInvitationRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor29;
    GeneratedMessageReflection_1406A2350* pReflection31 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)AcceptInvitationRequest_descriptor_, (Message_1406A2350* const&)AcceptInvitationRequest_default_instance_, (const int*)g_000000014165D550_4, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x28);
    void* pDescriptor31 = (void*)file->message_type(16);
    AcceptInvitationRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection31;
    IgnoreInvitationRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor31;
    GeneratedMessageReflection_1406A2350* pReflection33 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)IgnoreInvitationRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D20E60, (const int*)g_000000014165D0F0_6, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor33 = (void*)file->message_type(17);
    IgnoreInvitationRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection33;
    RemoveFriendRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor33;
    GeneratedMessageReflection_1406A2350* pReflection35 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)RemoveFriendRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D20E68, (const int*)g_000000014165D0F0_7, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor35 = (void*)file->message_type(18);
    RemoveFriendRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection35;
    UpdateFriendStateRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor35;
    UpdateFriendStateRequest_reflection_ = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)UpdateFriendStateRequest_descriptor_, (Message_1406A2350* const&)Message_141D20E48::default_instance_, (const int*)g_000000014165D550_5, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x28);
}
