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
        sub_000000014005F130(reinterpret_cast<String_140035890*>(&message_), szText, N - 1);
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
    static const DescriptorPool_140712050* generated_pool();
    const FileDescriptor_140712050* FindFileByName(const ProtoName_140712050& tName) const;   // 0x0000000140A80A00
};
void sub_0000000140A80830();   // 0x0000000140A80830
static const DescriptorPool_140712050* g_0000000141F25BB0;   // 0x0000000141F25BB0

// non-original: gives the pool pointer a writer, as the original file has
void SetPool_1411DC9B0(const DescriptorPool_140712050* p) { g_0000000141F25BB0 = p; }
__forceinline const DescriptorPool_140712050* DescriptorPool_140712050::generated_pool()
{
    sub_0000000140A80830();
    return g_0000000141F25BB0;
}
// MessageFactory::generated_factory()
void* sub_0000000140A69D80();   // 0x0000000140A69D80

struct Message_140712050;
extern void* g_000000014176BFB8[];   // 0x000000014176BFB8


void* sub_0000000140BD1BC0(unsigned long long nSize);   // 0x0000000140BD1BC0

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
                                         int object_size)
    {
        void* factory = sub_0000000140A69D80();
        sub_0000000140A80830();
        descriptor_ = descriptor;
        default_instance_ = default_instance;
        const DescriptorPool_140712050* p = g_0000000141F25BB0;
        pVtbl = g_000000014176BFB8;
        offsets_ = offsets;
        has_bits_offset_ = has_bits_offset;
        unknown_fields_offset_ = unknown_fields_offset;
        extensions_offset_ = extensions_offset;
        object_size_ = object_size;
        descriptor_pool_ = p == nullptr ? DescriptorPool_140712050::generated_pool() : p;
        message_factory_ = factory;
    }
    __forceinline static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// MessageFactory::generated_factory
inline void* generated_factory() { return sub_0000000140A69D80(); }

// The same class where the original build stopped inlining its constructor and operator new.
struct Reflection_140A71910
{
    char aData[0x50];

    Reflection_140A71910(const Descriptor_140712050* descriptor, Message_140712050* default_instance, const int* offsets, int has_bits_offset,
                         int unknown_fields_offset, int extensions_offset, const DescriptorPool_140712050* pool, void* factory, int object_size);   // 0x0000000140A71910

    static void* operator new(unsigned long long nSize) noexcept { return sub_0000000140BD1BC0(nSize); }
    static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
};

// protobuf_AddDesc of the file.
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_service_2eproto();   // 0x00000001411DF310
// the messages' descriptors, reflections, default instances and field offsets
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* CreateChannelRequest_descriptor_;   // 0x0000000141F66D20
struct Message_141E0FCF0
{
    static void* default_instance_;   // 0x0000000141E0FCF0
};
extern const int g_000000014174A138[];   // 0x000000014174A138
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* CreateChannelRequest_reflection_;   // 0x0000000141F66D80
extern const ::google::protobuf::Descriptor* DissolveChannelRequest_descriptor_;   // 0x0000000141F66D48
struct Message;
struct Message_141E0FD68
{
    static Message* default_instance_;   // 0x0000000141E0FD68
};
extern const int g_000000014174A138_2[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* DissolveChannelRequest_reflection_;   // 0x0000000141F66C60
extern const ::google::protobuf::Descriptor* GetChannelRequest_descriptor_;   // 0x0000000141F66C90
struct GetChannelRequest;
struct Message_141E0FD70
{
    static GetChannelRequest* default_instance_;   // 0x0000000141E0FD70
};
extern const int g_00000001417DA800[];   // 0x00000001417DA800
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetChannelRequest_reflection_;   // 0x0000000141F66CE8
extern const ::google::protobuf::Descriptor* GetChannelResponse_descriptor_;   // 0x0000000141F66C40
struct GetChannelResponse;
struct Message_141E0FD20
{
    static GetChannelResponse* default_instance_;   // 0x0000000141E0FD20
};
extern int g_0000000141749CD4[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetChannelResponse_reflection_;   // 0x0000000141F66C10
extern const ::google::protobuf::Descriptor* GetPublicChannelTypesRequest_descriptor_;   // 0x0000000141F66D08
struct Message_141E0FD98
{
    static Message* default_instance_;   // 0x0000000141E0FD98
};
extern int g_0000000141749290[];   // 0x0000000141749290
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetPublicChannelTypesRequest_reflection_;   // 0x0000000141F66DF0
extern const ::google::protobuf::Descriptor* GetPublicChannelTypesResponse_descriptor_;   // 0x0000000141F66BE0
struct Message_1411DEC70;
extern Message_1411DEC70* g_0000000141E0FD30;   // 0x0000000141E0FD30
extern const int g_00000001417CE7D8[];   // 0x00000001417CE7D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetPublicChannelTypesResponse_reflection_;   // 0x0000000141F66D70
extern const ::google::protobuf::Descriptor* FindChannelRequest_descriptor_;   // 0x0000000141F66C28
struct Message_141E0FD48
{
    static Message* default_instance_;   // 0x0000000141E0FD48
};
extern const int g_000000014174A138_3[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* FindChannelRequest_reflection_;   // 0x0000000141F66CC0
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141F66DE8
struct Message_141E0FD08
{
    static Message* default_instance_;   // 0x0000000141E0FD08
};
extern const int g_000000014174A138_4[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeRequest_reflection_;   // 0x0000000141F66DF8
extern const ::google::protobuf::Descriptor* SubscribeResponse_descriptor_;   // 0x0000000141F66C58
struct Message_141E0FCD0
{
    static Message* default_instance_;   // 0x0000000141E0FCD0
};
extern const int g_0000000141749CD4_2[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeResponse_reflection_;   // 0x0000000141F66C08
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141F66BE8
struct Message_141E0FD78
{
    static Message* default_instance_;   // 0x0000000141E0FD78
};
extern const int g_000000014174A138_5[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsubscribeRequest_reflection_;   // 0x0000000141F66D40
extern const ::google::protobuf::Descriptor* SetAttributeRequest_descriptor_;   // 0x0000000141F66BF0
struct Message1411E5FD0;
struct Message_141E0FDB0
{
    static Message1411E5FD0* default_instance_;   // 0x0000000141E0FDB0
};
extern const int g_0000000141749290_2[];   // 0x0000000141749290
extern const ::google::protobuf::internal::GeneratedMessageReflection* SetAttributeRequest_reflection_;   // 0x0000000141F66CB0
extern const ::google::protobuf::Descriptor* SetPrivacyLevelRequest_descriptor_;   // 0x0000000141F66DA0
struct Message_141E0FD60
{
    static Message* default_instance_;   // 0x0000000141E0FD60
};
extern const int g_0000000141749290_3[];   // 0x0000000141749290
extern const ::google::protobuf::internal::GeneratedMessageReflection* SetPrivacyLevelRequest_reflection_;   // 0x0000000141F66D88
extern const ::google::protobuf::Descriptor* SendMessageRequest_descriptor_;   // 0x0000000141F66D90
struct Owner_1411E7E30;
struct Message_141E0FD10
{
    static Owner_1411E7E30* default_instance_;   // 0x0000000141E0FD10
};
extern const int g_0000000141749290_4[];   // 0x0000000141749290
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendMessageRequest_reflection_;   // 0x0000000141F66D98
extern const ::google::protobuf::Descriptor* SetTypingIndicatorRequest_descriptor_;   // 0x0000000141F66C80
struct Message_141E0FD90
{
    static Message* default_instance_;   // 0x0000000141E0FD90
};
extern const int g_0000000141749290_5[];   // 0x0000000141749290
extern const ::google::protobuf::internal::GeneratedMessageReflection* SetTypingIndicatorRequest_reflection_;   // 0x0000000141F66C78
extern const ::google::protobuf::Descriptor* JoinRequest_descriptor_;   // 0x0000000141F66DE0
struct Message_1411E8820;
struct Message_141E0FD88
{
    static Message_1411E8820* default_instance_;   // 0x0000000141E0FD88
};
extern const int g_0000000141749290_6[];   // 0x0000000141749290
extern const ::google::protobuf::internal::GeneratedMessageReflection* JoinRequest_reflection_;   // 0x0000000141F66C88
extern const ::google::protobuf::Descriptor* LeaveRequest_descriptor_;   // 0x0000000141F66CF0
struct Message_1411E92B0;
struct Message_141E0FD28
{
    static Message_1411E92B0* default_instance_;   // 0x0000000141E0FD28
};
extern const int g_000000014174A138_6[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* LeaveRequest_reflection_;   // 0x0000000141F66CA0
extern const ::google::protobuf::Descriptor* KickRequest_descriptor_;   // 0x0000000141F66D68
struct Message_1411E99D0;
struct Message_141E0FDA0
{
    static Message_1411E99D0* default_instance_;   // 0x0000000141E0FDA0
};
extern const int g_0000000141749290_7[];   // 0x0000000141749290
extern const ::google::protobuf::internal::GeneratedMessageReflection* KickRequest_reflection_;   // 0x0000000141F66C20
extern const ::google::protobuf::Descriptor* SetMemberAttributeRequest_descriptor_;   // 0x0000000141F66BF8
struct Message_1411EA460;
struct Message_141E0FD40
{
    static Message_1411EA460* default_instance_;   // 0x0000000141E0FD40
};
extern const int g_0000000141749290_8[];   // 0x0000000141749290
extern const ::google::protobuf::internal::GeneratedMessageReflection* SetMemberAttributeRequest_reflection_;   // 0x0000000141F66DD8
extern const ::google::protobuf::Descriptor* AssignRoleRequest_descriptor_;   // 0x0000000141F66D58
struct Message_141E0FD50
{
    static void* default_instance_;   // 0x0000000141E0FD50
};
extern const int g_0000000141749290_9[];   // 0x0000000141749290
extern const ::google::protobuf::internal::GeneratedMessageReflection* AssignRoleRequest_reflection_;   // 0x0000000141F66D28
extern const ::google::protobuf::Descriptor* UnassignRoleRequest_descriptor_;   // 0x0000000141F66C48
struct Message_141E0FCF8
{
    static void* default_instance_;   // 0x0000000141E0FCF8
};
extern const int g_0000000141749290_10[];   // 0x0000000141749290
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnassignRoleRequest_reflection_;   // 0x0000000141F66E08
extern const ::google::protobuf::Descriptor* SendInvitationRequest_descriptor_;   // 0x0000000141F66DC0
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendInvitationRequest_reflection_;   // 0x0000000141F66CB8
struct Message_1411EBD90;
struct Message_141E0FD80
{
    static Message_1411EBD90* default_instance_;   // 0x0000000141E0FD80
};
extern const int g_000000014174A138_7[];   // 0x000000014174A138
extern const ::google::protobuf::Descriptor* AcceptInvitationRequest_descriptor_;   // 0x0000000141F66CA8
extern const ::google::protobuf::internal::GeneratedMessageReflection* AcceptInvitationRequest_reflection_;   // 0x0000000141F66BC8
struct Message_1411EC8A0;
struct Message_141E0FD38
{
    static Message_1411EC8A0* default_instance_;   // 0x0000000141E0FD38
};
extern const int g_0000000141749290_11[];   // 0x0000000141749290
extern const ::google::protobuf::Descriptor* DeclineInvitationRequest_descriptor_;   // 0x0000000141F66D00
extern const ::google::protobuf::internal::GeneratedMessageReflection* DeclineInvitationRequest_reflection_;   // 0x0000000141F66C68
struct Message_1411ED240;
struct Message_141E0FDA8
{
    static Message_1411ED240* default_instance_;   // 0x0000000141E0FDA8
};
extern const int g_0000000141749290_12[];   // 0x0000000141749290
extern const ::google::protobuf::Descriptor* RevokeInvitationRequest_descriptor_;   // 0x0000000141F66DA8
extern const ::google::protobuf::internal::GeneratedMessageReflection* RevokeInvitationRequest_reflection_;   // 0x0000000141F66BC0
struct Message_1411ED9E0;
struct Message_141E0FD58
{
    static Message_1411ED9E0* default_instance_;   // 0x0000000141E0FD58
};
extern const int g_0000000141749290_13[];   // 0x0000000141749290
extern const ::google::protobuf::Descriptor* SendSuggestionRequest_descriptor_;   // 0x0000000141F66BD0
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendSuggestionRequest_reflection_;   // 0x0000000141F66DC8
struct Message_1411EDFC0;
struct Message_141E0FD18
{
    static Message_1411EDFC0* default_instance_;   // 0x0000000141E0FD18
};
extern const int g_000000014174A138_8[];   // 0x000000014174A138
extern const ::google::protobuf::Descriptor* GetJoinVoiceTokenRequest_descriptor_;   // 0x0000000141F66D78
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetJoinVoiceTokenRequest_reflection_;   // 0x0000000141F66C50
struct Message_1411EE930;
struct Message_141E0FD00
{
    static Message_1411EE930* default_instance_;   // 0x0000000141E0FD00
};
extern const int g_0000000141749290_14[];   // 0x0000000141749290
extern const ::google::protobuf::Descriptor* GetJoinVoiceTokenResponse_descriptor_;   // 0x0000000141F66E10
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetJoinVoiceTokenResponse_reflection_;   // 0x0000000141F66D50
struct Message_1411EF600;
struct Message_141E0FCB0
{
    static Message_1411EF600* default_instance_;   // 0x0000000141E0FCB0
};
extern const int g_000000014174A138_9[];   // 0x000000014174A138
extern const ::google::protobuf::Descriptor* MemberAddedNotification_descriptor_;   // 0x0000000141F66D38
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberAddedNotification_reflection_;   // 0x0000000141F66D30
struct Message_141E0FC98;
struct Message_141E0FC98
{
    static Message_141E0FC98* default_instance_;   // 0x0000000141E0FC98
};
extern int g_0000000141748AB8[];   // 0x0000000141748AB8
extern const ::google::protobuf::Descriptor* MemberRemovedNotification_descriptor_;   // 0x0000000141F66DB8
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberRemovedNotification_reflection_;   // 0x0000000141F66CE0
struct Message_141E0FCA0;
struct Message_141E0FCA0
{
    static Message_141E0FCA0* default_instance_;   // 0x0000000141E0FCA0
};
extern const int g_00000001417D9DD0[];   // 0x00000001417D9DD0
extern const ::google::protobuf::Descriptor* MemberAttributeChangedNotification_descriptor_;   // 0x0000000141F66E00
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberAttributeChangedNotification_reflection_;   // 0x0000000141F66D60
struct Message1411F1A90;
struct Message_141E0FC88
{
    static Message1411F1A90* default_instance_;   // 0x0000000141E0FC88
};
extern const int g_0000000141748AB8_2[];   // 0x0000000141748AB8
extern const ::google::protobuf::Descriptor* MemberRoleChangedNotification_descriptor_;   // 0x0000000141F66C70
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberRoleChangedNotification_reflection_;   // 0x0000000141F66C00
struct Message_1411F1BE0;
struct Message_141E0FCD8
{
    static Message_1411F1BE0* default_instance_;   // 0x0000000141E0FCD8
};
extern const int g_0000000141748AB8_3[];   // 0x0000000141748AB8
extern const ::google::protobuf::Descriptor* AttributeChangedNotification_descriptor_;   // 0x0000000141F66BB0
extern const ::google::protobuf::internal::GeneratedMessageReflection* AttributeChangedNotification_reflection_;   // 0x0000000141F66DD0
struct Message1411F2EC0;
struct Message_141E0FCE8
{
    static Message1411F2EC0* default_instance_;   // 0x0000000141E0FCE8
};
extern const int g_0000000141748AB8_4[];   // 0x0000000141748AB8
extern const ::google::protobuf::Descriptor* PrivacyLevelChangedNotification_descriptor_;   // 0x0000000141F66D18
extern const ::google::protobuf::internal::GeneratedMessageReflection* PrivacyLevelChangedNotification_reflection_;   // 0x0000000141F66D10
struct Message_141E0FCC8
{
    static void* default_instance_;   // 0x0000000141E0FCC8
};
extern const int g_0000000141748AB8_5[];   // 0x0000000141748AB8
extern const ::google::protobuf::Descriptor* SendMessageNotification_descriptor_;   // 0x0000000141F66BB8
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendMessageNotification_reflection_;   // 0x0000000141F66C30
struct Message1411F45D0;
struct Message_141E0FCE0
{
    static Message1411F45D0* default_instance_;   // 0x0000000141E0FCE0
};
extern const int g_0000000141748AB8_6[];   // 0x0000000141748AB8
extern const ::google::protobuf::Descriptor* TypingIndicatorNotification_descriptor_;   // 0x0000000141F66C18
extern const ::google::protobuf::internal::GeneratedMessageReflection* TypingIndicatorNotification_reflection_;   // 0x0000000141F66CF8
struct Message1411F51E0;
struct Message_141E0FCB8
{
    static Message1411F51E0* default_instance_;   // 0x0000000141E0FCB8
};
extern const int g_00000001417D9AC0[];   // 0x00000001417D9AC0
extern const ::google::protobuf::Descriptor* InvitationAddedNotification_descriptor_;   // 0x0000000141F66DB0
extern const ::google::protobuf::internal::GeneratedMessageReflection* InvitationAddedNotification_reflection_;   // 0x0000000141F66C38
struct Message1411F5C80;
struct Message_141E0FC90
{
    static Message1411F5C80* default_instance_;   // 0x0000000141E0FC90
};
extern const int g_0000000141748AB8_7[];   // 0x0000000141748AB8
extern const ::google::protobuf::Descriptor* InvitationRemovedNotification_descriptor_;   // 0x0000000141F66C98
extern const ::google::protobuf::internal::GeneratedMessageReflection* InvitationRemovedNotification_reflection_;   // 0x0000000141F66CD0
struct Message_1411F5DD0;
struct Message_141E0FCC0
{
    static Message_1411F5DD0* default_instance_;   // 0x0000000141E0FCC0
};
extern const int g_000000014174C238[];   // 0x000000014174C238
extern const ::google::protobuf::Descriptor* SuggestionAddedNotification_descriptor_;   // 0x0000000141F66BD8
extern const ::google::protobuf::internal::GeneratedMessageReflection* SuggestionAddedNotification_reflection_;   // 0x0000000141F66CD8
struct Message_1411F68F0;
struct Message_141E0FCA8
{
    static Message_1411F68F0* default_instance_;   // 0x0000000141E0FCA8
};
extern const int g_0000000141749290_15[];   // 0x0000000141749290

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x00000001411DC9B0
void sub_00000001411DC9B0()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_service_2eproto();
    const DescriptorPool_140712050* pool = DescriptorPool_140712050::generated_pool();
    const FileDescriptor_140712050* file = pool->FindFileByName(ProtoName_140712050("bgs/low/pb/client/api/client/v2/channel_service.proto"));
#line 154 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\channel_service.pb.cc"
    GOOGLE_CHECK(file != NULL);
    CreateChannelRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(0);
    GeneratedMessageReflection_140712050* pReflection1 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)CreateChannelRequest_descriptor_, (Message_140712050* const&)Message_141E0FCF0::default_instance_, (const int*)((int*)g_000000014174A138), 0x10, 0x8, -1, 0x28);
    void* pDescriptor1 = (void*)file->message_type(1);
    CreateChannelRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection1;
    DissolveChannelRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor1;
    GeneratedMessageReflection_140712050* pReflection3 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)DissolveChannelRequest_descriptor_, (Message_140712050* const&)Message_141E0FD68::default_instance_, (const int*)g_000000014174A138_2, 0x10, 0x8, -1, 0x28);
    void* pDescriptor3 = (void*)file->message_type(2);
    DissolveChannelRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection3;
    GetChannelRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor3;
    GeneratedMessageReflection_140712050* pReflection5 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetChannelRequest_descriptor_, (Message_140712050* const&)Message_141E0FD70::default_instance_, (const int*)g_00000001417DA800, 0x10, 0x8, -1, 0x30);
    void* pDescriptor5 = (void*)file->message_type(3);
    GetChannelRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection5;
    GetChannelResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor5;
    GeneratedMessageReflection_140712050* pReflection7 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetChannelResponse_descriptor_, (Message_140712050* const&)Message_141E0FD20::default_instance_, (const int*)g_0000000141749CD4, 0x10, 0x8, -1, 0x20);
    void* pDescriptor7 = (void*)file->message_type(4);
    GetChannelResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection7;
    GetPublicChannelTypesRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor7;
    GeneratedMessageReflection_140712050* pReflection9 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetPublicChannelTypesRequest_descriptor_, (Message_140712050* const&)Message_141E0FD98::default_instance_, (const int*)g_0000000141749290, 0x10, 0x8, -1, 0x30);
    void* pDescriptor9 = (void*)file->message_type(5);
    GetPublicChannelTypesRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection9;
    GetPublicChannelTypesResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor9;
    GeneratedMessageReflection_140712050* pReflection11 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetPublicChannelTypesResponse_descriptor_, (Message_140712050* const&)g_0000000141E0FD30, (const int*)((int*)g_00000001417CE7D8), 0x10, 0x8, -1, 0x38);
    void* pDescriptor11 = (void*)file->message_type(6);
    GetPublicChannelTypesResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection11;
    FindChannelRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor11;
    GeneratedMessageReflection_140712050* pReflection13 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)FindChannelRequest_descriptor_, (Message_140712050* const&)Message_141E0FD48::default_instance_, (const int*)g_000000014174A138_3, 0x10, 0x8, -1, 0x28);
    void* pDescriptor13 = (void*)file->message_type(7);
    FindChannelRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection13;
    SubscribeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor13;
    GeneratedMessageReflection_140712050* pReflection15 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SubscribeRequest_descriptor_, (Message_140712050* const&)Message_141E0FD08::default_instance_, (const int*)g_000000014174A138_4, 0x10, 0x8, -1, 0x28);
    void* pDescriptor15 = (void*)file->message_type(8);
    SubscribeRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection15;
    SubscribeResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor15;
    GeneratedMessageReflection_140712050* pReflection17 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SubscribeResponse_descriptor_, (Message_140712050* const&)Message_141E0FCD0::default_instance_, (const int*)g_0000000141749CD4_2, 0x10, 0x8, -1, 0x20);
    void* pDescriptor17 = (void*)file->message_type(9);
    SubscribeResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection17;
    UnsubscribeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor17;
    GeneratedMessageReflection_140712050* pReflection19 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)UnsubscribeRequest_descriptor_, (Message_140712050* const&)Message_141E0FD78::default_instance_, (const int*)g_000000014174A138_5, 0x10, 0x8, -1, 0x28);
    void* pDescriptor19 = (void*)file->message_type(10);
    UnsubscribeRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection19;
    SetAttributeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor19;
    GeneratedMessageReflection_140712050* pReflection21 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SetAttributeRequest_descriptor_, (Message_140712050* const&)Message_141E0FDB0::default_instance_, (const int*)g_0000000141749290_2, 0x10, 0x8, -1, 0x40);
    void* pDescriptor21 = (void*)file->message_type(11);
    SetAttributeRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection21;
    SetPrivacyLevelRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor21;
    GeneratedMessageReflection_140712050* pReflection23 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SetPrivacyLevelRequest_descriptor_, (Message_140712050* const&)Message_141E0FD60::default_instance_, (const int*)g_0000000141749290_3, 0x10, 0x8, -1, 0x30);
    void* pDescriptor23 = (void*)file->message_type(12);
    SetPrivacyLevelRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection23;
    SendMessageRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor23;
    GeneratedMessageReflection_140712050* pReflection25 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SendMessageRequest_descriptor_, (Message_140712050* const&)Message_141E0FD10::default_instance_, (const int*)g_0000000141749290_4, 0x10, 0x8, -1, 0x30);
    void* pDescriptor25 = (void*)file->message_type(13);
    SendMessageRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection25;
    SetTypingIndicatorRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor25;
    GeneratedMessageReflection_140712050* pReflection27 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SetTypingIndicatorRequest_descriptor_, (Message_140712050* const&)Message_141E0FD90::default_instance_, (const int*)g_0000000141749290_5, 0x10, 0x8, -1, 0x30);
    void* pDescriptor27 = (void*)file->message_type(14);
    SetTypingIndicatorRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection27;
    JoinRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor27;
    GeneratedMessageReflection_140712050* pReflection29 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)JoinRequest_descriptor_, (Message_140712050* const&)Message_141E0FD88::default_instance_, (const int*)g_0000000141749290_6, 0x10, 0x8, -1, 0x30);
    void* pDescriptor29 = (void*)file->message_type(15);
    JoinRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection29;
    LeaveRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor29;
    GeneratedMessageReflection_140712050* pReflection31 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)LeaveRequest_descriptor_, (Message_140712050* const&)Message_141E0FD28::default_instance_, (const int*)g_000000014174A138_6, 0x10, 0x8, -1, 0x28);
    void* pDescriptor31 = (void*)file->message_type(16);
    LeaveRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection31;
    KickRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor31;
    GeneratedMessageReflection_140712050* pReflection33 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)KickRequest_descriptor_, (Message_140712050* const&)Message_141E0FDA0::default_instance_, (const int*)g_0000000141749290_7, 0x10, 0x8, -1, 0x30);
    void* pDescriptor33 = (void*)file->message_type(17);
    KickRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection33;
    SetMemberAttributeRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor33;
    GeneratedMessageReflection_140712050* pReflection35 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SetMemberAttributeRequest_descriptor_, (Message_140712050* const&)Message_141E0FD40::default_instance_, (const int*)g_0000000141749290_8, 0x10, 0x8, -1, 0x30);
    void* pDescriptor35 = (void*)file->message_type(18);
    SetMemberAttributeRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection35;
    AssignRoleRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor35;
    GeneratedMessageReflection_140712050* pReflection37 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)AssignRoleRequest_descriptor_, (Message_140712050* const&)Message_141E0FD50::default_instance_, (const int*)g_0000000141749290_9, 0x10, 0x8, -1, 0x30);
    void* pDescriptor37 = (void*)file->message_type(19);
    AssignRoleRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection37;
    UnassignRoleRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor37;
    GeneratedMessageReflection_140712050* pReflection39 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)UnassignRoleRequest_descriptor_, (Message_140712050* const&)Message_141E0FCF8::default_instance_, (const int*)g_0000000141749290_10, 0x10, 0x8, -1, 0x30);
    void* pDescriptor39 = (void*)file->message_type(20);
    UnassignRoleRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection39;
    SendInvitationRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor39;
    SendInvitationRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new (GeneratedMessageReflection_140712050::operator new(sizeof(GeneratedMessageReflection_140712050))) Reflection_140A71910(
        (const Descriptor_140712050*)((void*)SendInvitationRequest_descriptor_), (Message_140712050*)Message_141E0FD80::default_instance_, (const int*)g_000000014174A138_7, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x28);
    AcceptInvitationRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(21);
    AcceptInvitationRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)AcceptInvitationRequest_descriptor_), (Message_140712050*)Message_141E0FD38::default_instance_, (const int*)g_0000000141749290_11, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x30);
    DeclineInvitationRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(22);
    DeclineInvitationRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)DeclineInvitationRequest_descriptor_), (Message_140712050*)Message_141E0FDA8::default_instance_, (const int*)g_0000000141749290_12, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x30);
    RevokeInvitationRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(23);
    RevokeInvitationRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)RevokeInvitationRequest_descriptor_), (Message_140712050*)Message_141E0FD58::default_instance_, (const int*)g_0000000141749290_13, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x30);
    SendSuggestionRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(24);
    SendSuggestionRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)SendSuggestionRequest_descriptor_), (Message_140712050*)Message_141E0FD18::default_instance_, (const int*)g_000000014174A138_8, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x28);
    GetJoinVoiceTokenRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(25);
    GetJoinVoiceTokenRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)GetJoinVoiceTokenRequest_descriptor_), (Message_140712050*)Message_141E0FD00::default_instance_, (const int*)g_0000000141749290_14, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x30);
    GetJoinVoiceTokenResponse_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(26);
    GetJoinVoiceTokenResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)GetJoinVoiceTokenResponse_descriptor_), (Message_140712050*)Message_141E0FCB0::default_instance_, (const int*)g_000000014174A138_9, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x28);
    MemberAddedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(27);
    MemberAddedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)MemberAddedNotification_descriptor_), (Message_140712050*)Message_141E0FC98::default_instance_, (const int*)g_0000000141748AB8, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x38);
    MemberRemovedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(28);
    MemberRemovedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)MemberRemovedNotification_descriptor_), (Message_140712050*)Message_141E0FCA0::default_instance_, (const int*)g_00000001417D9DD0, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x48);
    MemberAttributeChangedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(29);
    MemberAttributeChangedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)MemberAttributeChangedNotification_descriptor_), (Message_140712050*)Message_141E0FC88::default_instance_, (const int*)g_0000000141748AB8_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x38);
    MemberRoleChangedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(30);
    MemberRoleChangedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)MemberRoleChangedNotification_descriptor_), (Message_140712050*)Message_141E0FCD8::default_instance_, (const int*)g_0000000141748AB8_3, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x48);
    AttributeChangedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(31);
    AttributeChangedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)AttributeChangedNotification_descriptor_), (Message_140712050*)Message_141E0FCE8::default_instance_, (const int*)g_0000000141748AB8_4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x48);
    PrivacyLevelChangedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(32);
    PrivacyLevelChangedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)PrivacyLevelChangedNotification_descriptor_), (Message_140712050*)Message_141E0FCC8::default_instance_, (const int*)g_0000000141748AB8_5, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x38);
    SendMessageNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(33);
    SendMessageNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)SendMessageNotification_descriptor_), (Message_140712050*)Message_141E0FCE0::default_instance_, (const int*)g_0000000141748AB8_6, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x38);
    TypingIndicatorNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(34);
    TypingIndicatorNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)TypingIndicatorNotification_descriptor_), (Message_140712050*)Message_141E0FCB8::default_instance_, (const int*)g_00000001417D9AC0, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x48);
    InvitationAddedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(35);
    InvitationAddedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)InvitationAddedNotification_descriptor_), (Message_140712050*)Message_141E0FC90::default_instance_, (const int*)g_0000000141748AB8_7, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x38);
    InvitationRemovedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(36);
    InvitationRemovedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)InvitationRemovedNotification_descriptor_), (Message_140712050*)Message_141E0FCC0::default_instance_, (const int*)((int*)g_000000014174C238), 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x40);
    SuggestionAddedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(37);
    SuggestionAddedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)SuggestionAddedNotification_descriptor_), (Message_140712050*)Message_141E0FCA8::default_instance_, (const int*)g_0000000141749290_15, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x30);
}
