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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_service_2eproto();   // 0x00000001411890A0
// the messages' descriptors, reflections, default instances and field offsets
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ResolveAccountRequest_descriptor_;   // 0x0000000141E77DC8
struct Message;
struct Message_141D20D18
{
    static Message* default_instance_;   // 0x0000000141D20D18
};
extern const int g_000000014165D550[];   // 0x000000014165D550
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ResolveAccountRequest_reflection_;   // 0x0000000141E77D58
extern const ::google::protobuf::Descriptor* ResolveAccountResponse_descriptor_;   // 0x0000000141E77DA0
struct Message_141D20C78
{
    static Message* default_instance_;   // 0x0000000141D20C78
};
extern int g_000000014165D0F0[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* ResolveAccountResponse_reflection_;   // 0x0000000141E77D60
extern const ::google::protobuf::Descriptor* GameAccountFlagUpdateRequest_descriptor_;   // 0x0000000141E77E98
struct Message_141D20C88
{
    static Message* default_instance_;   // 0x0000000141D20C88
};
extern int g_000000014165C690[];   // 0x000000014165C690
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountFlagUpdateRequest_reflection_;   // 0x0000000141E77D38
extern const ::google::protobuf::Descriptor* SubscriptionUpdateRequest_descriptor_;   // 0x0000000141E77D80
struct Message_141188B90;
extern Message_141188B90* g_0000000141D20CA8;   // 0x0000000141D20CA8
extern const int g_000000014165D0F0_2[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscriptionUpdateRequest_reflection_;   // 0x0000000141E77D88
extern const ::google::protobuf::Descriptor* SubscriptionUpdateResponse_descriptor_;   // 0x0000000141E77DC0
extern Message_141188B90* g_0000000141D20CB8;   // 0x0000000141D20CB8
extern const int g_000000014165D0F0_3[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscriptionUpdateResponse_reflection_;   // 0x0000000141E77E20
extern const ::google::protobuf::Descriptor* GetAccountStateRequest_descriptor_;   // 0x0000000141E77DD0
extern Message* GetAccountStateRequest_default_instance_;   // 0x0000000141D20CB0
extern const int g_00000001416F1A40[];   // 0x00000001416F1A40
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAccountStateRequest_reflection_;   // 0x0000000141E77EB8
extern const ::google::protobuf::Descriptor* GetAccountStateResponse_descriptor_;   // 0x0000000141E77EB0
extern Message* GetAccountStateResponse_default_instance_;   // 0x0000000141D20C38
extern const int g_000000014165D550_2[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAccountStateResponse_reflection_;   // 0x0000000141E77D48
extern const ::google::protobuf::Descriptor* GetSignedAccountStateRequest_descriptor_;   // 0x0000000141E77E30
struct Message_141D20D10
{
    static Message* default_instance_;   // 0x0000000141D20D10
};
extern const int g_000000014165D0F0_4[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSignedAccountStateRequest_reflection_;   // 0x0000000141E77E58
extern const ::google::protobuf::Descriptor* GetSignedAccountStateResponse_descriptor_;   // 0x0000000141E77E90
extern Message_141188B90* g_0000000141D20CE8;   // 0x0000000141D20CE8
extern const int g_000000014165D0F0_5[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSignedAccountStateResponse_reflection_;   // 0x0000000141E77E60
extern const ::google::protobuf::Descriptor* GetGameAccountStateRequest_descriptor_;   // 0x0000000141E77D68
struct Message_14118D9D0;
struct Message_141D20C68
{
    static Message_14118D9D0* default_instance_;   // 0x0000000141D20C68
};
extern int g_000000014165BEB8[];   // 0x000000014165BEB8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetGameAccountStateRequest_reflection_;   // 0x0000000141E77EE8
extern const ::google::protobuf::Descriptor* GetGameAccountStateResponse_descriptor_;   // 0x0000000141E77E40
extern Message* GetGameAccountStateResponse_default_instance_;   // 0x0000000141D20CD8
extern const int g_000000014165D550_3[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetGameAccountStateResponse_reflection_;   // 0x0000000141E77D90
extern const ::google::protobuf::Descriptor* GetLicensesRequest_descriptor_;   // 0x0000000141E77ED8
struct Message_141D20C80
{
    static Message* default_instance_;   // 0x0000000141D20C80
};
extern const int g_00000001416F1AF0[];   // 0x00000001416F1AF0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetLicensesRequest_reflection_;   // 0x0000000141E77EA0
extern const ::google::protobuf::Descriptor* GetLicensesResponse_descriptor_;   // 0x0000000141E77E80
extern Message_141188B90* g_0000000141D20CC8;   // 0x0000000141D20CC8
extern const int g_000000014165D0F0_6[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetLicensesResponse_reflection_;   // 0x0000000141E77EA8
extern const ::google::protobuf::Descriptor* GetGameSessionInfoRequest_descriptor_;   // 0x0000000141E77D78
struct Message_141D20CD0
{
    static Message* default_instance_;   // 0x0000000141D20CD0
};
extern const int g_000000014165D0F0_7[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetGameSessionInfoRequest_reflection_;   // 0x0000000141E77EF0
extern const ::google::protobuf::Descriptor* GetGameSessionInfoResponse_descriptor_;   // 0x0000000141E77DE8
struct Message_141D20C90
{
    static Message* default_instance_;   // 0x0000000141D20C90
};
extern const int g_000000014165D0F0_8[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetGameSessionInfoResponse_reflection_;   // 0x0000000141E77DB0
extern const ::google::protobuf::Descriptor* GetGameTimeRemainingInfoRequest_descriptor_;   // 0x0000000141E77E50
extern void* GetGameTimeRemainingInfoRequest_default_instance_;   // 0x0000000141D20CF0
extern const int g_000000014165C690_2[];   // 0x000000014165C690
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetGameTimeRemainingInfoRequest_reflection_;   // 0x0000000141E77EC8
extern const ::google::protobuf::Descriptor* GetGameTimeRemainingInfoResponse_descriptor_;   // 0x0000000141E77DE0
struct Message_141D20C48
{
    static void* default_instance_;   // 0x0000000141D20C48
};
extern const int g_000000014165D0F0_9[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetGameTimeRemainingInfoResponse_reflection_;   // 0x0000000141E77DD8
extern const ::google::protobuf::Descriptor* GetCAISInfoRequest_descriptor_;   // 0x0000000141E77D98
struct Message_141D20D00
{
    static Message* default_instance_;   // 0x0000000141D20D00
};
extern const int g_000000014165D0F0_10[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetCAISInfoRequest_reflection_;   // 0x0000000141E77ED0
extern const ::google::protobuf::Descriptor* GetCAISInfoResponse_descriptor_;   // 0x0000000141E77E08
struct Message_141D20C40
{
    static void* default_instance_;   // 0x0000000141D20C40
};
extern const int g_000000014165D0F0_11[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetCAISInfoResponse_reflection_;   // 0x0000000141E77DF0
extern const ::google::protobuf::Descriptor* GetAuthorizedDataRequest_descriptor_;   // 0x0000000141E77E00
struct Message_141D20C60
{
    static Message* default_instance_;   // 0x0000000141D20C60
};
extern const int g_0000000141682508[];   // 0x0000000141682508
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAuthorizedDataRequest_reflection_;   // 0x0000000141E77E70
extern const ::google::protobuf::Descriptor* GetAuthorizedDataResponse_descriptor_;   // 0x0000000141E77D20
extern Message_141188B90* g_0000000141D20C70;   // 0x0000000141D20C70
extern const int g_000000014165D0F0_12[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAuthorizedDataResponse_reflection_;   // 0x0000000141E77E78
extern const ::google::protobuf::Descriptor* GetAccountInfoRequest_descriptor_;   // 0x0000000141E77D28
struct Message_141D20CE0
{
    static Message* default_instance_;   // 0x0000000141D20CE0
};
extern const int g_000000014165D0F0_13[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAccountInfoRequest_reflection_;   // 0x0000000141E77D70
extern const ::google::protobuf::Descriptor* GetAccountInfoResponse_descriptor_;   // 0x0000000141E77D50
struct Message_141D20C98
{
    static void* default_instance_;   // 0x0000000141D20C98
};
extern const int g_000000014165D0F0_14[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAccountInfoResponse_reflection_;   // 0x0000000141E77E88
extern const ::google::protobuf::Descriptor* GetAccountPlatformRestrictionsRequest_descriptor_;   // 0x0000000141E77E48
struct Message_141D20CC0
{
    static Message* default_instance_;   // 0x0000000141D20CC0
};
extern const int g_000000014165D0F0_15[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAccountPlatformRestrictionsRequest_reflection_;   // 0x0000000141E77D30
extern const ::google::protobuf::Descriptor* GetAccountPlatformRestrictionsResponse_descriptor_;   // 0x0000000141E77E18
struct Message_141D20C58
{
    static void* default_instance_;   // 0x0000000141D20C58
};
extern const int g_000000014165D0F0_16[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAccountPlatformRestrictionsResponse_reflection_;   // 0x0000000141E77DF8
extern const ::google::protobuf::Descriptor* AccountStateNotification_descriptor_;   // 0x0000000141E77E28
extern Message* AccountStateNotification_default_instance_;   // 0x0000000141D20CA0
extern const int g_000000014165BEB8_2[];   // 0x000000014165BEB8
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountStateNotification_reflection_;   // 0x0000000141E77EE0
extern const ::google::protobuf::Descriptor* GameAccountStateNotification_descriptor_;   // 0x0000000141E77E38
extern Message* GameAccountStateNotification_default_instance_;   // 0x0000000141D20C50
extern const int g_000000014165BEB8_3[];   // 0x000000014165BEB8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountStateNotification_reflection_;   // 0x0000000141E77E10
extern const ::google::protobuf::Descriptor* GameAccountNotification_descriptor_;   // 0x0000000141E77EC0
struct Message_141195570;
struct Message_141D20CF8
{
    static Message_141195570* default_instance_;   // 0x0000000141D20CF8
};
extern const int g_00000001416F1998[];   // 0x00000001416F1998
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountNotification_reflection_;   // 0x0000000141E77E68
extern const ::google::protobuf::Descriptor* GameAccountSessionNotification_descriptor_;   // 0x0000000141E77DA8
extern void* GameAccountSessionNotification_reflection_;   // 0x0000000141E77D40
struct Message_141D20D08
{
    static Message* default_instance_;   // 0x0000000141D20D08
};
extern const int g_000000014165D550_4[];   // 0x000000014165D550

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x0000000141186E00
void sub_0000000141186E00()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_service_2eproto();
    const FileDescriptor_1406A2350* file = DescriptorPool_1406A2350::generated_pool()->FindFileByName(ProtoName_1406A2350("bgs/low/pb/client/account_service.proto"));
#line 127 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\account_service.pb.cc"
    GOOGLE_CHECK(file != NULL);
    ResolveAccountRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(0);
    GeneratedMessageReflection_1406A2350* pReflection1 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ResolveAccountRequest_descriptor_, (Message_1406A2350* const&)Message_141D20D18::default_instance_, (const int*)g_000000014165D550, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x28);
    void* pDescriptor1 = (void*)file->message_type(1);
    ResolveAccountRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection1;
    ResolveAccountResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor1;
    GeneratedMessageReflection_1406A2350* pReflection3 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ResolveAccountResponse_descriptor_, (Message_1406A2350* const&)Message_141D20C78::default_instance_, (const int*)g_000000014165D0F0, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor3 = (void*)file->message_type(2);
    ResolveAccountResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection3;
    GameAccountFlagUpdateRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor3;
    GeneratedMessageReflection_1406A2350* pReflection5 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GameAccountFlagUpdateRequest_descriptor_, (Message_1406A2350* const&)Message_141D20C88::default_instance_, (const int*)g_000000014165C690, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor5 = (void*)file->message_type(3);
    GameAccountFlagUpdateRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection5;
    SubscriptionUpdateRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor5;
    GeneratedMessageReflection_1406A2350* pReflection7 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SubscriptionUpdateRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D20CA8, (const int*)g_000000014165D0F0_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor7 = (void*)file->message_type(4);
    SubscriptionUpdateRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection7;
    SubscriptionUpdateResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor7;
    GeneratedMessageReflection_1406A2350* pReflection9 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SubscriptionUpdateResponse_descriptor_, (Message_1406A2350* const&)g_0000000141D20CB8, (const int*)g_000000014165D0F0_3, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor9 = (void*)file->message_type(5);
    SubscriptionUpdateResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection9;
    GetAccountStateRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor9;
    GeneratedMessageReflection_1406A2350* pReflection11 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetAccountStateRequest_descriptor_, (Message_1406A2350* const&)GetAccountStateRequest_default_instance_, (const int*)g_00000001416F1A40, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x38);
    void* pDescriptor11 = (void*)file->message_type(6);
    GetAccountStateRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection11;
    GetAccountStateResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor11;
    GeneratedMessageReflection_1406A2350* pReflection13 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetAccountStateResponse_descriptor_, (Message_1406A2350* const&)GetAccountStateResponse_default_instance_, (const int*)g_000000014165D550_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x28);
    void* pDescriptor13 = (void*)file->message_type(7);
    GetAccountStateResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection13;
    GetSignedAccountStateRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor13;
    GeneratedMessageReflection_1406A2350* pReflection15 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetSignedAccountStateRequest_descriptor_, (Message_1406A2350* const&)Message_141D20D10::default_instance_, (const int*)g_000000014165D0F0_4, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor15 = (void*)file->message_type(8);
    GetSignedAccountStateRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection15;
    GetSignedAccountStateResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor15;
    GeneratedMessageReflection_1406A2350* pReflection17 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetSignedAccountStateResponse_descriptor_, (Message_1406A2350* const&)g_0000000141D20CE8, (const int*)g_000000014165D0F0_5, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor17 = (void*)file->message_type(9);
    GetSignedAccountStateResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection17;
    GetGameAccountStateRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor17;
    GeneratedMessageReflection_1406A2350* pReflection19 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetGameAccountStateRequest_descriptor_, (Message_1406A2350* const&)Message_141D20C68::default_instance_, (const int*)g_000000014165BEB8, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x38);
    void* pDescriptor19 = (void*)file->message_type(10);
    GetGameAccountStateRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection19;
    GetGameAccountStateResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor19;
    GeneratedMessageReflection_1406A2350* pReflection21 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetGameAccountStateResponse_descriptor_, (Message_1406A2350* const&)GetGameAccountStateResponse_default_instance_, (const int*)g_000000014165D550_3, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x28);
    void* pDescriptor21 = (void*)file->message_type(11);
    GetGameAccountStateResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection21;
    GetLicensesRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor21;
    GeneratedMessageReflection_1406A2350* pReflection23 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetLicensesRequest_descriptor_, (Message_1406A2350* const&)Message_141D20C80::default_instance_, (const int*)g_00000001416F1AF0, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x28);
    void* pDescriptor23 = (void*)file->message_type(12);
    GetLicensesRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection23;
    GetLicensesResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor23;
    GeneratedMessageReflection_1406A2350* pReflection25 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetLicensesResponse_descriptor_, (Message_1406A2350* const&)g_0000000141D20CC8, (const int*)g_000000014165D0F0_6, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor25 = (void*)file->message_type(13);
    GetLicensesResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection25;
    GetGameSessionInfoRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor25;
    GeneratedMessageReflection_1406A2350* pReflection27 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetGameSessionInfoRequest_descriptor_, (Message_1406A2350* const&)Message_141D20CD0::default_instance_, (const int*)g_000000014165D0F0_7, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor27 = (void*)file->message_type(14);
    GetGameSessionInfoRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection27;
    GetGameSessionInfoResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor27;
    GeneratedMessageReflection_1406A2350* pReflection29 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetGameSessionInfoResponse_descriptor_, (Message_1406A2350* const&)Message_141D20C90::default_instance_, (const int*)g_000000014165D0F0_8, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor29 = (void*)file->message_type(15);
    GetGameSessionInfoResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection29;
    GetGameTimeRemainingInfoRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor29;
    GeneratedMessageReflection_1406A2350* pReflection31 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetGameTimeRemainingInfoRequest_descriptor_, (Message_1406A2350* const&)GetGameTimeRemainingInfoRequest_default_instance_, (const int*)g_000000014165C690_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor31 = (void*)file->message_type(16);
    GetGameTimeRemainingInfoRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection31;
    GetGameTimeRemainingInfoResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor31;
    GeneratedMessageReflection_1406A2350* pReflection33 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetGameTimeRemainingInfoResponse_descriptor_, (Message_1406A2350* const&)Message_141D20C48::default_instance_, (const int*)g_000000014165D0F0_9, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor33 = (void*)file->message_type(17);
    GetGameTimeRemainingInfoResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection33;
    GetCAISInfoRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor33;
    GeneratedMessageReflection_1406A2350* pReflection35 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetCAISInfoRequest_descriptor_, (Message_1406A2350* const&)Message_141D20D00::default_instance_, (const int*)g_000000014165D0F0_10, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor35 = (void*)file->message_type(18);
    GetCAISInfoRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection35;
    GetCAISInfoResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor35;
    GeneratedMessageReflection_1406A2350* pReflection37 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetCAISInfoResponse_descriptor_, (Message_1406A2350* const&)Message_141D20C40::default_instance_, (const int*)g_000000014165D0F0_11, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor37 = (void*)file->message_type(19);
    GetCAISInfoResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection37;
    GetAuthorizedDataRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor37;
    GeneratedMessageReflection_1406A2350* pReflection39 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetAuthorizedDataRequest_descriptor_, (Message_1406A2350* const&)Message_141D20C60::default_instance_, (const int*)g_0000000141682508, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x40);
    void* pDescriptor39 = (void*)file->message_type(20);
    GetAuthorizedDataRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection39;
    GetAuthorizedDataResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor39;
    GeneratedMessageReflection_1406A2350* pReflection41 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetAuthorizedDataResponse_descriptor_, (Message_1406A2350* const&)g_0000000141D20C70, (const int*)g_000000014165D0F0_12, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor41 = (void*)file->message_type(21);
    GetAuthorizedDataResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection41;
    GetAccountInfoRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor41;
    GeneratedMessageReflection_1406A2350* pReflection43 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetAccountInfoRequest_descriptor_, (Message_1406A2350* const&)Message_141D20CE0::default_instance_, (const int*)g_000000014165D0F0_13, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor43 = (void*)file->message_type(22);
    GetAccountInfoRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection43;
    GetAccountInfoResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor43;
    GeneratedMessageReflection_1406A2350* pReflection45 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetAccountInfoResponse_descriptor_, (Message_1406A2350* const&)Message_141D20C98::default_instance_, (const int*)g_000000014165D0F0_14, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor45 = (void*)file->message_type(23);
    GetAccountInfoResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection45;
    GetAccountPlatformRestrictionsRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor45;
    GeneratedMessageReflection_1406A2350* pReflection47 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetAccountPlatformRestrictionsRequest_descriptor_, (Message_1406A2350* const&)Message_141D20CC0::default_instance_, (const int*)g_000000014165D0F0_15, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor47 = (void*)file->message_type(24);
    GetAccountPlatformRestrictionsRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection47;
    GetAccountPlatformRestrictionsResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor47;
    GeneratedMessageReflection_1406A2350* pReflection49 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetAccountPlatformRestrictionsResponse_descriptor_, (Message_1406A2350* const&)Message_141D20C58::default_instance_, (const int*)g_000000014165D0F0_16, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor49 = (void*)file->message_type(25);
    GetAccountPlatformRestrictionsResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection49;
    AccountStateNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor49;
    GeneratedMessageReflection_1406A2350* pReflection51 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)AccountStateNotification_descriptor_, (Message_1406A2350* const&)AccountStateNotification_default_instance_, (const int*)g_000000014165BEB8_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x38);
    void* pDescriptor51 = (void*)file->message_type(26);
    AccountStateNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection51;
    GameAccountStateNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor51;
    GeneratedMessageReflection_1406A2350* pReflection53 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GameAccountStateNotification_descriptor_, (Message_1406A2350* const&)GameAccountStateNotification_default_instance_, (const int*)g_000000014165BEB8_3, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x38);
    void* pDescriptor53 = (void*)file->message_type(27);
    GameAccountStateNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection53;
    GameAccountNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor53;
    GeneratedMessageReflection_1406A2350* pReflection55 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GameAccountNotification_descriptor_, (Message_1406A2350* const&)Message_141D20CF8::default_instance_, (const int*)g_00000001416F1998, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x40);
    void* pDescriptor55 = (void*)file->message_type(28);
    GameAccountNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection55;
    GameAccountSessionNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor55;
    GameAccountSessionNotification_reflection_ = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GameAccountSessionNotification_descriptor_, (Message_1406A2350* const&)Message_141D20D08::default_instance_, (const int*)g_000000014165D550_4, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x28);
}
