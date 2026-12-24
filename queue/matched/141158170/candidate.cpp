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
        (reinterpret_cast<String_1400357E0*>(&message_))->append(szText, N - 1);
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
    static const DescriptorPool_1406A2350* generated_pool();
    const FileDescriptor_1406A2350* FindFileByName(const ProtoName_1406A2350& tName) const;   // 0x0000000140A06C70
};
void sub_0000000140A06AA0();   // 0x0000000140A06AA0
static const DescriptorPool_1406A2350* g_0000000141E36940;   // 0x0000000141E36940

// non-original: gives the pool pointer a writer, as the original file has
void SetPool_141158170(const DescriptorPool_1406A2350* p) { g_0000000141E36940 = p; }
__forceinline const DescriptorPool_1406A2350* DescriptorPool_1406A2350::generated_pool()
{
    sub_0000000140A06AA0();
    return g_0000000141E36940;
}
// MessageFactory::generated_factory()
void* sub_00000001409F0070();   // 0x00000001409F0070

struct Message_1406A2350;
extern void* g_000000014167EDC8[];   // 0x000000014167EDC8


void* sub_0000000140B56FD0(unsigned long long nSize);   // 0x0000000140B56FD0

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
                                         int object_size)
    {
        void* factory = sub_00000001409F0070();
        sub_0000000140A06AA0();
        descriptor_ = descriptor;
        default_instance_ = default_instance;
        const DescriptorPool_1406A2350* p = g_0000000141E36940;
        pVtbl = g_000000014167EDC8;
        offsets_ = offsets;
        has_bits_offset_ = has_bits_offset;
        unknown_fields_offset_ = unknown_fields_offset;
        extensions_offset_ = extensions_offset;
        object_size_ = object_size;
        descriptor_pool_ = p == nullptr ? DescriptorPool_1406A2350::generated_pool() : p;
        message_factory_ = factory;
    }
    __forceinline static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// MessageFactory::generated_factory
inline void* generated_factory() { return sub_00000001409F0070(); }

// The same class where the original build stopped inlining its constructor and operator new.
struct Reflection_1409F7C00
{
    char aData[0x50];

    Reflection_1409F7C00(const Descriptor_1406A2350* descriptor, Message_1406A2350* default_instance, const int* offsets, int has_bits_offset,
                         int unknown_fields_offset, int extensions_offset, const DescriptorPool_1406A2350* pool, void* factory, int object_size);   // 0x00000001409F7C00

    static void* operator new(unsigned long long nSize) noexcept { return sub_0000000140B56FD0(nSize); }
    static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
};

// protobuf_AddDesc of the file.
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_service_2eproto();   // 0x000000014115AAD0
// the messages' descriptors, reflections, default instances and field offsets
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* CreateChannelRequest_descriptor_;   // 0x0000000141E77AB0
struct Message_141D20B00
{
    static void* default_instance_;   // 0x0000000141D20B00
};
extern const int g_000000014165D550[];   // 0x000000014165D550
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* CreateChannelRequest_reflection_;   // 0x0000000141E77B10
extern const ::google::protobuf::Descriptor* DissolveChannelRequest_descriptor_;   // 0x0000000141E77AD8
struct Message;
struct Message_141D20B88
{
    static Message* default_instance_;   // 0x0000000141D20B88
};
extern const int g_000000014165D550_2[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* DissolveChannelRequest_reflection_;   // 0x0000000141E779F0
extern const ::google::protobuf::Descriptor* GetChannelRequest_descriptor_;   // 0x0000000141E77A20
struct GetChannelRequest;
struct Message_141D20AC8
{
    static GetChannelRequest* default_instance_;   // 0x0000000141D20AC8
};
extern const int g_00000001416ED178[];   // 0x00000001416ED178
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetChannelRequest_reflection_;   // 0x0000000141E77A78
extern const ::google::protobuf::Descriptor* GetChannelResponse_descriptor_;   // 0x0000000141E779D0
struct GetChannelResponse;
struct Message_141D20B58
{
    static GetChannelResponse* default_instance_;   // 0x0000000141D20B58
};
extern int g_000000014165D0F0[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetChannelResponse_reflection_;   // 0x0000000141E779A0
extern const ::google::protobuf::Descriptor* GetPublicChannelTypesRequest_descriptor_;   // 0x0000000141E77A98
struct Message_141D20AD8
{
    static Message* default_instance_;   // 0x0000000141D20AD8
};
extern int g_000000014165C690[];   // 0x000000014165C690
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetPublicChannelTypesRequest_reflection_;   // 0x0000000141E77B80
extern const ::google::protobuf::Descriptor* GetPublicChannelTypesResponse_descriptor_;   // 0x0000000141E77970
struct Message_14115A430;
extern Message_14115A430* g_0000000141D20B18;   // 0x0000000141D20B18
extern const int g_00000001416E1460[];   // 0x00000001416E1460
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetPublicChannelTypesResponse_reflection_;   // 0x0000000141E77B00
extern const ::google::protobuf::Descriptor* FindChannelRequest_descriptor_;   // 0x0000000141E779B8
struct Message_141D20B20
{
    static Message* default_instance_;   // 0x0000000141D20B20
};
extern const int g_000000014165D550_3[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* FindChannelRequest_reflection_;   // 0x0000000141E77A50
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141E77B78
struct Message_141D20B50
{
    static Message* default_instance_;   // 0x0000000141D20B50
};
extern const int g_000000014165D550_4[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeRequest_reflection_;   // 0x0000000141E77B88
extern const ::google::protobuf::Descriptor* SubscribeResponse_descriptor_;   // 0x0000000141E779E8
struct Message_141D20A98
{
    static Message* default_instance_;   // 0x0000000141D20A98
};
extern const int g_000000014165D0F0_2[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeResponse_reflection_;   // 0x0000000141E77998
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141E77978
struct Message_141D20AD0
{
    static Message* default_instance_;   // 0x0000000141D20AD0
};
extern const int g_000000014165D550_5[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsubscribeRequest_reflection_;   // 0x0000000141E77AD0
extern const ::google::protobuf::Descriptor* SetAttributeRequest_descriptor_;   // 0x0000000141E77980
struct Message1411E5FD0;
struct Message_141D20AF0
{
    static Message1411E5FD0* default_instance_;   // 0x0000000141D20AF0
};
extern const int g_000000014165C690_2[];   // 0x000000014165C690
extern const ::google::protobuf::internal::GeneratedMessageReflection* SetAttributeRequest_reflection_;   // 0x0000000141E77A40
extern const ::google::protobuf::Descriptor* SetPrivacyLevelRequest_descriptor_;   // 0x0000000141E77B30
struct Message_141D20B80
{
    static Message* default_instance_;   // 0x0000000141D20B80
};
extern const int g_000000014165C690_3[];   // 0x000000014165C690
extern const ::google::protobuf::internal::GeneratedMessageReflection* SetPrivacyLevelRequest_reflection_;   // 0x0000000141E77B18
extern const ::google::protobuf::Descriptor* SendMessageRequest_descriptor_;   // 0x0000000141E77B20
struct Owner_1411635F0;
struct Message_141D20B48
{
    static Owner_1411635F0* default_instance_;   // 0x0000000141D20B48
};
extern const int g_000000014165C690_4[];   // 0x000000014165C690
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendMessageRequest_reflection_;   // 0x0000000141E77B28
extern const ::google::protobuf::Descriptor* SetTypingIndicatorRequest_descriptor_;   // 0x0000000141E77A10
struct Message_141D20AF8
{
    static Message* default_instance_;   // 0x0000000141D20AF8
};
extern const int g_000000014165C690_5[];   // 0x000000014165C690
extern const ::google::protobuf::internal::GeneratedMessageReflection* SetTypingIndicatorRequest_reflection_;   // 0x0000000141E77A08
extern const ::google::protobuf::Descriptor* JoinRequest_descriptor_;   // 0x0000000141E77B70
struct Message_141163FE0;
struct Message_141D20B30
{
    static Message_141163FE0* default_instance_;   // 0x0000000141D20B30
};
extern const int g_000000014165C690_6[];   // 0x000000014165C690
extern const ::google::protobuf::internal::GeneratedMessageReflection* JoinRequest_reflection_;   // 0x0000000141E77A18
extern const ::google::protobuf::Descriptor* LeaveRequest_descriptor_;   // 0x0000000141E77A80
struct Message_141164A70;
struct Message_141D20B68
{
    static Message_141164A70* default_instance_;   // 0x0000000141D20B68
};
extern const int g_000000014165D550_6[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* LeaveRequest_reflection_;   // 0x0000000141E77A30
extern const ::google::protobuf::Descriptor* KickRequest_descriptor_;   // 0x0000000141E77AF8
struct Message_141165190;
struct Message_141D20AE8
{
    static Message_141165190* default_instance_;   // 0x0000000141D20AE8
};
extern const int g_000000014165C690_7[];   // 0x000000014165C690
extern const ::google::protobuf::internal::GeneratedMessageReflection* KickRequest_reflection_;   // 0x0000000141E779B0
extern const ::google::protobuf::Descriptor* SetMemberAttributeRequest_descriptor_;   // 0x0000000141E77988
struct Message_141165C20;
struct Message_141D20B28
{
    static Message_141165C20* default_instance_;   // 0x0000000141D20B28
};
extern const int g_000000014165C690_8[];   // 0x000000014165C690
extern const ::google::protobuf::internal::GeneratedMessageReflection* SetMemberAttributeRequest_reflection_;   // 0x0000000141E77B68
extern const ::google::protobuf::Descriptor* AssignRoleRequest_descriptor_;   // 0x0000000141E77AE8
struct Message_141D20B78
{
    static void* default_instance_;   // 0x0000000141D20B78
};
extern const int g_000000014165C690_9[];   // 0x000000014165C690
extern const ::google::protobuf::internal::GeneratedMessageReflection* AssignRoleRequest_reflection_;   // 0x0000000141E77AB8
extern const ::google::protobuf::Descriptor* UnassignRoleRequest_descriptor_;   // 0x0000000141E779D8
struct Message_141D20B08
{
    static void* default_instance_;   // 0x0000000141D20B08
};
extern const int g_000000014165C690_10[];   // 0x000000014165C690
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnassignRoleRequest_reflection_;   // 0x0000000141E77B98
extern const ::google::protobuf::Descriptor* SendInvitationRequest_descriptor_;   // 0x0000000141E77B50
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendInvitationRequest_reflection_;   // 0x0000000141E77A48
struct Message_141167550;
struct Message_141D20B38
{
    static Message_141167550* default_instance_;   // 0x0000000141D20B38
};
extern const int g_000000014165D550_7[];   // 0x000000014165D550
extern const ::google::protobuf::Descriptor* AcceptInvitationRequest_descriptor_;   // 0x0000000141E77A38
extern const ::google::protobuf::internal::GeneratedMessageReflection* AcceptInvitationRequest_reflection_;   // 0x0000000141E77958
struct Message_141168060;
struct Message_141D20B10
{
    static Message_141168060* default_instance_;   // 0x0000000141D20B10
};
extern const int g_000000014165C690_11[];   // 0x000000014165C690
extern const ::google::protobuf::Descriptor* DeclineInvitationRequest_descriptor_;   // 0x0000000141E77A90
extern const ::google::protobuf::internal::GeneratedMessageReflection* DeclineInvitationRequest_reflection_;   // 0x0000000141E779F8
struct Message_141168A00;
struct Message_141D20AE0
{
    static Message_141168A00* default_instance_;   // 0x0000000141D20AE0
};
extern const int g_000000014165C690_12[];   // 0x000000014165C690
extern const ::google::protobuf::Descriptor* RevokeInvitationRequest_descriptor_;   // 0x0000000141E77B38
extern const ::google::protobuf::internal::GeneratedMessageReflection* RevokeInvitationRequest_reflection_;   // 0x0000000141E77950
struct Message_1411691A0;
struct Message_141D20B70
{
    static Message_1411691A0* default_instance_;   // 0x0000000141D20B70
};
extern const int g_000000014165C690_13[];   // 0x000000014165C690
extern const ::google::protobuf::Descriptor* SendSuggestionRequest_descriptor_;   // 0x0000000141E77960
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendSuggestionRequest_reflection_;   // 0x0000000141E77B58
struct Message_141169780;
struct Message_141D20B60
{
    static Message_141169780* default_instance_;   // 0x0000000141D20B60
};
extern const int g_000000014165D550_8[];   // 0x000000014165D550
extern const ::google::protobuf::Descriptor* GetJoinVoiceTokenRequest_descriptor_;   // 0x0000000141E77B08
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetJoinVoiceTokenRequest_reflection_;   // 0x0000000141E779E0
struct Message_14116A0F0;
struct Message_141D20B40
{
    static Message_14116A0F0* default_instance_;   // 0x0000000141D20B40
};
extern const int g_000000014165C690_14[];   // 0x000000014165C690
extern const ::google::protobuf::Descriptor* GetJoinVoiceTokenResponse_descriptor_;   // 0x0000000141E77BA0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetJoinVoiceTokenResponse_reflection_;   // 0x0000000141E77AE0
struct Message_14116ADC0;
struct Message_141D20AB8
{
    static Message_14116ADC0* default_instance_;   // 0x0000000141D20AB8
};
extern const int g_000000014165D550_9[];   // 0x000000014165D550
extern const ::google::protobuf::Descriptor* MemberAddedNotification_descriptor_;   // 0x0000000141E77AC8
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberAddedNotification_reflection_;   // 0x0000000141E77AC0
struct Message_141D20AA0;
struct Message_141D20AA0
{
    static Message_141D20AA0* default_instance_;   // 0x0000000141D20AA0
};
extern int g_000000014165BEB8[];   // 0x000000014165BEB8
extern const ::google::protobuf::Descriptor* MemberRemovedNotification_descriptor_;   // 0x0000000141E77B48
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberRemovedNotification_reflection_;   // 0x0000000141E77A70
struct Message_141D20AB0;
struct Message_141D20AB0
{
    static Message_141D20AB0* default_instance_;   // 0x0000000141D20AB0
};
extern const int g_00000001416ECA40[];   // 0x00000001416ECA40
extern const ::google::protobuf::Descriptor* MemberAttributeChangedNotification_descriptor_;   // 0x0000000141E77B90
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberAttributeChangedNotification_reflection_;   // 0x0000000141E77AF0
struct Message1411F1A90;
struct Message_141D20A70
{
    static Message1411F1A90* default_instance_;   // 0x0000000141D20A70
};
extern const int g_000000014165BEB8_2[];   // 0x000000014165BEB8
extern const ::google::protobuf::Descriptor* MemberRoleChangedNotification_descriptor_;   // 0x0000000141E77A00
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberRoleChangedNotification_reflection_;   // 0x0000000141E77990
struct Message_14116D3A0;
struct Message_141D20A88
{
    static Message_14116D3A0* default_instance_;   // 0x0000000141D20A88
};
extern const int g_000000014165BEB8_3[];   // 0x000000014165BEB8
extern const ::google::protobuf::Descriptor* AttributeChangedNotification_descriptor_;   // 0x0000000141E77940
extern const ::google::protobuf::internal::GeneratedMessageReflection* AttributeChangedNotification_reflection_;   // 0x0000000141E77B60
struct Message1411F2EC0;
struct Message_141D20A78
{
    static Message1411F2EC0* default_instance_;   // 0x0000000141D20A78
};
extern const int g_000000014165BEB8_4[];   // 0x000000014165BEB8
extern const ::google::protobuf::Descriptor* PrivacyLevelChangedNotification_descriptor_;   // 0x0000000141E77AA8
extern const ::google::protobuf::internal::GeneratedMessageReflection* PrivacyLevelChangedNotification_reflection_;   // 0x0000000141E77AA0
struct Message_141D20A80
{
    static void* default_instance_;   // 0x0000000141D20A80
};
extern const int g_000000014165BEB8_5[];   // 0x000000014165BEB8
extern const ::google::protobuf::Descriptor* SendMessageNotification_descriptor_;   // 0x0000000141E77948
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendMessageNotification_reflection_;   // 0x0000000141E779C0
struct Message1411F45D0;
struct Message_141D20A90
{
    static Message1411F45D0* default_instance_;   // 0x0000000141D20A90
};
extern const int g_000000014165BEB8_6[];   // 0x000000014165BEB8
extern const ::google::protobuf::Descriptor* TypingIndicatorNotification_descriptor_;   // 0x0000000141E779A8
extern const ::google::protobuf::internal::GeneratedMessageReflection* TypingIndicatorNotification_reflection_;   // 0x0000000141E77A88
struct Message1411F51E0;
struct Message_141D20A68
{
    static Message1411F51E0* default_instance_;   // 0x0000000141D20A68
};
extern const int g_00000001416EC438[];   // 0x00000001416EC438
extern const ::google::protobuf::Descriptor* InvitationAddedNotification_descriptor_;   // 0x0000000141E77B40
extern const ::google::protobuf::internal::GeneratedMessageReflection* InvitationAddedNotification_reflection_;   // 0x0000000141E779C8
struct Message1411F5C80;
struct Message_141D20A60
{
    static Message1411F5C80* default_instance_;   // 0x0000000141D20A60
};
extern const int g_000000014165BEB8_7[];   // 0x000000014165BEB8
extern const ::google::protobuf::Descriptor* InvitationRemovedNotification_descriptor_;   // 0x0000000141E77A28
extern const ::google::protobuf::internal::GeneratedMessageReflection* InvitationRemovedNotification_reflection_;   // 0x0000000141E77A60
struct Message_141171590;
struct Message_141D20AC0
{
    static Message_141171590* default_instance_;   // 0x0000000141D20AC0
};
extern const int g_000000014165F668[];   // 0x000000014165F668
extern const ::google::protobuf::Descriptor* SuggestionAddedNotification_descriptor_;   // 0x0000000141E77968
extern const ::google::protobuf::internal::GeneratedMessageReflection* SuggestionAddedNotification_reflection_;   // 0x0000000141E77A68
struct Message_1411720B0;
struct Message_141D20AA8
{
    static Message_1411720B0* default_instance_;   // 0x0000000141D20AA8
};
extern const int g_000000014165C690_15[];   // 0x000000014165C690

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x0000000141158170
void sub_0000000141158170()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_service_2eproto();
    const DescriptorPool_1406A2350* pool = DescriptorPool_1406A2350::generated_pool();
    const FileDescriptor_1406A2350* file = pool->FindFileByName(ProtoName_1406A2350("bgs/low/pb/client/api/client/v2/channel_service.proto"));
#line 154 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\channel_service.pb.cc"
    GOOGLE_CHECK(file != NULL);
    CreateChannelRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(0);
    GeneratedMessageReflection_1406A2350* pReflection1 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)CreateChannelRequest_descriptor_, (Message_1406A2350* const&)Message_141D20B00::default_instance_, (const int*)((int*)g_000000014165D550), 0x10, 0x8, -1, 0x28);
    void* pDescriptor1 = (void*)file->message_type(1);
    CreateChannelRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection1;
    DissolveChannelRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor1;
    GeneratedMessageReflection_1406A2350* pReflection3 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)DissolveChannelRequest_descriptor_, (Message_1406A2350* const&)Message_141D20B88::default_instance_, (const int*)g_000000014165D550_2, 0x10, 0x8, -1, 0x28);
    void* pDescriptor3 = (void*)file->message_type(2);
    DissolveChannelRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection3;
    GetChannelRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor3;
    GeneratedMessageReflection_1406A2350* pReflection5 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetChannelRequest_descriptor_, (Message_1406A2350* const&)Message_141D20AC8::default_instance_, (const int*)g_00000001416ED178, 0x10, 0x8, -1, 0x30);
    void* pDescriptor5 = (void*)file->message_type(3);
    GetChannelRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection5;
    GetChannelResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor5;
    GeneratedMessageReflection_1406A2350* pReflection7 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetChannelResponse_descriptor_, (Message_1406A2350* const&)Message_141D20B58::default_instance_, (const int*)g_000000014165D0F0, 0x10, 0x8, -1, 0x20);
    void* pDescriptor7 = (void*)file->message_type(4);
    GetChannelResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection7;
    GetPublicChannelTypesRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor7;
    GeneratedMessageReflection_1406A2350* pReflection9 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetPublicChannelTypesRequest_descriptor_, (Message_1406A2350* const&)Message_141D20AD8::default_instance_, (const int*)g_000000014165C690, 0x10, 0x8, -1, 0x30);
    void* pDescriptor9 = (void*)file->message_type(5);
    GetPublicChannelTypesRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection9;
    GetPublicChannelTypesResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor9;
    GeneratedMessageReflection_1406A2350* pReflection11 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetPublicChannelTypesResponse_descriptor_, (Message_1406A2350* const&)g_0000000141D20B18, (const int*)((int*)g_00000001416E1460), 0x10, 0x8, -1, 0x38);
    void* pDescriptor11 = (void*)file->message_type(6);
    GetPublicChannelTypesResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection11;
    FindChannelRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor11;
    GeneratedMessageReflection_1406A2350* pReflection13 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)FindChannelRequest_descriptor_, (Message_1406A2350* const&)Message_141D20B20::default_instance_, (const int*)g_000000014165D550_3, 0x10, 0x8, -1, 0x28);
    void* pDescriptor13 = (void*)file->message_type(7);
    FindChannelRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection13;
    SubscribeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor13;
    GeneratedMessageReflection_1406A2350* pReflection15 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SubscribeRequest_descriptor_, (Message_1406A2350* const&)Message_141D20B50::default_instance_, (const int*)g_000000014165D550_4, 0x10, 0x8, -1, 0x28);
    void* pDescriptor15 = (void*)file->message_type(8);
    SubscribeRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection15;
    SubscribeResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor15;
    GeneratedMessageReflection_1406A2350* pReflection17 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SubscribeResponse_descriptor_, (Message_1406A2350* const&)Message_141D20A98::default_instance_, (const int*)g_000000014165D0F0_2, 0x10, 0x8, -1, 0x20);
    void* pDescriptor17 = (void*)file->message_type(9);
    SubscribeResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection17;
    UnsubscribeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor17;
    GeneratedMessageReflection_1406A2350* pReflection19 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)UnsubscribeRequest_descriptor_, (Message_1406A2350* const&)Message_141D20AD0::default_instance_, (const int*)g_000000014165D550_5, 0x10, 0x8, -1, 0x28);
    void* pDescriptor19 = (void*)file->message_type(10);
    UnsubscribeRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection19;
    SetAttributeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor19;
    GeneratedMessageReflection_1406A2350* pReflection21 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SetAttributeRequest_descriptor_, (Message_1406A2350* const&)Message_141D20AF0::default_instance_, (const int*)g_000000014165C690_2, 0x10, 0x8, -1, 0x40);
    void* pDescriptor21 = (void*)file->message_type(11);
    SetAttributeRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection21;
    SetPrivacyLevelRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor21;
    GeneratedMessageReflection_1406A2350* pReflection23 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SetPrivacyLevelRequest_descriptor_, (Message_1406A2350* const&)Message_141D20B80::default_instance_, (const int*)g_000000014165C690_3, 0x10, 0x8, -1, 0x30);
    void* pDescriptor23 = (void*)file->message_type(12);
    SetPrivacyLevelRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection23;
    SendMessageRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor23;
    GeneratedMessageReflection_1406A2350* pReflection25 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SendMessageRequest_descriptor_, (Message_1406A2350* const&)Message_141D20B48::default_instance_, (const int*)g_000000014165C690_4, 0x10, 0x8, -1, 0x30);
    void* pDescriptor25 = (void*)file->message_type(13);
    SendMessageRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection25;
    SetTypingIndicatorRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor25;
    GeneratedMessageReflection_1406A2350* pReflection27 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SetTypingIndicatorRequest_descriptor_, (Message_1406A2350* const&)Message_141D20AF8::default_instance_, (const int*)g_000000014165C690_5, 0x10, 0x8, -1, 0x30);
    void* pDescriptor27 = (void*)file->message_type(14);
    SetTypingIndicatorRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection27;
    JoinRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor27;
    GeneratedMessageReflection_1406A2350* pReflection29 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)JoinRequest_descriptor_, (Message_1406A2350* const&)Message_141D20B30::default_instance_, (const int*)g_000000014165C690_6, 0x10, 0x8, -1, 0x30);
    void* pDescriptor29 = (void*)file->message_type(15);
    JoinRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection29;
    LeaveRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor29;
    GeneratedMessageReflection_1406A2350* pReflection31 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)LeaveRequest_descriptor_, (Message_1406A2350* const&)Message_141D20B68::default_instance_, (const int*)g_000000014165D550_6, 0x10, 0x8, -1, 0x28);
    void* pDescriptor31 = (void*)file->message_type(16);
    LeaveRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection31;
    KickRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor31;
    GeneratedMessageReflection_1406A2350* pReflection33 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)KickRequest_descriptor_, (Message_1406A2350* const&)Message_141D20AE8::default_instance_, (const int*)g_000000014165C690_7, 0x10, 0x8, -1, 0x30);
    void* pDescriptor33 = (void*)file->message_type(17);
    KickRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection33;
    SetMemberAttributeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor33;
    GeneratedMessageReflection_1406A2350* pReflection35 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SetMemberAttributeRequest_descriptor_, (Message_1406A2350* const&)Message_141D20B28::default_instance_, (const int*)g_000000014165C690_8, 0x10, 0x8, -1, 0x30);
    void* pDescriptor35 = (void*)file->message_type(18);
    SetMemberAttributeRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection35;
    AssignRoleRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor35;
    GeneratedMessageReflection_1406A2350* pReflection37 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)AssignRoleRequest_descriptor_, (Message_1406A2350* const&)Message_141D20B78::default_instance_, (const int*)g_000000014165C690_9, 0x10, 0x8, -1, 0x30);
    void* pDescriptor37 = (void*)file->message_type(19);
    AssignRoleRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection37;
    UnassignRoleRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor37;
    GeneratedMessageReflection_1406A2350* pReflection39 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)UnassignRoleRequest_descriptor_, (Message_1406A2350* const&)Message_141D20B08::default_instance_, (const int*)g_000000014165C690_10, 0x10, 0x8, -1, 0x30);
    void* pDescriptor39 = (void*)file->message_type(20);
    UnassignRoleRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection39;
    SendInvitationRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor39;
    SendInvitationRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new (GeneratedMessageReflection_1406A2350::operator new(sizeof(GeneratedMessageReflection_1406A2350))) Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)SendInvitationRequest_descriptor_), (Message_1406A2350*)Message_141D20B38::default_instance_, (const int*)g_000000014165D550_7, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x28);
    AcceptInvitationRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(21);
    AcceptInvitationRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)AcceptInvitationRequest_descriptor_), (Message_1406A2350*)Message_141D20B10::default_instance_, (const int*)g_000000014165C690_11, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x30);
    DeclineInvitationRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(22);
    DeclineInvitationRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)DeclineInvitationRequest_descriptor_), (Message_1406A2350*)Message_141D20AE0::default_instance_, (const int*)g_000000014165C690_12, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x30);
    RevokeInvitationRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(23);
    RevokeInvitationRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)RevokeInvitationRequest_descriptor_), (Message_1406A2350*)Message_141D20B70::default_instance_, (const int*)g_000000014165C690_13, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x30);
    SendSuggestionRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(24);
    SendSuggestionRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)SendSuggestionRequest_descriptor_), (Message_1406A2350*)Message_141D20B60::default_instance_, (const int*)g_000000014165D550_8, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x28);
    GetJoinVoiceTokenRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(25);
    GetJoinVoiceTokenRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)GetJoinVoiceTokenRequest_descriptor_), (Message_1406A2350*)Message_141D20B40::default_instance_, (const int*)g_000000014165C690_14, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x30);
    GetJoinVoiceTokenResponse_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(26);
    GetJoinVoiceTokenResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)GetJoinVoiceTokenResponse_descriptor_), (Message_1406A2350*)Message_141D20AB8::default_instance_, (const int*)g_000000014165D550_9, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x28);
    MemberAddedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(27);
    MemberAddedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)MemberAddedNotification_descriptor_), (Message_1406A2350*)Message_141D20AA0::default_instance_, (const int*)g_000000014165BEB8, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x38);
    MemberRemovedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(28);
    MemberRemovedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)MemberRemovedNotification_descriptor_), (Message_1406A2350*)Message_141D20AB0::default_instance_, (const int*)g_00000001416ECA40, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x48);
    MemberAttributeChangedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(29);
    MemberAttributeChangedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)MemberAttributeChangedNotification_descriptor_), (Message_1406A2350*)Message_141D20A70::default_instance_, (const int*)g_000000014165BEB8_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x38);
    MemberRoleChangedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(30);
    MemberRoleChangedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)MemberRoleChangedNotification_descriptor_), (Message_1406A2350*)Message_141D20A88::default_instance_, (const int*)g_000000014165BEB8_3, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x48);
    AttributeChangedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(31);
    AttributeChangedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)AttributeChangedNotification_descriptor_), (Message_1406A2350*)Message_141D20A78::default_instance_, (const int*)g_000000014165BEB8_4, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x48);
    PrivacyLevelChangedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(32);
    PrivacyLevelChangedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)PrivacyLevelChangedNotification_descriptor_), (Message_1406A2350*)Message_141D20A80::default_instance_, (const int*)g_000000014165BEB8_5, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x38);
    SendMessageNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(33);
    SendMessageNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)SendMessageNotification_descriptor_), (Message_1406A2350*)Message_141D20A90::default_instance_, (const int*)g_000000014165BEB8_6, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x38);
    TypingIndicatorNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(34);
    TypingIndicatorNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)TypingIndicatorNotification_descriptor_), (Message_1406A2350*)Message_141D20A68::default_instance_, (const int*)g_00000001416EC438, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x48);
    InvitationAddedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(35);
    InvitationAddedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)InvitationAddedNotification_descriptor_), (Message_1406A2350*)Message_141D20A60::default_instance_, (const int*)g_000000014165BEB8_7, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x38);
    InvitationRemovedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(36);
    InvitationRemovedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)InvitationRemovedNotification_descriptor_), (Message_1406A2350*)Message_141D20AC0::default_instance_, (const int*)((int*)g_000000014165F668), 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x40);
    SuggestionAddedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(37);
    SuggestionAddedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)SuggestionAddedNotification_descriptor_), (Message_1406A2350*)Message_141D20AA8::default_instance_, (const int*)g_000000014165C690_15, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x30);
}
