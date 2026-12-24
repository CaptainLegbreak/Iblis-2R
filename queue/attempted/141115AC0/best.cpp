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
        reinterpret_cast<String_1400357E0*>(&message_)->append(szText, N - 1);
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
void SetPool_141115AC0(const DescriptorPool_1406A2350* p) { g_0000000141E36940 = p; }
__forceinline const DescriptorPool_1406A2350* DescriptorPool_1406A2350::generated_pool()
{
    sub_0000000140A06AA0();
    return g_0000000141E36940;
}
// MessageFactory::generated_factory()
void* sub_00000001409F0070();   // 0x00000001409F0070

struct Message_1406A2350;
extern void* g_000000014167EDC8[];   // 0x000000014167EDC8

#include <cstring>

// The offsets of a oneof's fields. The original has them in a plain static table that is filled at run time. Our compiler folds such a
// table to static data, so here a function makes the table and returns it by value.
template <int N>
struct FieldOffsets
{
    int aOffsets[N];

    FieldOffsets() {}
};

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
    // with a oneof
    __forceinline GeneratedMessageReflection_1406A2350(const Descriptor_1406A2350* const& descriptor, Message_1406A2350* const& default_instance,
                                         const int offsets[], int has_bits_offset, int unknown_fields_offset, int extensions_offset,
                                         const void* const& default_oneof_instance, int oneof_case_offset,
                                         int object_size)
    {
        void* factory = sub_00000001409F0070();
        sub_0000000140A06AA0();
        descriptor_ = descriptor;
        default_instance_ = default_instance;
        offsets_ = offsets;
        default_oneof_instance_ = default_oneof_instance;
        pVtbl = g_000000014167EDC8;
        has_bits_offset_ = has_bits_offset;
        oneof_case_offset_ = oneof_case_offset;
        unknown_fields_offset_ = unknown_fields_offset;
        extensions_offset_ = extensions_offset;
        object_size_ = object_size;
        descriptor_pool_ = g_0000000141E36940 == nullptr ? DescriptorPool_1406A2350::generated_pool() : g_0000000141E36940;
        message_factory_ = factory;
    }
    __forceinline static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// protobuf_AddDesc of the file.
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();   // 0x0000000141117700
// the offsets of a message's fields, and of a oneof's fields in its default instance
#define MESSAGE_FIELD_OFFSET(TYPE, FIELD) \
    static_cast<int>(reinterpret_cast<const char*>(&reinterpret_cast<const TYPE*>(16)->FIELD) - reinterpret_cast<const char*>(16))
#define DEFAULT_ONEOF_FIELD_OFFSET(ONEOF, FIELD) \
    static_cast<int>(reinterpret_cast<const char*>(&(ONEOF->FIELD)) - reinterpret_cast<const char*>(ONEOF))
// the messages' descriptors, reflections, default instances and field offsets
extern void* ChannelId_descriptor_;   // 0x0000000141E772F8
struct Message;
struct Message_141D207F0
{
    static Message* default_instance_;   // 0x0000000141D207F0
};
extern int g_00000001416E0D08[];   // 0x00000001416E0D08
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelId_reflection_;   // 0x0000000141E77328
extern void* UniqueChannelType_descriptor_;   // 0x0000000141E77340
extern void* UniqueChannelType_default_instance_;   // 0x0000000141D20790
extern int g_0000000141661E38[];   // 0x0000000141661E38
extern const ::google::protobuf::internal::GeneratedMessageReflection* UniqueChannelType_reflection_;   // 0x0000000141E77410
extern void* RoleAssignment_descriptor_;   // 0x0000000141E773E8
struct Message_141D20818
{
    static Message* default_instance_;   // 0x0000000141D20818
};
extern int g_000000014165D550[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* RoleAssignment_reflection_;   // 0x0000000141E773A8
extern void* AttributeAssignment_descriptor_;   // 0x0000000141E77450
struct Message_141D20808
{
    static Message* default_instance_;   // 0x0000000141D20808
};
extern const int g_000000014165D550_2[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* AttributeAssignment_reflection_;   // 0x0000000141E77400
extern void* CreateMemberOptions_descriptor_;   // 0x0000000141E77330
struct Message_141D207B8
{
    static Message* default_instance_;   // 0x0000000141D207B8
};
extern const int g_000000014165D550_3[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* CreateMemberOptions_reflection_;   // 0x0000000141E77430
extern void* Member_descriptor_;   // 0x0000000141E773F8
struct Message_141D207F8
{
    static Message* default_instance_;   // 0x0000000141D207F8
};
extern const int g_00000001416E0C58[];   // 0x00000001416E0C58
extern const ::google::protobuf::internal::GeneratedMessageReflection* Member_reflection_;   // 0x0000000141E77318
extern void* CreateChannelOptions_descriptor_;   // 0x0000000141E773E0
struct Settings_14111CD90;
struct Message_141D207C0
{
    static Settings_14111CD90* default_instance_;   // 0x0000000141D207C0
};
extern const int g_00000001416E1800[];   // 0x00000001416E1800
extern const ::google::protobuf::internal::GeneratedMessageReflection* CreateChannelOptions_reflection_;   // 0x0000000141E77370
extern void* PublicChannelType_descriptor_;   // 0x0000000141E77460
struct Message_141D207D8
{
    static void* default_instance_;   // 0x0000000141D207D8
};
extern int g_000000014165C690[];   // 0x000000014165C690
extern const ::google::protobuf::internal::GeneratedMessageReflection* PublicChannelType_reflection_;   // 0x0000000141E77398
extern void* GetPublicChannelTypesOptions_descriptor_;   // 0x0000000141E77448
struct GetPublicChannelTypesOptions;
struct Message_141D207A8
{
    static GetPublicChannelTypesOptions* default_instance_;   // 0x0000000141D207A8
};
extern int g_000000014165D0F0[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetPublicChannelTypesOptions_reflection_;   // 0x0000000141E77348
extern void* FindChannelOptions_descriptor_;   // 0x0000000141E77310
struct Message_141D20780
{
    static Message* default_instance_;   // 0x0000000141D20780
};
extern const int g_00000001416E1280[];   // 0x00000001416E1280
extern const ::google::protobuf::internal::GeneratedMessageReflection* FindChannelOptions_reflection_;   // 0x0000000141E77438
extern void* SendMessageOptions_descriptor_;   // 0x0000000141E77458
extern void* SendMessageOptions_default_instance_;   // 0x0000000141D207B0
// iblis: differs the same object, seen through the types this unit names
extern const int g_000000014165D550_4[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendMessageOptions_reflection_;   // 0x0000000141E77390
extern void* ChannelMessage_descriptor_;   // 0x0000000141E77308
struct Message_141D20810
{
    static Message* default_instance_;   // 0x0000000141D20810
};
extern int g_0000000141660CA0[];   // 0x0000000141660CA0
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelMessage_reflection_;   // 0x0000000141E77388
extern void* PublicChannelState_descriptor_;   // 0x0000000141E77300
struct Message_141D207A0
{
    static void* default_instance_;   // 0x0000000141D207A0
};
extern const int g_00000001416E0F78[];   // 0x00000001416E0F78
extern void* Channel_descriptor_;   // 0x0000000141E77440
extern const ::google::protobuf::internal::GeneratedMessageReflection* PublicChannelState_reflection_;   // 0x0000000141E773C0
extern void* g_0000000141E773C8;   // 0x0000000141E773C8
// iblis: differs the same object, seen through the types this unit names
struct DefaultOneof_141115AC0_0
{
    const void* p00;                                // 0x00
    char unk0x08[0x80];
    const void* p88;                                // 0x88
};
struct Object_141122120;
struct Message_141D20770
{
    static Object_141122120* default_instance_;   // 0x0000000141D20770
};
extern const ::google::protobuf::internal::GeneratedMessageReflection* Channel_reflection_;   // 0x0000000141E773D8
extern void* ChannelDescription_descriptor_;   // 0x0000000141E773F0
extern void* g_0000000141E77418;   // 0x0000000141E77418
// iblis: differs the same object, seen through the types this unit names
struct DefaultOneof_141115AC0_1
{
    const void* p00;                                // 0x00
    char unk0x08[0x48];
    const void* p50;                                // 0x50
};
struct D2Object140BE5870Strc;
struct Message_141D20800
{
    static D2Object140BE5870Strc* default_instance_;   // 0x0000000141D20800
};
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelDescription_reflection_;   // 0x0000000141E77378
extern void* ChannelMembershipState_descriptor_;   // 0x0000000141E77320
extern void* ChannelMembershipState_default_instance_;   // 0x0000000141D20798
// iblis: differs the same object, seen through the types this unit names
extern int g_00000001416E1460[];   // 0x00000001416E1460
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelMembershipState_reflection_;   // 0x0000000141E77408
extern void* ChannelSlot_descriptor_;   // 0x0000000141E773A0
extern void* ChannelSlot_default_instance_;   // 0x0000000141D20788
// iblis: differs the same object, seen through the types this unit names
extern int g_00000001416E1468[];   // 0x00000001416E1468
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelSlot_reflection_;   // 0x0000000141E77368
extern void* SendInvitationOptions_descriptor_;   // 0x0000000141E77468
struct Message_141124460;
struct Message_141D207D0
{
    static Message_141124460* default_instance_;   // 0x0000000141D207D0
};
extern const int g_000000014165C690_2[];   // 0x000000014165C690
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendInvitationOptions_reflection_;   // 0x0000000141E77358
extern void* MemberDescription_descriptor_;   // 0x0000000141E773B0
struct MemberDescription;
struct Message_141D207E0
{
    static MemberDescription* default_instance_;   // 0x0000000141D207E0
};
extern const int g_000000014165C690_3[];   // 0x000000014165C690
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberDescription_reflection_;   // 0x0000000141E773D0
extern void* ChannelInvitation_descriptor_;   // 0x0000000141E77350
struct D2Object140BE5890Strc;
struct Message_141D207E8
{
    static D2Object140BE5890Strc* default_instance_;   // 0x0000000141D207E8
};
extern int g_00000001416DD790[];   // 0x00000001416DD790
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelInvitation_reflection_;   // 0x0000000141E773B8
extern void* SendSuggestionOptions_descriptor_;   // 0x0000000141E77338
struct SendSuggestionOptions;
struct Message_141D207C8
{
    static SendSuggestionOptions* default_instance_;   // 0x0000000141D207C8
};
extern const int g_000000014165C690_4[];   // 0x000000014165C690
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendSuggestionOptions_reflection_;   // 0x0000000141E77420
extern void* Suggestion_descriptor_;   // 0x0000000141E77428
extern const ::google::protobuf::internal::GeneratedMessageReflection* Suggestion_reflection_;   // 0x0000000141E77360
struct Suggestion;
struct Message_141D20778
{
    static Suggestion* default_instance_;   // 0x0000000141D20778
};
extern int g_000000014165BEB8[];   // 0x000000014165BEB8

__forceinline FieldOffsets<2> MakeOffsets_141115AC0_0(const DefaultOneof_141115AC0_0* pOneof)
{
    const int aOffsets[] = {
        DEFAULT_ONEOF_FIELD_OFFSET(pOneof, p00),
        DEFAULT_ONEOF_FIELD_OFFSET(pOneof, p88),
    };
    FieldOffsets<2> tOffsets;
    memcpy(tOffsets.aOffsets, aOffsets, sizeof(aOffsets));
    return tOffsets;
}

__forceinline FieldOffsets<2> MakeOffsets_141115AC0_1(const DefaultOneof_141115AC0_1* pOneof)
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
extern const int g_0000000141C48D50[];   // 0x0000000141C48D50

// the same table from its start: 6 plain field(s) first, as static data
extern const int g_0000000141C48D78[];   // 0x0000000141C48D78

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x0000000141115AC0
void sub_0000000141115AC0()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
    const DescriptorPool_1406A2350* pool = DescriptorPool_1406A2350::generated_pool();
    const FileDescriptor_1406A2350* file = pool->FindFileByName(ProtoName_1406A2350("bgs/low/pb/client/api/client/v2/channel_types.proto"));
#line 112 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\channel_types.pb.cc"
    GOOGLE_CHECK(file != NULL);
    ChannelId_descriptor_ = (void*)file->message_type(0);
    GeneratedMessageReflection_1406A2350* pReflection1 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ChannelId_descriptor_, (Message_1406A2350* const&)Message_141D207F0::default_instance_, (const int*)g_00000001416E0D08, 0x10, 0x8, -1, 0x28);
    void* pDescriptor1 = (void*)file->message_type(1);
    ChannelId_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection1;
    UniqueChannelType_descriptor_ = pDescriptor1;
    GeneratedMessageReflection_1406A2350* pReflection3 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)UniqueChannelType_descriptor_, (Message_1406A2350* const&)UniqueChannelType_default_instance_, (const int*)g_0000000141661E38, 0x10, 0x8, -1, 0x28);
    void* pDescriptor3 = (void*)file->message_type(2);
    UniqueChannelType_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection3;
    RoleAssignment_descriptor_ = pDescriptor3;
    GeneratedMessageReflection_1406A2350* pReflection5 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)RoleAssignment_descriptor_, (Message_1406A2350* const&)Message_141D20818::default_instance_, (const int*)g_000000014165D550, 0x10, 0x8, -1, 0x38);
    void* pDescriptor5 = (void*)file->message_type(3);
    RoleAssignment_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection5;
    AttributeAssignment_descriptor_ = pDescriptor5;
    GeneratedMessageReflection_1406A2350* pReflection7 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)AttributeAssignment_descriptor_, (Message_1406A2350* const&)Message_141D20808::default_instance_, (const int*)g_000000014165D550_2, 0x10, 0x8, -1, 0x38);
    void* pDescriptor7 = (void*)file->message_type(4);
    AttributeAssignment_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection7;
    CreateMemberOptions_descriptor_ = pDescriptor7;
    GeneratedMessageReflection_1406A2350* pReflection9 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)CreateMemberOptions_descriptor_, (Message_1406A2350* const&)Message_141D207B8::default_instance_, (const int*)g_000000014165D550_3, 0x10, 0x8, -1, 0x38);
    void* pDescriptor9 = (void*)file->message_type(5);
    CreateMemberOptions_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection9;
    Member_descriptor_ = pDescriptor9;
    GeneratedMessageReflection_1406A2350* pReflection11 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)Member_descriptor_, (Message_1406A2350* const&)Message_141D207F8::default_instance_, (const int*)g_00000001416E0C58, 0x10, 0x8, -1, 0x68);
    void* pDescriptor11 = (void*)file->message_type(6);
    Member_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection11;
    CreateChannelOptions_descriptor_ = pDescriptor11;
    GeneratedMessageReflection_1406A2350* pReflection13 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)CreateChannelOptions_descriptor_, (Message_1406A2350* const&)Message_141D207C0::default_instance_, (const int*)g_00000001416E1800, 0x10, 0x8, -1, 0x50);
    void* pDescriptor13 = (void*)file->message_type(7);
    CreateChannelOptions_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection13;
    PublicChannelType_descriptor_ = pDescriptor13;
    GeneratedMessageReflection_1406A2350* pReflection15 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)PublicChannelType_descriptor_, (Message_1406A2350* const&)Message_141D207D8::default_instance_, (const int*)g_000000014165C690, 0x10, 0x8, -1, 0x30);
    void* pDescriptor15 = (void*)file->message_type(8);
    PublicChannelType_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection15;
    GetPublicChannelTypesOptions_descriptor_ = pDescriptor15;
    GeneratedMessageReflection_1406A2350* pReflection17 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetPublicChannelTypesOptions_descriptor_, (Message_1406A2350* const&)Message_141D207A8::default_instance_, (const int*)g_000000014165D0F0, 0x10, 0x8, -1, 0x20);
    void* pDescriptor17 = (void*)file->message_type(9);
    GetPublicChannelTypesOptions_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection17;
    FindChannelOptions_descriptor_ = pDescriptor17;
    GeneratedMessageReflection_1406A2350* pReflection19 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)FindChannelOptions_descriptor_, (Message_1406A2350* const&)Message_141D20780::default_instance_, (const int*)g_00000001416E1280, 0x10, 0x8, -1, 0x60);
    void* pDescriptor19 = (void*)file->message_type(10);
    FindChannelOptions_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection19;
    SendMessageOptions_descriptor_ = pDescriptor19;
    GeneratedMessageReflection_1406A2350* pReflection21 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SendMessageOptions_descriptor_, (Message_1406A2350* const&)SendMessageOptions_default_instance_, (const int*)g_000000014165D550_4, 0x10, 0x8, -1, 0x38);
    void* pDescriptor21 = (void*)file->message_type(11);
    SendMessageOptions_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection21;
    ChannelMessage_descriptor_ = pDescriptor21;
    GeneratedMessageReflection_1406A2350* pReflection23 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ChannelMessage_descriptor_, (Message_1406A2350* const&)Message_141D20810::default_instance_, (const int*)g_0000000141660CA0, 0x10, 0x8, -1, 0x48);
    void* pDescriptor23 = (void*)file->message_type(12);
    ChannelMessage_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection23;
    PublicChannelState_descriptor_ = pDescriptor23;
    GeneratedMessageReflection_1406A2350* pReflection25 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)PublicChannelState_descriptor_, (Message_1406A2350* const&)Message_141D207A0::default_instance_, (const int*)g_00000001416E0F78, 0x10, 0x8, -1, 0x58);
    Channel_descriptor_ = (void*)file->message_type(13);
    PublicChannelState_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection25;
    // the leading offsets are 0 here: the compiler keeps them in initialised data, and the image holds zeros there, so they are not known
    static const FieldOffsets<2> g_0000000141C48D70(MakeOffsets_141115AC0_0(reinterpret_cast<const DefaultOneof_141115AC0_0*>(g_0000000141E773C8)));
    GeneratedMessageReflection_1406A2350* pReflection27 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)Channel_descriptor_, (Message_1406A2350* const&)Message_141D20770::default_instance_, g_0000000141C48D50, 0x10, 0x8, -1,
        reinterpret_cast<const void* const&>(g_0000000141E773C8), 0x90, 0x98);
    void* pDescriptor27 = (void*)file->message_type(14);
    Channel_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection27;
    ChannelDescription_descriptor_ = pDescriptor27;
    // the leading offsets are 0 here: the compiler keeps them in initialised data, and the image holds zeros there, so they are not known
    static const FieldOffsets<2> g_0000000141C48D90(MakeOffsets_141115AC0_1(reinterpret_cast<const DefaultOneof_141115AC0_1*>(g_0000000141E77418)));
    GeneratedMessageReflection_1406A2350* pReflection29 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ChannelDescription_descriptor_, (Message_1406A2350* const&)Message_141D20800::default_instance_, g_0000000141C48D78, 0x10, 0x8, -1,
        reinterpret_cast<const void* const&>(g_0000000141E77418), 0x58, 0x60);
    void* pDescriptor29 = (void*)file->message_type(15);
    ChannelDescription_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection29;
    ChannelMembershipState_descriptor_ = pDescriptor29;
    GeneratedMessageReflection_1406A2350* pReflection31 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ChannelMembershipState_descriptor_, (Message_1406A2350* const&)ChannelMembershipState_default_instance_, (const int*)g_00000001416E1460, 0x10, 0x8, -1, 0x48);
    void* pDescriptor31 = (void*)file->message_type(16);
    ChannelMembershipState_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection31;
    ChannelSlot_descriptor_ = pDescriptor31;
    GeneratedMessageReflection_1406A2350* pReflection33 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ChannelSlot_descriptor_, (Message_1406A2350* const&)ChannelSlot_default_instance_, (const int*)g_00000001416E1468, 0x10, 0x8, -1, 0x20);
    void* pDescriptor33 = (void*)file->message_type(17);
    ChannelSlot_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection33;
    SendInvitationOptions_descriptor_ = pDescriptor33;
    GeneratedMessageReflection_1406A2350* pReflection35 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SendInvitationOptions_descriptor_, (Message_1406A2350* const&)Message_141D207D0::default_instance_, (const int*)g_000000014165C690_2, 0x10, 0x8, -1, 0x30);
    void* pDescriptor35 = (void*)file->message_type(18);
    SendInvitationOptions_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection35;
    MemberDescription_descriptor_ = pDescriptor35;
    GeneratedMessageReflection_1406A2350* pReflection37 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)MemberDescription_descriptor_, (Message_1406A2350* const&)Message_141D207E0::default_instance_, (const int*)g_000000014165C690_3, 0x10, 0x8, -1, 0x30);
    void* pDescriptor37 = (void*)file->message_type(19);
    MemberDescription_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection37;
    ChannelInvitation_descriptor_ = pDescriptor37;
    GeneratedMessageReflection_1406A2350* pReflection39 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ChannelInvitation_descriptor_, (Message_1406A2350* const&)Message_141D207E8::default_instance_, (const int*)g_00000001416DD790, 0x10, 0x8, -1, 0x50);
    void* pDescriptor39 = (void*)file->message_type(20);
    ChannelInvitation_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection39;
    SendSuggestionOptions_descriptor_ = pDescriptor39;
    GeneratedMessageReflection_1406A2350* pReflection41 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SendSuggestionOptions_descriptor_, (Message_1406A2350* const&)Message_141D207C8::default_instance_, (const int*)g_000000014165C690_4, 0x10, 0x8, -1, 0x30);
    void* pDescriptor41 = (void*)file->message_type(21);
    SendSuggestionOptions_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection41;
    Suggestion_descriptor_ = pDescriptor41;
    Suggestion_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)Suggestion_descriptor_, (Message_1406A2350* const&)Message_141D20778::default_instance_, (const int*)g_000000014165BEB8, 0x10, 0x8, -1, 0x38);
}
