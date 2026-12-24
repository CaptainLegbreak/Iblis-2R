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
void SetPool_1411CF930(const DescriptorPool_140712050* p) { g_0000000141F25BB0 = p; }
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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();   // 0x00000001411D0AE0
// the offsets of a message's fields, and of a oneof's fields in its default instance
#define MESSAGE_FIELD_OFFSET(TYPE, FIELD) \
    static_cast<int>(reinterpret_cast<const char*>(&reinterpret_cast<const TYPE*>(16)->FIELD) - reinterpret_cast<const char*>(16))
#define DEFAULT_ONEOF_FIELD_OFFSET(ONEOF, FIELD) \
    static_cast<int>(reinterpret_cast<const char*>(&(ONEOF->FIELD)) - reinterpret_cast<const char*>(ONEOF))
// the messages' descriptors, reflections, default instances and field offsets
extern void* SendInvitationTarget_descriptor_;   // 0x0000000141F66AC0
extern void* g_0000000141F66A78;   // 0x0000000141F66A78
struct DefaultOneof_1411CF930_0
{
    const void* p00;                                // 0x00
    const void* p08;                                // 0x08
    const void* p10;                                // 0x10
    const void* p18;                                // 0x18
    const void* p20;                                // 0x20
};
extern void* g_0000000141E0FBF8;   // 0x0000000141E0FBF8
extern void* SendInvitationTarget_reflection_;   // 0x0000000141F66A88
extern void* SendInvitationOptions_descriptor_;   // 0x0000000141F66B38
extern void* g_0000000141E0FC18;   // 0x0000000141E0FC18
extern int g_00000001417CBBF8[];   // 0x00000001417CBBF8
extern void* SendInvitationOptions_reflection_;   // 0x0000000141F66AD0
extern void* AcceptInvitationOptions_descriptor_;   // 0x0000000141F66A68
extern void* g_0000000141E0FC08;   // 0x0000000141E0FC08
extern int g_0000000141749CD4[];   // 0x0000000141749CD4
extern void* AcceptInvitationOptions_reflection_;   // 0x0000000141F66B40
extern void* GetFriendsOptions_descriptor_;   // 0x0000000141F66B08
extern void* g_0000000141E0FC48;   // 0x0000000141E0FC48
extern const int g_0000000141749CD4_2[];   // 0x0000000141749CD4
extern void* GetFriendsOptions_reflection_;   // 0x0000000141F66AE8
extern void* UserDescription_descriptor_;   // 0x0000000141F66AD8
extern void* UserDescription_default_instance_;   // 0x0000000141E0FC00
// iblis: differs the same object, seen through the types this unit names
extern int g_0000000141749290[];   // 0x0000000141749290
extern void* UserDescription_reflection_;   // 0x0000000141F66A90
extern void* ReceivedInvitation_descriptor_;   // 0x0000000141F66AB0
struct Message_1411D3D20;
struct Message_141E0FBF0
{
    static Message_1411D3D20* default_instance_;   // 0x0000000141E0FBF0
};
extern const int g_00000001417D5058[];   // 0x00000001417D5058
extern void* ReceivedInvitation_reflection_;   // 0x0000000141F66B18
extern void* SentInvitation_descriptor_;   // 0x0000000141F66AA8
extern void* SentInvitation_default_instance_;   // 0x0000000141E0FC40
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001417D4F10[];   // 0x00000001417D4F10
extern void* SentInvitation_reflection_;   // 0x0000000141F66B20
extern void* RemovedInvitationAssignment_descriptor_;   // 0x0000000141F66AA0
extern void* g_0000000141E0FC10;   // 0x0000000141E0FC10
extern int g_000000014174A138[];   // 0x000000014174A138
extern void* RemovedInvitationAssignment_reflection_;   // 0x0000000141F66A80
extern void* RemovedFriendAssignment_descriptor_;   // 0x0000000141F66A98
extern void* g_0000000141E0FC30;   // 0x0000000141E0FC30
extern const int g_0000000141749CD4_3[];   // 0x0000000141749CD4
extern void* RemovedFriendAssignment_reflection_;   // 0x0000000141F66B10
extern void* UpdateFriendStateOptions_descriptor_;   // 0x0000000141F66AC8
extern void* g_0000000141E0FC38;   // 0x0000000141E0FC38
extern const int g_0000000141749CD4_4[];   // 0x0000000141749CD4
extern void* UpdateFriendStateOptions_reflection_;   // 0x0000000141F66AF8
extern void* Friend_descriptor_;   // 0x0000000141F66B28
extern void* Friend_default_instance_;   // 0x0000000141E0FC50
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001417D4EF8[];   // 0x00000001417D4EF8
extern void* Friend_reflection_;   // 0x0000000141F66AF0
extern void* FriendStateAssignment_descriptor_;   // 0x0000000141F66B30
extern void* g_0000000141E0FC20;   // 0x0000000141E0FC20
extern const int g_00000001417D4D20[];   // 0x00000001417D4D20
extern void* FriendStateAssignment_reflection_;   // 0x0000000141F66A70
extern void* FriendOfFriend_descriptor_;   // 0x0000000141F66AB8
extern void* FriendOfFriend_reflection_;   // 0x0000000141F66B00
extern void* FriendOfFriend_default_instance_;   // 0x0000000141E0FC28
// iblis: differs the same object, seen through the types this unit names
extern int g_000000014174CFD0[];   // 0x000000014174CFD0

__forceinline FieldOffsets<5> MakeOffsets_1411CF930_0(const DefaultOneof_1411CF930_0* pOneof)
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
extern const int g_0000000141D37F88[];   // 0x0000000141D37F88

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x00000001411CF930
void sub_00000001411CF930()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
    const DescriptorPool_140712050* pool = DescriptorPool_140712050::generated_pool();
    const FileDescriptor_140712050* file = pool->FindFileByName(ProtoName_140712050("bgs/low/pb/client/api/client/v2/friends_types.proto"));
#line 87 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\friends_types.pb.cc"
    GOOGLE_CHECK(file != NULL);
    SendInvitationTarget_descriptor_ = (void*)file->message_type(0);
    // the leading offsets are 0 here: the compiler keeps them in initialised data, and the image holds zeros there, so they are not known
    static const FieldOffsets<5> g_0000000141D37F8C(MakeOffsets_1411CF930_0(reinterpret_cast<const DefaultOneof_1411CF930_0*>(g_0000000141F66A78)));
    GeneratedMessageReflection_140712050* pReflection1 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SendInvitationTarget_descriptor_, (Message_140712050* const&)g_0000000141E0FBF8, g_0000000141D37F88, 0x10, 0x8, -1,
        reinterpret_cast<const void* const&>(g_0000000141F66A78), 0x28, 0x30);
    void* pDescriptor1 = (void*)file->message_type(1);
    SendInvitationTarget_reflection_ = pReflection1;
    SendInvitationOptions_descriptor_ = pDescriptor1;
    GeneratedMessageReflection_140712050* pReflection3 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SendInvitationOptions_descriptor_, (Message_140712050* const&)g_0000000141E0FC18, (const int*)g_00000001417CBBF8, 0x10, 0x8, -1, 0x38);
    void* pDescriptor3 = (void*)file->message_type(2);
    SendInvitationOptions_reflection_ = pReflection3;
    AcceptInvitationOptions_descriptor_ = pDescriptor3;
    GeneratedMessageReflection_140712050* pReflection5 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)AcceptInvitationOptions_descriptor_, (Message_140712050* const&)g_0000000141E0FC08, (const int*)g_0000000141749CD4, 0x10, 0x8, -1, 0x20);
    void* pDescriptor5 = (void*)file->message_type(3);
    AcceptInvitationOptions_reflection_ = pReflection5;
    GetFriendsOptions_descriptor_ = pDescriptor5;
    GeneratedMessageReflection_140712050* pReflection7 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetFriendsOptions_descriptor_, (Message_140712050* const&)g_0000000141E0FC48, (const int*)g_0000000141749CD4_2, 0x10, 0x8, -1, 0x20);
    void* pDescriptor7 = (void*)file->message_type(4);
    GetFriendsOptions_reflection_ = pReflection7;
    UserDescription_descriptor_ = pDescriptor7;
    GeneratedMessageReflection_140712050* pReflection9 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)UserDescription_descriptor_, (Message_140712050* const&)UserDescription_default_instance_, (const int*)g_0000000141749290, 0x10, 0x8, -1, 0x30);
    void* pDescriptor9 = (void*)file->message_type(5);
    UserDescription_reflection_ = pReflection9;
    ReceivedInvitation_descriptor_ = pDescriptor9;
    GeneratedMessageReflection_140712050* pReflection11 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)ReceivedInvitation_descriptor_, (Message_140712050* const&)Message_141E0FBF0::default_instance_, (const int*)g_00000001417D5058, 0x10, 0x8, -1, 0x60);
    void* pDescriptor11 = (void*)file->message_type(6);
    ReceivedInvitation_reflection_ = pReflection11;
    SentInvitation_descriptor_ = pDescriptor11;
    GeneratedMessageReflection_140712050* pReflection13 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SentInvitation_descriptor_, (Message_140712050* const&)SentInvitation_default_instance_, (const int*)g_00000001417D4F10, 0x10, 0x8, -1, 0x50);
    void* pDescriptor13 = (void*)file->message_type(7);
    SentInvitation_reflection_ = pReflection13;
    RemovedInvitationAssignment_descriptor_ = pDescriptor13;
    GeneratedMessageReflection_140712050* pReflection15 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)RemovedInvitationAssignment_descriptor_, (Message_140712050* const&)g_0000000141E0FC10, (const int*)g_000000014174A138, 0x10, 0x8, -1, 0x28);
    void* pDescriptor15 = (void*)file->message_type(8);
    RemovedInvitationAssignment_reflection_ = pReflection15;
    RemovedFriendAssignment_descriptor_ = pDescriptor15;
    GeneratedMessageReflection_140712050* pReflection17 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)RemovedFriendAssignment_descriptor_, (Message_140712050* const&)g_0000000141E0FC30, (const int*)g_0000000141749CD4_3, 0x10, 0x8, -1, 0x20);
    void* pDescriptor17 = (void*)file->message_type(9);
    RemovedFriendAssignment_reflection_ = pReflection17;
    UpdateFriendStateOptions_descriptor_ = pDescriptor17;
    GeneratedMessageReflection_140712050* pReflection19 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)UpdateFriendStateOptions_descriptor_, (Message_140712050* const&)g_0000000141E0FC38, (const int*)g_0000000141749CD4_4, 0x10, 0x8, -1, 0x30);
    void* pDescriptor19 = (void*)file->message_type(10);
    UpdateFriendStateOptions_reflection_ = pReflection19;
    Friend_descriptor_ = pDescriptor19;
    GeneratedMessageReflection_140712050* pReflection21 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)Friend_descriptor_, (Message_140712050* const&)Friend_default_instance_, (const int*)g_00000001417D4EF8, 0x10, 0x8, -1, 0x58);
    void* pDescriptor21 = (void*)file->message_type(11);
    Friend_reflection_ = pReflection21;
    FriendStateAssignment_descriptor_ = pDescriptor21;
    GeneratedMessageReflection_140712050* pReflection23 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)FriendStateAssignment_descriptor_, (Message_140712050* const&)g_0000000141E0FC20, (const int*)g_00000001417D4D20, 0x10, 0x8, -1, 0x40);
    void* pDescriptor23 = (void*)file->message_type(12);
    FriendStateAssignment_reflection_ = pReflection23;
    FriendOfFriend_descriptor_ = pDescriptor23;
    void* pMemory = GeneratedMessageReflection_140712050::operator new(sizeof(GeneratedMessageReflection_140712050));
    if (pMemory)
        FriendOfFriend_reflection_ = new (pMemory) GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)FriendOfFriend_descriptor_, (Message_140712050* const&)FriendOfFriend_default_instance_, (const int*)g_000000014174CFD0, 0x10, 0x8, -1, 0x38);
    else
        FriendOfFriend_reflection_ = nullptr;
}
