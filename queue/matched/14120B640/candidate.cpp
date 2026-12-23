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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_service_2eproto();   // 0x000000014120D8E0
// the messages' descriptors, reflections, default instances and field offsets
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ResolveAccountRequest_descriptor_;   // 0x0000000141F67038
struct Message;
struct Message_141E0FE60
{
    static Message* default_instance_;   // 0x0000000141E0FE60
};
extern const int g_000000014174A138[];   // 0x000000014174A138
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ResolveAccountRequest_reflection_;   // 0x0000000141F66FC8
extern const ::google::protobuf::Descriptor* ResolveAccountResponse_descriptor_;   // 0x0000000141F67010
struct Message_141E0FEC0
{
    static Message* default_instance_;   // 0x0000000141E0FEC0
};
extern int g_0000000141749CD4[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* ResolveAccountResponse_reflection_;   // 0x0000000141F66FD0
extern const ::google::protobuf::Descriptor* GameAccountFlagUpdateRequest_descriptor_;   // 0x0000000141F67108
struct Message_141E0FF18
{
    static Message* default_instance_;   // 0x0000000141E0FF18
};
extern int g_0000000141749290[];   // 0x0000000141749290
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountFlagUpdateRequest_reflection_;   // 0x0000000141F66FA8
extern const ::google::protobuf::Descriptor* SubscriptionUpdateRequest_descriptor_;   // 0x0000000141F66FF0
struct Message_14120D3D0;
extern Message_14120D3D0* g_0000000141E0FED0;   // 0x0000000141E0FED0
extern const int g_0000000141749CD4_2[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscriptionUpdateRequest_reflection_;   // 0x0000000141F66FF8
extern const ::google::protobuf::Descriptor* SubscriptionUpdateResponse_descriptor_;   // 0x0000000141F67030
extern Message_14120D3D0* g_0000000141E0FEE0;   // 0x0000000141E0FEE0
extern const int g_0000000141749CD4_3[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscriptionUpdateResponse_reflection_;   // 0x0000000141F67090
extern const ::google::protobuf::Descriptor* GetAccountStateRequest_descriptor_;   // 0x0000000141F67040
extern Message* GetAccountStateRequest_default_instance_;   // 0x0000000141E0FEE8
extern const int g_00000001417DEC20[];   // 0x00000001417DEC20
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAccountStateRequest_reflection_;   // 0x0000000141F67128
extern const ::google::protobuf::Descriptor* GetAccountStateResponse_descriptor_;   // 0x0000000141F67120
extern Message* GetAccountStateResponse_default_instance_;   // 0x0000000141E0FF40
extern const int g_000000014174A138_2[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAccountStateResponse_reflection_;   // 0x0000000141F66FB8
extern const ::google::protobuf::Descriptor* GetSignedAccountStateRequest_descriptor_;   // 0x0000000141F670A0
struct Message_141E0FE68
{
    static Message* default_instance_;   // 0x0000000141E0FE68
};
extern const int g_0000000141749CD4_4[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSignedAccountStateRequest_reflection_;   // 0x0000000141F670C8
extern const ::google::protobuf::Descriptor* GetSignedAccountStateResponse_descriptor_;   // 0x0000000141F67100
extern Message_14120D3D0* g_0000000141E0FF00;   // 0x0000000141E0FF00
extern const int g_0000000141749CD4_5[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSignedAccountStateResponse_reflection_;   // 0x0000000141F670D0
extern const ::google::protobuf::Descriptor* GetGameAccountStateRequest_descriptor_;   // 0x0000000141F66FD8
struct Message_141212210;
struct Message_141E0FEB8
{
    static Message_141212210* default_instance_;   // 0x0000000141E0FEB8
};
extern int g_0000000141748AB8[];   // 0x0000000141748AB8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetGameAccountStateRequest_reflection_;   // 0x0000000141F67158
extern const ::google::protobuf::Descriptor* GetGameAccountStateResponse_descriptor_;   // 0x0000000141F670B0
extern Message* GetGameAccountStateResponse_default_instance_;   // 0x0000000141E0FE70
extern const int g_000000014174A138_3[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetGameAccountStateResponse_reflection_;   // 0x0000000141F67000
extern const ::google::protobuf::Descriptor* GetLicensesRequest_descriptor_;   // 0x0000000141F67148
struct Message_141E0FF20
{
    static Message* default_instance_;   // 0x0000000141E0FF20
};
extern const int g_00000001417DECD0[];   // 0x00000001417DECD0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetLicensesRequest_reflection_;   // 0x0000000141F67110
extern const ::google::protobuf::Descriptor* GetLicensesResponse_descriptor_;   // 0x0000000141F670F0
extern Message_14120D3D0* g_0000000141E0FE98;   // 0x0000000141E0FE98
extern const int g_0000000141749CD4_6[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetLicensesResponse_reflection_;   // 0x0000000141F67118
extern const ::google::protobuf::Descriptor* GetGameSessionInfoRequest_descriptor_;   // 0x0000000141F66FE8
struct Message_141E0FE90
{
    static Message* default_instance_;   // 0x0000000141E0FE90
};
extern const int g_0000000141749CD4_7[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetGameSessionInfoRequest_reflection_;   // 0x0000000141F67160
extern const ::google::protobuf::Descriptor* GetGameSessionInfoResponse_descriptor_;   // 0x0000000141F67058
struct Message_141E0FF10
{
    static Message* default_instance_;   // 0x0000000141E0FF10
};
extern const int g_0000000141749CD4_8[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetGameSessionInfoResponse_reflection_;   // 0x0000000141F67020
extern const ::google::protobuf::Descriptor* GetGameTimeRemainingInfoRequest_descriptor_;   // 0x0000000141F670C0
extern void* GetGameTimeRemainingInfoRequest_default_instance_;   // 0x0000000141E0FEF8
extern const int g_0000000141749290_2[];   // 0x0000000141749290
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetGameTimeRemainingInfoRequest_reflection_;   // 0x0000000141F67138
extern const ::google::protobuf::Descriptor* GetGameTimeRemainingInfoResponse_descriptor_;   // 0x0000000141F67050
struct Message_141E0FE80
{
    static void* default_instance_;   // 0x0000000141E0FE80
};
extern const int g_0000000141749CD4_9[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetGameTimeRemainingInfoResponse_reflection_;   // 0x0000000141F67048
extern const ::google::protobuf::Descriptor* GetCAISInfoRequest_descriptor_;   // 0x0000000141F67008
struct Message_141E0FF08
{
    static Message* default_instance_;   // 0x0000000141E0FF08
};
extern const int g_0000000141749CD4_10[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetCAISInfoRequest_reflection_;   // 0x0000000141F67140
extern const ::google::protobuf::Descriptor* GetCAISInfoResponse_descriptor_;   // 0x0000000141F67078
struct Message_141E0FE88
{
    static void* default_instance_;   // 0x0000000141E0FE88
};
extern const int g_0000000141749CD4_11[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetCAISInfoResponse_reflection_;   // 0x0000000141F67060
extern const ::google::protobuf::Descriptor* GetAuthorizedDataRequest_descriptor_;   // 0x0000000141F67070
struct Message_141E0FEA0
{
    static Message* default_instance_;   // 0x0000000141E0FEA0
};
extern const int g_000000014176F9E0[];   // 0x000000014176F9E0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAuthorizedDataRequest_reflection_;   // 0x0000000141F670E0
extern const ::google::protobuf::Descriptor* GetAuthorizedDataResponse_descriptor_;   // 0x0000000141F66F90
extern Message_14120D3D0* g_0000000141E0FEC8;   // 0x0000000141E0FEC8
extern const int g_0000000141749CD4_12[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAuthorizedDataResponse_reflection_;   // 0x0000000141F670E8
extern const ::google::protobuf::Descriptor* GetAccountInfoRequest_descriptor_;   // 0x0000000141F66F98
struct Message_141E0FE78
{
    static Message* default_instance_;   // 0x0000000141E0FE78
};
extern const int g_0000000141749CD4_13[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAccountInfoRequest_reflection_;   // 0x0000000141F66FE0
extern const ::google::protobuf::Descriptor* GetAccountInfoResponse_descriptor_;   // 0x0000000141F66FC0
struct Message_141E0FF30
{
    static void* default_instance_;   // 0x0000000141E0FF30
};
extern const int g_0000000141749CD4_14[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAccountInfoResponse_reflection_;   // 0x0000000141F670F8
extern const ::google::protobuf::Descriptor* GetAccountPlatformRestrictionsRequest_descriptor_;   // 0x0000000141F670B8
struct Message_141E0FED8
{
    static Message* default_instance_;   // 0x0000000141E0FED8
};
extern const int g_0000000141749CD4_15[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAccountPlatformRestrictionsRequest_reflection_;   // 0x0000000141F66FA0
extern const ::google::protobuf::Descriptor* GetAccountPlatformRestrictionsResponse_descriptor_;   // 0x0000000141F67088
struct Message_141E0FEA8
{
    static void* default_instance_;   // 0x0000000141E0FEA8
};
extern const int g_0000000141749CD4_16[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAccountPlatformRestrictionsResponse_reflection_;   // 0x0000000141F67068
extern const ::google::protobuf::Descriptor* AccountStateNotification_descriptor_;   // 0x0000000141F67098
extern Message* AccountStateNotification_default_instance_;   // 0x0000000141E0FF28
extern const int g_0000000141748AB8_2[];   // 0x0000000141748AB8
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountStateNotification_reflection_;   // 0x0000000141F67150
extern const ::google::protobuf::Descriptor* GameAccountStateNotification_descriptor_;   // 0x0000000141F670A8
extern Message* GameAccountStateNotification_default_instance_;   // 0x0000000141E0FEB0
extern const int g_0000000141748AB8_3[];   // 0x0000000141748AB8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountStateNotification_reflection_;   // 0x0000000141F67080
extern const ::google::protobuf::Descriptor* GameAccountNotification_descriptor_;   // 0x0000000141F67130
struct Message_141219DB0;
struct Message_141E0FEF0
{
    static Message_141219DB0* default_instance_;   // 0x0000000141E0FEF0
};
extern const int g_00000001417DEA48[];   // 0x00000001417DEA48
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountNotification_reflection_;   // 0x0000000141F670D8
extern const ::google::protobuf::Descriptor* GameAccountSessionNotification_descriptor_;   // 0x0000000141F67018
extern void* GameAccountSessionNotification_reflection_;   // 0x0000000141F66FB0
struct Message_141E0FF38
{
    static Message* default_instance_;   // 0x0000000141E0FF38
};
extern const int g_000000014174A138_4[];   // 0x000000014174A138

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x000000014120B640
void sub_000000014120B640()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_service_2eproto();
    const FileDescriptor_140712050* file = DescriptorPool_140712050::generated_pool()->FindFileByName(ProtoName_140712050("bgs/low/pb/client/account_service.proto"));
#line 127 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\account_service.pb.cc"
    GOOGLE_CHECK(file != NULL);
    ResolveAccountRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(0);
    GeneratedMessageReflection_140712050* pReflection1 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)ResolveAccountRequest_descriptor_, (Message_140712050* const&)Message_141E0FE60::default_instance_, (const int*)g_000000014174A138, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor1 = (void*)file->message_type(1);
    ResolveAccountRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection1;
    ResolveAccountResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor1;
    GeneratedMessageReflection_140712050* pReflection3 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)ResolveAccountResponse_descriptor_, (Message_140712050* const&)Message_141E0FEC0::default_instance_, (const int*)g_0000000141749CD4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor3 = (void*)file->message_type(2);
    ResolveAccountResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection3;
    GameAccountFlagUpdateRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor3;
    GeneratedMessageReflection_140712050* pReflection5 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GameAccountFlagUpdateRequest_descriptor_, (Message_140712050* const&)Message_141E0FF18::default_instance_, (const int*)g_0000000141749290, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor5 = (void*)file->message_type(3);
    GameAccountFlagUpdateRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection5;
    SubscriptionUpdateRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor5;
    GeneratedMessageReflection_140712050* pReflection7 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SubscriptionUpdateRequest_descriptor_, (Message_140712050* const&)g_0000000141E0FED0, (const int*)g_0000000141749CD4_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor7 = (void*)file->message_type(4);
    SubscriptionUpdateRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection7;
    SubscriptionUpdateResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor7;
    GeneratedMessageReflection_140712050* pReflection9 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SubscriptionUpdateResponse_descriptor_, (Message_140712050* const&)g_0000000141E0FEE0, (const int*)g_0000000141749CD4_3, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor9 = (void*)file->message_type(5);
    SubscriptionUpdateResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection9;
    GetAccountStateRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor9;
    GeneratedMessageReflection_140712050* pReflection11 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetAccountStateRequest_descriptor_, (Message_140712050* const&)GetAccountStateRequest_default_instance_, (const int*)g_00000001417DEC20, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x38);
    void* pDescriptor11 = (void*)file->message_type(6);
    GetAccountStateRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection11;
    GetAccountStateResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor11;
    GeneratedMessageReflection_140712050* pReflection13 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetAccountStateResponse_descriptor_, (Message_140712050* const&)GetAccountStateResponse_default_instance_, (const int*)g_000000014174A138_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor13 = (void*)file->message_type(7);
    GetAccountStateResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection13;
    GetSignedAccountStateRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor13;
    GeneratedMessageReflection_140712050* pReflection15 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetSignedAccountStateRequest_descriptor_, (Message_140712050* const&)Message_141E0FE68::default_instance_, (const int*)g_0000000141749CD4_4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor15 = (void*)file->message_type(8);
    GetSignedAccountStateRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection15;
    GetSignedAccountStateResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor15;
    GeneratedMessageReflection_140712050* pReflection17 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetSignedAccountStateResponse_descriptor_, (Message_140712050* const&)g_0000000141E0FF00, (const int*)g_0000000141749CD4_5, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor17 = (void*)file->message_type(9);
    GetSignedAccountStateResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection17;
    GetGameAccountStateRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor17;
    GeneratedMessageReflection_140712050* pReflection19 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetGameAccountStateRequest_descriptor_, (Message_140712050* const&)Message_141E0FEB8::default_instance_, (const int*)g_0000000141748AB8, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x38);
    void* pDescriptor19 = (void*)file->message_type(10);
    GetGameAccountStateRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection19;
    GetGameAccountStateResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor19;
    GeneratedMessageReflection_140712050* pReflection21 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetGameAccountStateResponse_descriptor_, (Message_140712050* const&)GetGameAccountStateResponse_default_instance_, (const int*)g_000000014174A138_3, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor21 = (void*)file->message_type(11);
    GetGameAccountStateResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection21;
    GetLicensesRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor21;
    GeneratedMessageReflection_140712050* pReflection23 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetLicensesRequest_descriptor_, (Message_140712050* const&)Message_141E0FF20::default_instance_, (const int*)g_00000001417DECD0, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor23 = (void*)file->message_type(12);
    GetLicensesRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection23;
    GetLicensesResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor23;
    GeneratedMessageReflection_140712050* pReflection25 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetLicensesResponse_descriptor_, (Message_140712050* const&)g_0000000141E0FE98, (const int*)g_0000000141749CD4_6, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor25 = (void*)file->message_type(13);
    GetLicensesResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection25;
    GetGameSessionInfoRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor25;
    GeneratedMessageReflection_140712050* pReflection27 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetGameSessionInfoRequest_descriptor_, (Message_140712050* const&)Message_141E0FE90::default_instance_, (const int*)g_0000000141749CD4_7, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor27 = (void*)file->message_type(14);
    GetGameSessionInfoRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection27;
    GetGameSessionInfoResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor27;
    GeneratedMessageReflection_140712050* pReflection29 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetGameSessionInfoResponse_descriptor_, (Message_140712050* const&)Message_141E0FF10::default_instance_, (const int*)g_0000000141749CD4_8, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor29 = (void*)file->message_type(15);
    GetGameSessionInfoResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection29;
    GetGameTimeRemainingInfoRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor29;
    GeneratedMessageReflection_140712050* pReflection31 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetGameTimeRemainingInfoRequest_descriptor_, (Message_140712050* const&)GetGameTimeRemainingInfoRequest_default_instance_, (const int*)g_0000000141749290_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor31 = (void*)file->message_type(16);
    GetGameTimeRemainingInfoRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection31;
    GetGameTimeRemainingInfoResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor31;
    GeneratedMessageReflection_140712050* pReflection33 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetGameTimeRemainingInfoResponse_descriptor_, (Message_140712050* const&)Message_141E0FE80::default_instance_, (const int*)g_0000000141749CD4_9, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor33 = (void*)file->message_type(17);
    GetGameTimeRemainingInfoResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection33;
    GetCAISInfoRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor33;
    GeneratedMessageReflection_140712050* pReflection35 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetCAISInfoRequest_descriptor_, (Message_140712050* const&)Message_141E0FF08::default_instance_, (const int*)g_0000000141749CD4_10, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor35 = (void*)file->message_type(18);
    GetCAISInfoRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection35;
    GetCAISInfoResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor35;
    GeneratedMessageReflection_140712050* pReflection37 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetCAISInfoResponse_descriptor_, (Message_140712050* const&)Message_141E0FE88::default_instance_, (const int*)g_0000000141749CD4_11, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor37 = (void*)file->message_type(19);
    GetCAISInfoResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection37;
    GetAuthorizedDataRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor37;
    GeneratedMessageReflection_140712050* pReflection39 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetAuthorizedDataRequest_descriptor_, (Message_140712050* const&)Message_141E0FEA0::default_instance_, (const int*)g_000000014176F9E0, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x40);
    void* pDescriptor39 = (void*)file->message_type(20);
    GetAuthorizedDataRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection39;
    GetAuthorizedDataResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor39;
    GeneratedMessageReflection_140712050* pReflection41 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetAuthorizedDataResponse_descriptor_, (Message_140712050* const&)g_0000000141E0FEC8, (const int*)g_0000000141749CD4_12, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor41 = (void*)file->message_type(21);
    GetAuthorizedDataResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection41;
    GetAccountInfoRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor41;
    GeneratedMessageReflection_140712050* pReflection43 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetAccountInfoRequest_descriptor_, (Message_140712050* const&)Message_141E0FE78::default_instance_, (const int*)g_0000000141749CD4_13, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor43 = (void*)file->message_type(22);
    GetAccountInfoRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection43;
    GetAccountInfoResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor43;
    GeneratedMessageReflection_140712050* pReflection45 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetAccountInfoResponse_descriptor_, (Message_140712050* const&)Message_141E0FF30::default_instance_, (const int*)g_0000000141749CD4_14, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor45 = (void*)file->message_type(23);
    GetAccountInfoResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection45;
    GetAccountPlatformRestrictionsRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor45;
    GeneratedMessageReflection_140712050* pReflection47 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetAccountPlatformRestrictionsRequest_descriptor_, (Message_140712050* const&)Message_141E0FED8::default_instance_, (const int*)g_0000000141749CD4_15, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor47 = (void*)file->message_type(24);
    GetAccountPlatformRestrictionsRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection47;
    GetAccountPlatformRestrictionsResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor47;
    GeneratedMessageReflection_140712050* pReflection49 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetAccountPlatformRestrictionsResponse_descriptor_, (Message_140712050* const&)Message_141E0FEA8::default_instance_, (const int*)g_0000000141749CD4_16, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor49 = (void*)file->message_type(25);
    GetAccountPlatformRestrictionsResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection49;
    AccountStateNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor49;
    GeneratedMessageReflection_140712050* pReflection51 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)AccountStateNotification_descriptor_, (Message_140712050* const&)AccountStateNotification_default_instance_, (const int*)g_0000000141748AB8_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x38);
    void* pDescriptor51 = (void*)file->message_type(26);
    AccountStateNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection51;
    GameAccountStateNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor51;
    GeneratedMessageReflection_140712050* pReflection53 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GameAccountStateNotification_descriptor_, (Message_140712050* const&)GameAccountStateNotification_default_instance_, (const int*)g_0000000141748AB8_3, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x38);
    void* pDescriptor53 = (void*)file->message_type(27);
    GameAccountStateNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection53;
    GameAccountNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor53;
    GeneratedMessageReflection_140712050* pReflection55 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GameAccountNotification_descriptor_, (Message_140712050* const&)Message_141E0FEF0::default_instance_, (const int*)g_00000001417DEA48, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x40);
    void* pDescriptor55 = (void*)file->message_type(28);
    GameAccountNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection55;
    GameAccountSessionNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor55;
    GameAccountSessionNotification_reflection_ = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GameAccountSessionNotification_descriptor_, (Message_140712050* const&)Message_141E0FF38::default_instance_, (const int*)g_000000014174A138_4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
}
