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
struct String_140035890
{
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
};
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
        reinterpret_cast<String_140035890*>(&message_)->append(szText, N - 1);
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
void SetPool_14119A180(const DescriptorPool_140712050* p) { g_0000000141F25BB0 = p; }
__forceinline const DescriptorPool_140712050* DescriptorPool_140712050::generated_pool()
{
    sub_0000000140A80830();
    return g_0000000141F25BB0;
}
// MessageFactory::generated_factory()
void* sub_0000000140A69D80();   // 0x0000000140A69D80

struct Message_140712050;
extern void* g_000000014176BFB8[];   // 0x000000014176BFB8

#include <cstring>

// The offsets of a oneof's fields. The original has them in a plain static table that is filled at run time. Our compiler folds such a
// table to static data, so here a function makes the table and returns it by value.
template <int N>
struct FieldOffsets
{
    int aOffsets[N];

    FieldOffsets() {}
};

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
    // with a oneof
    __forceinline GeneratedMessageReflection_140712050(const Descriptor_140712050* const& descriptor, Message_140712050* const& default_instance,
                                         const int offsets[], int has_bits_offset, int unknown_fields_offset, int extensions_offset,
                                         const void* const& default_oneof_instance, int oneof_case_offset,
                                         int object_size)
    {
        void* factory = sub_0000000140A69D80();
        sub_0000000140A80830();
        descriptor_ = descriptor;
        default_instance_ = default_instance;
        offsets_ = offsets;
        default_oneof_instance_ = default_oneof_instance;
        pVtbl = g_000000014176BFB8;
        has_bits_offset_ = has_bits_offset;
        oneof_case_offset_ = oneof_case_offset;
        unknown_fields_offset_ = unknown_fields_offset;
        extensions_offset_ = extensions_offset;
        object_size_ = object_size;
        descriptor_pool_ = g_0000000141F25BB0 == nullptr ? DescriptorPool_140712050::generated_pool() : g_0000000141F25BB0;
        message_factory_ = factory;
    }
    __forceinline static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// protobuf_AddDesc of the file.
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();   // 0x000000014119BDC0
// the offsets of a message's fields, and of a oneof's fields in its default instance
#define MESSAGE_FIELD_OFFSET(TYPE, FIELD) \
    static_cast<int>(reinterpret_cast<const char*>(&reinterpret_cast<const TYPE*>(16)->FIELD) - reinterpret_cast<const char*>(16))
#define DEFAULT_ONEOF_FIELD_OFFSET(ONEOF, FIELD) \
    static_cast<int>(reinterpret_cast<const char*>(&(ONEOF->FIELD)) - reinterpret_cast<const char*>(ONEOF))
// the messages' descriptors, reflections, default instances and field offsets
extern void* ChannelId_descriptor_;   // 0x0000000141F66568
struct Message;
struct Message_141E0F9B8
{
    static Message* default_instance_;   // 0x0000000141E0F9B8
};
extern int g_00000001417CE558[];   // 0x00000001417CE558
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelId_reflection_;   // 0x0000000141F66598
extern void* UniqueChannelType_descriptor_;   // 0x0000000141F665B0
extern void* UniqueChannelType_default_instance_;   // 0x0000000141E0FA00
extern int g_000000014174E950[];   // 0x000000014174E950
extern const ::google::protobuf::internal::GeneratedMessageReflection* UniqueChannelType_reflection_;   // 0x0000000141F66680
extern void* RoleAssignment_descriptor_;   // 0x0000000141F66658
struct Message_141E0F9C8
{
    static Message* default_instance_;   // 0x0000000141E0F9C8
};
extern int g_000000014174A138[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* RoleAssignment_reflection_;   // 0x0000000141F66618
extern void* AttributeAssignment_descriptor_;   // 0x0000000141F666C0
struct Message_141E0F9D8
{
    static Message* default_instance_;   // 0x0000000141E0F9D8
};
extern const int g_000000014174A138_2[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* AttributeAssignment_reflection_;   // 0x0000000141F66670
extern void* CreateMemberOptions_descriptor_;   // 0x0000000141F665A0
struct Message_141E0FA38
{
    static Message* default_instance_;   // 0x0000000141E0FA38
};
extern const int g_000000014174A138_3[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* CreateMemberOptions_reflection_;   // 0x0000000141F666A0
extern void* Member_descriptor_;   // 0x0000000141F66668
struct Message_141E0F9B0
{
    static Message* default_instance_;   // 0x0000000141E0F9B0
};
extern const int g_00000001417CE2E0[];   // 0x00000001417CE2E0
extern const ::google::protobuf::internal::GeneratedMessageReflection* Member_reflection_;   // 0x0000000141F66588
extern void* CreateChannelOptions_descriptor_;   // 0x0000000141F66650
struct Settings_1411A1450;
struct Message_141E0FA20
{
    static Settings_1411A1450* default_instance_;   // 0x0000000141E0FA20
};
extern const int g_00000001417CEB88[];   // 0x00000001417CEB88
extern const ::google::protobuf::internal::GeneratedMessageReflection* CreateChannelOptions_reflection_;   // 0x0000000141F665E0
extern void* PublicChannelType_descriptor_;   // 0x0000000141F666D0
struct Message_141E0F998
{
    static void* default_instance_;   // 0x0000000141E0F998
};
extern int g_0000000141749290[];   // 0x0000000141749290
extern const ::google::protobuf::internal::GeneratedMessageReflection* PublicChannelType_reflection_;   // 0x0000000141F66608
extern void* GetPublicChannelTypesOptions_descriptor_;   // 0x0000000141F666B8
struct GetPublicChannelTypesOptions;
struct Message_141E0FA30
{
    static GetPublicChannelTypesOptions* default_instance_;   // 0x0000000141E0FA30
};
extern int g_0000000141749CD4[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetPublicChannelTypesOptions_reflection_;   // 0x0000000141F665B8
extern void* FindChannelOptions_descriptor_;   // 0x0000000141F66580
struct Message_141E0FA08
{
    static Message* default_instance_;   // 0x0000000141E0FA08
};
extern const int g_00000001417CE7E0[];   // 0x00000001417CE7E0
extern const ::google::protobuf::internal::GeneratedMessageReflection* FindChannelOptions_reflection_;   // 0x0000000141F666A8
extern void* SendMessageOptions_descriptor_;   // 0x0000000141F666C8
extern void* SendMessageOptions_default_instance_;   // 0x0000000141E0FA10
// iblis: differs the same object, seen through the types this unit names
extern const int g_000000014174A138_4[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendMessageOptions_reflection_;   // 0x0000000141F66600
extern void* ChannelMessage_descriptor_;   // 0x0000000141F66578
struct Message_141E0F9D0
{
    static Message* default_instance_;   // 0x0000000141E0F9D0
};
extern int g_000000014174D860[];   // 0x000000014174D860
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelMessage_reflection_;   // 0x0000000141F665F8
extern void* PublicChannelState_descriptor_;   // 0x0000000141F66570
struct Message_141E0FA28
{
    static void* default_instance_;   // 0x0000000141E0FA28
};
extern const int g_00000001417CE698[];   // 0x00000001417CE698
extern void* Channel_descriptor_;   // 0x0000000141F666B0
extern const ::google::protobuf::internal::GeneratedMessageReflection* PublicChannelState_reflection_;   // 0x0000000141F66630
extern void* g_0000000141F66638;   // 0x0000000141F66638
// iblis: differs the same object, seen through the types this unit names
struct DefaultOneof_14119A180_0
{
    const void* p00;                                // 0x00
    char unk0x08[0x80];
    const void* p88;                                // 0x88
};
struct Object_1411A67E0;
struct Message_141E0F9E0
{
    static Object_1411A67E0* default_instance_;   // 0x0000000141E0F9E0
};
extern const ::google::protobuf::internal::GeneratedMessageReflection* Channel_reflection_;   // 0x0000000141F66648
extern void* ChannelDescription_descriptor_;   // 0x0000000141F66660
extern void* g_0000000141F66688;   // 0x0000000141F66688
// iblis: differs the same object, seen through the types this unit names
struct DefaultOneof_14119A180_1
{
    const void* p00;                                // 0x00
    char unk0x08[0x48];
    const void* p50;                                // 0x50
};
struct D2Object140C60C80Strc;
struct Message_141E0F9C0
{
    static D2Object140C60C80Strc* default_instance_;   // 0x0000000141E0F9C0
};
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelDescription_reflection_;   // 0x0000000141F665E8
extern void* ChannelMembershipState_descriptor_;   // 0x0000000141F66590
extern void* ChannelMembershipState_default_instance_;   // 0x0000000141E0F9F8
// iblis: differs the same object, seen through the types this unit names
extern int g_00000001417CE7D8[];   // 0x00000001417CE7D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelMembershipState_reflection_;   // 0x0000000141F66678
extern void* ChannelSlot_descriptor_;   // 0x0000000141F66610
extern void* ChannelSlot_default_instance_;   // 0x0000000141E0F9F0
// iblis: differs the same object, seen through the types this unit names
extern int g_00000001417CEE98[];   // 0x00000001417CEE98
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelSlot_reflection_;   // 0x0000000141F665D8
extern void* SendInvitationOptions_descriptor_;   // 0x0000000141F666D8
struct Message_1411A8B20;
struct Message_141E0FA40
{
    static Message_1411A8B20* default_instance_;   // 0x0000000141E0FA40
};
extern const int g_0000000141749290_2[];   // 0x0000000141749290
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendInvitationOptions_reflection_;   // 0x0000000141F665C8
extern void* MemberDescription_descriptor_;   // 0x0000000141F66620
struct MemberDescription;
struct Message_141E0F9A0
{
    static MemberDescription* default_instance_;   // 0x0000000141E0F9A0
};
extern const int g_0000000141749290_3[];   // 0x0000000141749290
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberDescription_reflection_;   // 0x0000000141F66640
extern void* ChannelInvitation_descriptor_;   // 0x0000000141F665C0
struct D2Object140C60CA0Strc;
struct Message_141E0F9A8
{
    static D2Object140C60CA0Strc* default_instance_;   // 0x0000000141E0F9A8
};
extern int g_00000001417CABA8[];   // 0x00000001417CABA8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelInvitation_reflection_;   // 0x0000000141F66628
extern void* SendSuggestionOptions_descriptor_;   // 0x0000000141F665A8
struct SendSuggestionOptions;
struct Message_141E0FA18
{
    static SendSuggestionOptions* default_instance_;   // 0x0000000141E0FA18
};
extern const int g_0000000141749290_4[];   // 0x0000000141749290
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendSuggestionOptions_reflection_;   // 0x0000000141F66690
extern void* Suggestion_descriptor_;   // 0x0000000141F66698
extern const ::google::protobuf::internal::GeneratedMessageReflection* Suggestion_reflection_;   // 0x0000000141F665D0
struct Suggestion;
struct Message_141E0F9E8
{
    static Suggestion* default_instance_;   // 0x0000000141E0F9E8
};
extern int g_0000000141748AB8[];   // 0x0000000141748AB8

__forceinline FieldOffsets<2> MakeOffsets_14119A180_0(const DefaultOneof_14119A180_0* pOneof)
{
    const int aOffsets[] = {
        DEFAULT_ONEOF_FIELD_OFFSET(pOneof, p00),
        DEFAULT_ONEOF_FIELD_OFFSET(pOneof, p88),
    };
    FieldOffsets<2> tOffsets;
    memcpy(tOffsets.aOffsets, aOffsets, sizeof(aOffsets));
    return tOffsets;
}

__forceinline FieldOffsets<2> MakeOffsets_14119A180_1(const DefaultOneof_14119A180_1* pOneof)
{
    const int aOffsets[] = {
        DEFAULT_ONEOF_FIELD_OFFSET(pOneof, p00),
        DEFAULT_ONEOF_FIELD_OFFSET(pOneof, p50),
    };
    FieldOffsets<2> tOffsets;
    memcpy(tOffsets.aOffsets, aOffsets, sizeof(aOffsets));
    return tOffsets;
}

// the same table from its start: 8 plain field(s) first, as static data
extern const int g_0000000141D37F40[];   // 0x0000000141D37F40

// the same table from its start: 6 plain field(s) first, as static data
extern const int g_0000000141D37F68[];   // 0x0000000141D37F68

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x000000014119A180
void sub_000000014119A180()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
    const DescriptorPool_140712050* pool = DescriptorPool_140712050::generated_pool();
    const FileDescriptor_140712050* file = pool->FindFileByName(ProtoName_140712050("bgs/low/pb/client/api/client/v2/channel_types.proto"));
#line 112 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\channel_types.pb.cc"
    GOOGLE_CHECK(file != NULL);
    ChannelId_descriptor_ = (void*)file->message_type(0);
    GeneratedMessageReflection_140712050* pReflection1 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)ChannelId_descriptor_, (Message_140712050* const&)Message_141E0F9B8::default_instance_, (const int*)g_00000001417CE558, 0x10, 0x8, -1, 0x28);
    void* pDescriptor1 = (void*)file->message_type(1);
    ChannelId_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection1;
    UniqueChannelType_descriptor_ = pDescriptor1;
    GeneratedMessageReflection_140712050* pReflection3 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)UniqueChannelType_descriptor_, (Message_140712050* const&)UniqueChannelType_default_instance_, (const int*)g_000000014174E950, 0x10, 0x8, -1, 0x28);
    void* pDescriptor3 = (void*)file->message_type(2);
    UniqueChannelType_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection3;
    RoleAssignment_descriptor_ = pDescriptor3;
    GeneratedMessageReflection_140712050* pReflection5 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)RoleAssignment_descriptor_, (Message_140712050* const&)Message_141E0F9C8::default_instance_, (const int*)g_000000014174A138, 0x10, 0x8, -1, 0x38);
    void* pDescriptor5 = (void*)file->message_type(3);
    RoleAssignment_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection5;
    AttributeAssignment_descriptor_ = pDescriptor5;
    GeneratedMessageReflection_140712050* pReflection7 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)AttributeAssignment_descriptor_, (Message_140712050* const&)Message_141E0F9D8::default_instance_, (const int*)g_000000014174A138_2, 0x10, 0x8, -1, 0x38);
    void* pDescriptor7 = (void*)file->message_type(4);
    AttributeAssignment_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection7;
    CreateMemberOptions_descriptor_ = pDescriptor7;
    GeneratedMessageReflection_140712050* pReflection9 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)CreateMemberOptions_descriptor_, (Message_140712050* const&)Message_141E0FA38::default_instance_, (const int*)g_000000014174A138_3, 0x10, 0x8, -1, 0x38);
    void* pDescriptor9 = (void*)file->message_type(5);
    CreateMemberOptions_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection9;
    Member_descriptor_ = pDescriptor9;
    GeneratedMessageReflection_140712050* pReflection11 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)Member_descriptor_, (Message_140712050* const&)Message_141E0F9B0::default_instance_, (const int*)g_00000001417CE2E0, 0x10, 0x8, -1, 0x68);
    void* pDescriptor11 = (void*)file->message_type(6);
    Member_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection11;
    CreateChannelOptions_descriptor_ = pDescriptor11;
    GeneratedMessageReflection_140712050* pReflection13 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)CreateChannelOptions_descriptor_, (Message_140712050* const&)Message_141E0FA20::default_instance_, (const int*)g_00000001417CEB88, 0x10, 0x8, -1, 0x50);
    void* pDescriptor13 = (void*)file->message_type(7);
    CreateChannelOptions_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection13;
    PublicChannelType_descriptor_ = pDescriptor13;
    GeneratedMessageReflection_140712050* pReflection15 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)PublicChannelType_descriptor_, (Message_140712050* const&)Message_141E0F998::default_instance_, (const int*)g_0000000141749290, 0x10, 0x8, -1, 0x30);
    void* pDescriptor15 = (void*)file->message_type(8);
    PublicChannelType_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection15;
    GetPublicChannelTypesOptions_descriptor_ = pDescriptor15;
    GeneratedMessageReflection_140712050* pReflection17 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetPublicChannelTypesOptions_descriptor_, (Message_140712050* const&)Message_141E0FA30::default_instance_, (const int*)g_0000000141749CD4, 0x10, 0x8, -1, 0x20);
    void* pDescriptor17 = (void*)file->message_type(9);
    GetPublicChannelTypesOptions_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection17;
    FindChannelOptions_descriptor_ = pDescriptor17;
    GeneratedMessageReflection_140712050* pReflection19 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)FindChannelOptions_descriptor_, (Message_140712050* const&)Message_141E0FA08::default_instance_, (const int*)g_00000001417CE7E0, 0x10, 0x8, -1, 0x60);
    void* pDescriptor19 = (void*)file->message_type(10);
    FindChannelOptions_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection19;
    SendMessageOptions_descriptor_ = pDescriptor19;
    GeneratedMessageReflection_140712050* pReflection21 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SendMessageOptions_descriptor_, (Message_140712050* const&)SendMessageOptions_default_instance_, (const int*)g_000000014174A138_4, 0x10, 0x8, -1, 0x38);
    void* pDescriptor21 = (void*)file->message_type(11);
    SendMessageOptions_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection21;
    ChannelMessage_descriptor_ = pDescriptor21;
    GeneratedMessageReflection_140712050* pReflection23 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)ChannelMessage_descriptor_, (Message_140712050* const&)Message_141E0F9D0::default_instance_, (const int*)g_000000014174D860, 0x10, 0x8, -1, 0x48);
    void* pDescriptor23 = (void*)file->message_type(12);
    ChannelMessage_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection23;
    PublicChannelState_descriptor_ = pDescriptor23;
    GeneratedMessageReflection_140712050* pReflection25 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)PublicChannelState_descriptor_, (Message_140712050* const&)Message_141E0FA28::default_instance_, (const int*)g_00000001417CE698, 0x10, 0x8, -1, 0x58);
    Channel_descriptor_ = (void*)file->message_type(13);
    PublicChannelState_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection25;
    // the leading offsets are 0 here: the compiler keeps them in initialised data, and the image holds zeros there, so they are not known
    static const FieldOffsets<2> g_0000000141D37F60(MakeOffsets_14119A180_0(reinterpret_cast<const DefaultOneof_14119A180_0*>(g_0000000141F66638)));
    GeneratedMessageReflection_140712050* pReflection27 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)Channel_descriptor_, (Message_140712050* const&)Message_141E0F9E0::default_instance_, g_0000000141D37F40, 0x10, 0x8, -1,
        reinterpret_cast<const void* const&>(g_0000000141F66638), 0x90, 0x98);
    void* pDescriptor27 = (void*)file->message_type(14);
    Channel_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection27;
    ChannelDescription_descriptor_ = pDescriptor27;
    // the leading offsets are 0 here: the compiler keeps them in initialised data, and the image holds zeros there, so they are not known
    static const FieldOffsets<2> g_0000000141D37F80(MakeOffsets_14119A180_1(reinterpret_cast<const DefaultOneof_14119A180_1*>(g_0000000141F66688)));
    GeneratedMessageReflection_140712050* pReflection29 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)ChannelDescription_descriptor_, (Message_140712050* const&)Message_141E0F9C0::default_instance_, g_0000000141D37F68, 0x10, 0x8, -1,
        reinterpret_cast<const void* const&>(g_0000000141F66688), 0x58, 0x60);
    void* pDescriptor29 = (void*)file->message_type(15);
    ChannelDescription_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection29;
    ChannelMembershipState_descriptor_ = pDescriptor29;
    GeneratedMessageReflection_140712050* pReflection31 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)ChannelMembershipState_descriptor_, (Message_140712050* const&)ChannelMembershipState_default_instance_, (const int*)g_00000001417CE7D8, 0x10, 0x8, -1, 0x48);
    void* pDescriptor31 = (void*)file->message_type(16);
    ChannelMembershipState_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection31;
    ChannelSlot_descriptor_ = pDescriptor31;
    GeneratedMessageReflection_140712050* pReflection33 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)ChannelSlot_descriptor_, (Message_140712050* const&)ChannelSlot_default_instance_, (const int*)g_00000001417CEE98, 0x10, 0x8, -1, 0x20);
    void* pDescriptor33 = (void*)file->message_type(17);
    ChannelSlot_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection33;
    SendInvitationOptions_descriptor_ = pDescriptor33;
    GeneratedMessageReflection_140712050* pReflection35 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SendInvitationOptions_descriptor_, (Message_140712050* const&)Message_141E0FA40::default_instance_, (const int*)g_0000000141749290_2, 0x10, 0x8, -1, 0x30);
    void* pDescriptor35 = (void*)file->message_type(18);
    SendInvitationOptions_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection35;
    MemberDescription_descriptor_ = pDescriptor35;
    GeneratedMessageReflection_140712050* pReflection37 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)MemberDescription_descriptor_, (Message_140712050* const&)Message_141E0F9A0::default_instance_, (const int*)g_0000000141749290_3, 0x10, 0x8, -1, 0x30);
    void* pDescriptor37 = (void*)file->message_type(19);
    MemberDescription_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection37;
    ChannelInvitation_descriptor_ = pDescriptor37;
    GeneratedMessageReflection_140712050* pReflection39 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)ChannelInvitation_descriptor_, (Message_140712050* const&)Message_141E0F9A8::default_instance_, (const int*)g_00000001417CABA8, 0x10, 0x8, -1, 0x50);
    void* pDescriptor39 = (void*)file->message_type(20);
    ChannelInvitation_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection39;
    SendSuggestionOptions_descriptor_ = pDescriptor39;
    GeneratedMessageReflection_140712050* pReflection41 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SendSuggestionOptions_descriptor_, (Message_140712050* const&)Message_141E0FA18::default_instance_, (const int*)g_0000000141749290_4, 0x10, 0x8, -1, 0x30);
    void* pDescriptor41 = (void*)file->message_type(21);
    SendSuggestionOptions_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection41;
    Suggestion_descriptor_ = pDescriptor41;
    Suggestion_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)Suggestion_descriptor_, (Message_140712050* const&)Message_141E0F9E8::default_instance_, (const int*)g_0000000141748AB8, 0x10, 0x8, -1, 0x38);
}
