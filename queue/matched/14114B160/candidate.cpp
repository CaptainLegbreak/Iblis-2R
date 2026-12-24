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
void SetPool_14114B160(const DescriptorPool_1406A2350* p) { g_0000000141E36940 = p; }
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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();   // 0x000000014114C310
// the offsets of a message's fields, and of a oneof's fields in its default instance
#define MESSAGE_FIELD_OFFSET(TYPE, FIELD) \
    static_cast<int>(reinterpret_cast<const char*>(&reinterpret_cast<const TYPE*>(16)->FIELD) - reinterpret_cast<const char*>(16))
#define DEFAULT_ONEOF_FIELD_OFFSET(ONEOF, FIELD) \
    static_cast<int>(reinterpret_cast<const char*>(&(ONEOF->FIELD)) - reinterpret_cast<const char*>(ONEOF))
// the messages' descriptors, reflections, default instances and field offsets
extern void* SendInvitationTarget_descriptor_;   // 0x0000000141E77850
extern void* g_0000000141E77808;   // 0x0000000141E77808
struct DefaultOneof_14114B160_0
{
    const void* p00;                                // 0x00
    const void* p08;                                // 0x08
    const void* p10;                                // 0x10
    const void* p18;                                // 0x18
    const void* p20;                                // 0x20
};
extern void* g_0000000141D209E0;   // 0x0000000141D209E0
extern void* SendInvitationTarget_reflection_;   // 0x0000000141E77818
extern void* SendInvitationOptions_descriptor_;   // 0x0000000141E778C8
extern void* g_0000000141D209C8;   // 0x0000000141D209C8
extern int g_00000001416DEB08[];   // 0x00000001416DEB08
extern void* SendInvitationOptions_reflection_;   // 0x0000000141E77860
extern void* AcceptInvitationOptions_descriptor_;   // 0x0000000141E777F8
extern void* g_0000000141D20A18;   // 0x0000000141D20A18
extern int g_000000014165D0F0[];   // 0x000000014165D0F0
extern void* AcceptInvitationOptions_reflection_;   // 0x0000000141E778D0
extern void* GetFriendsOptions_descriptor_;   // 0x0000000141E77898
extern void* g_0000000141D20A10;   // 0x0000000141D20A10
extern const int g_000000014165D0F0_2[];   // 0x000000014165D0F0
extern void* GetFriendsOptions_reflection_;   // 0x0000000141E77878
extern void* UserDescription_descriptor_;   // 0x0000000141E77868
extern void* UserDescription_default_instance_;   // 0x0000000141D20A08
// iblis: differs the same object, seen through the types this unit names
extern int g_000000014165C690[];   // 0x000000014165C690
extern void* UserDescription_reflection_;   // 0x0000000141E77820
extern void* ReceivedInvitation_descriptor_;   // 0x0000000141E77840
struct Message_14114F550;
struct Message_141D20A28
{
    static Message_14114F550* default_instance_;   // 0x0000000141D20A28
};
extern const int g_00000001416E7BA0[];   // 0x00000001416E7BA0
extern void* ReceivedInvitation_reflection_;   // 0x0000000141E778A8
extern void* SentInvitation_descriptor_;   // 0x0000000141E77838
extern void* SentInvitation_default_instance_;   // 0x0000000141D209F8
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001416E7748[];   // 0x00000001416E7748
extern void* SentInvitation_reflection_;   // 0x0000000141E778B0
extern void* RemovedInvitationAssignment_descriptor_;   // 0x0000000141E77830
extern void* g_0000000141D209D0;   // 0x0000000141D209D0
extern int g_000000014165D550[];   // 0x000000014165D550
extern void* RemovedInvitationAssignment_reflection_;   // 0x0000000141E77810
extern void* RemovedFriendAssignment_descriptor_;   // 0x0000000141E77828
extern void* g_0000000141D20A20;   // 0x0000000141D20A20
extern const int g_000000014165D0F0_3[];   // 0x000000014165D0F0
extern void* RemovedFriendAssignment_reflection_;   // 0x0000000141E778A0
extern void* UpdateFriendStateOptions_descriptor_;   // 0x0000000141E77858
extern void* g_0000000141D209F0;   // 0x0000000141D209F0
extern const int g_000000014165D0F0_4[];   // 0x000000014165D0F0
extern void* UpdateFriendStateOptions_reflection_;   // 0x0000000141E77888
extern void* Friend_descriptor_;   // 0x0000000141E778B8
extern void* Friend_default_instance_;   // 0x0000000141D20A00
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001416E7A58[];   // 0x00000001416E7A58
extern void* Friend_reflection_;   // 0x0000000141E77880
extern void* FriendStateAssignment_descriptor_;   // 0x0000000141E778C0
extern void* g_0000000141D209E8;   // 0x0000000141D209E8
extern const int g_00000001416E7738[];   // 0x00000001416E7738
extern void* FriendStateAssignment_reflection_;   // 0x0000000141E77800
extern void* FriendOfFriend_descriptor_;   // 0x0000000141E77848
extern void* FriendOfFriend_reflection_;   // 0x0000000141E77890
extern void* FriendOfFriend_default_instance_;   // 0x0000000141D209D8
// iblis: differs the same object, seen through the types this unit names
extern int g_0000000141660408[];   // 0x0000000141660408

__forceinline FieldOffsets<5> MakeOffsets_14114B160_0(const DefaultOneof_14114B160_0* pOneof)
{
    const int aOffsets[] = {
        DEFAULT_ONEOF_FIELD_OFFSET(pOneof, p00),
        DEFAULT_ONEOF_FIELD_OFFSET(pOneof, p08),
        DEFAULT_ONEOF_FIELD_OFFSET(pOneof, p10),
        DEFAULT_ONEOF_FIELD_OFFSET(pOneof, p18),
        DEFAULT_ONEOF_FIELD_OFFSET(pOneof, p20),
    };
    FieldOffsets<5> tOffsets;
    memcpy(tOffsets.aOffsets, aOffsets, sizeof(aOffsets));
    return tOffsets;
}

// the same table from its start: 1 plain field(s) first, as static data
extern const int g_0000000141C48D98[];   // 0x0000000141C48D98

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x000000014114B160
void sub_000000014114B160()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
    const DescriptorPool_1406A2350* pool = DescriptorPool_1406A2350::generated_pool();
    const FileDescriptor_1406A2350* file = pool->FindFileByName(ProtoName_1406A2350("bgs/low/pb/client/api/client/v2/friends_types.proto"));
#line 87 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\friends_types.pb.cc"
    GOOGLE_CHECK(file != NULL);
    SendInvitationTarget_descriptor_ = (void*)file->message_type(0);
    // the leading offsets are 0 here: the compiler keeps them in initialised data, and the image holds zeros there, so they are not known
    static const FieldOffsets<5> g_0000000141C48D9C(MakeOffsets_14114B160_0(reinterpret_cast<const DefaultOneof_14114B160_0*>(g_0000000141E77808)));
    GeneratedMessageReflection_1406A2350* pReflection1 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SendInvitationTarget_descriptor_, (Message_1406A2350* const&)g_0000000141D209E0, g_0000000141C48D98, 0x10, 0x8, -1,
        reinterpret_cast<const void* const&>(g_0000000141E77808), 0x28, 0x30);
    void* pDescriptor1 = (void*)file->message_type(1);
    SendInvitationTarget_reflection_ = pReflection1;
    SendInvitationOptions_descriptor_ = pDescriptor1;
    GeneratedMessageReflection_1406A2350* pReflection3 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SendInvitationOptions_descriptor_, (Message_1406A2350* const&)g_0000000141D209C8, (const int*)g_00000001416DEB08, 0x10, 0x8, -1, 0x38);
    void* pDescriptor3 = (void*)file->message_type(2);
    SendInvitationOptions_reflection_ = pReflection3;
    AcceptInvitationOptions_descriptor_ = pDescriptor3;
    GeneratedMessageReflection_1406A2350* pReflection5 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)AcceptInvitationOptions_descriptor_, (Message_1406A2350* const&)g_0000000141D20A18, (const int*)g_000000014165D0F0, 0x10, 0x8, -1, 0x20);
    void* pDescriptor5 = (void*)file->message_type(3);
    AcceptInvitationOptions_reflection_ = pReflection5;
    GetFriendsOptions_descriptor_ = pDescriptor5;
    GeneratedMessageReflection_1406A2350* pReflection7 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GetFriendsOptions_descriptor_, (Message_1406A2350* const&)g_0000000141D20A10, (const int*)g_000000014165D0F0_2, 0x10, 0x8, -1, 0x20);
    void* pDescriptor7 = (void*)file->message_type(4);
    GetFriendsOptions_reflection_ = pReflection7;
    UserDescription_descriptor_ = pDescriptor7;
    GeneratedMessageReflection_1406A2350* pReflection9 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)UserDescription_descriptor_, (Message_1406A2350* const&)UserDescription_default_instance_, (const int*)g_000000014165C690, 0x10, 0x8, -1, 0x30);
    void* pDescriptor9 = (void*)file->message_type(5);
    UserDescription_reflection_ = pReflection9;
    ReceivedInvitation_descriptor_ = pDescriptor9;
    GeneratedMessageReflection_1406A2350* pReflection11 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ReceivedInvitation_descriptor_, (Message_1406A2350* const&)Message_141D20A28::default_instance_, (const int*)g_00000001416E7BA0, 0x10, 0x8, -1, 0x60);
    void* pDescriptor11 = (void*)file->message_type(6);
    ReceivedInvitation_reflection_ = pReflection11;
    SentInvitation_descriptor_ = pDescriptor11;
    GeneratedMessageReflection_1406A2350* pReflection13 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SentInvitation_descriptor_, (Message_1406A2350* const&)SentInvitation_default_instance_, (const int*)g_00000001416E7748, 0x10, 0x8, -1, 0x50);
    void* pDescriptor13 = (void*)file->message_type(7);
    SentInvitation_reflection_ = pReflection13;
    RemovedInvitationAssignment_descriptor_ = pDescriptor13;
    GeneratedMessageReflection_1406A2350* pReflection15 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)RemovedInvitationAssignment_descriptor_, (Message_1406A2350* const&)g_0000000141D209D0, (const int*)g_000000014165D550, 0x10, 0x8, -1, 0x28);
    void* pDescriptor15 = (void*)file->message_type(8);
    RemovedInvitationAssignment_reflection_ = pReflection15;
    RemovedFriendAssignment_descriptor_ = pDescriptor15;
    GeneratedMessageReflection_1406A2350* pReflection17 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)RemovedFriendAssignment_descriptor_, (Message_1406A2350* const&)g_0000000141D20A20, (const int*)g_000000014165D0F0_3, 0x10, 0x8, -1, 0x20);
    void* pDescriptor17 = (void*)file->message_type(9);
    RemovedFriendAssignment_reflection_ = pReflection17;
    UpdateFriendStateOptions_descriptor_ = pDescriptor17;
    GeneratedMessageReflection_1406A2350* pReflection19 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)UpdateFriendStateOptions_descriptor_, (Message_1406A2350* const&)g_0000000141D209F0, (const int*)g_000000014165D0F0_4, 0x10, 0x8, -1, 0x30);
    void* pDescriptor19 = (void*)file->message_type(10);
    UpdateFriendStateOptions_reflection_ = pReflection19;
    Friend_descriptor_ = pDescriptor19;
    GeneratedMessageReflection_1406A2350* pReflection21 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)Friend_descriptor_, (Message_1406A2350* const&)Friend_default_instance_, (const int*)g_00000001416E7A58, 0x10, 0x8, -1, 0x58);
    void* pDescriptor21 = (void*)file->message_type(11);
    Friend_reflection_ = pReflection21;
    FriendStateAssignment_descriptor_ = pDescriptor21;
    GeneratedMessageReflection_1406A2350* pReflection23 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)FriendStateAssignment_descriptor_, (Message_1406A2350* const&)g_0000000141D209E8, (const int*)g_00000001416E7738, 0x10, 0x8, -1, 0x40);
    void* pDescriptor23 = (void*)file->message_type(12);
    FriendStateAssignment_reflection_ = pReflection23;
    FriendOfFriend_descriptor_ = pDescriptor23;
    void* pMemory = GeneratedMessageReflection_1406A2350::operator new(sizeof(GeneratedMessageReflection_1406A2350));
    if (pMemory)
        FriendOfFriend_reflection_ = new (pMemory) GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)FriendOfFriend_descriptor_, (Message_1406A2350* const&)FriendOfFriend_default_instance_, (const int*)g_0000000141660408, 0x10, 0x8, -1, 0x38);
    else
        FriendOfFriend_reflection_ = nullptr;
}
