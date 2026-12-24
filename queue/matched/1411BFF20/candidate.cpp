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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_listener_2eproto();   // 0x00000001411C0970
// the messages' descriptors, reflections, default instances and field offsets
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* FriendAddedNotification_descriptor_;   // 0x0000000141E78268
struct Deletable_00000001411C0820;
extern Deletable_00000001411C0820* g_0000000141D20EC0;   // 0x0000000141D20EC0
extern const int g_000000014165D550[];   // 0x000000014165D550
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* FriendAddedNotification_reflection_;   // 0x0000000141E78288
extern const ::google::protobuf::Descriptor* FriendRemovedNotification_descriptor_;   // 0x0000000141E78258
extern Deletable_00000001411C0820* g_0000000141D20ED0;   // 0x0000000141D20ED0
extern const int g_000000014165D550_2[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* FriendRemovedNotification_reflection_;   // 0x0000000141E78278
extern const ::google::protobuf::Descriptor* ReceivedInvitationAddedNotification_descriptor_;   // 0x0000000141E78230
extern Deletable_00000001411C0820* g_0000000141D20EA8;   // 0x0000000141D20EA8
extern const int g_000000014165D550_3[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* ReceivedInvitationAddedNotification_reflection_;   // 0x0000000141E78298
extern const ::google::protobuf::Descriptor* ReceivedInvitationRemovedNotification_descriptor_;   // 0x0000000141E78280
extern Deletable_00000001411C0820* g_0000000141D20EB8;   // 0x0000000141D20EB8
extern const int g_000000014165D550_4[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* ReceivedInvitationRemovedNotification_reflection_;   // 0x0000000141E78270
extern const ::google::protobuf::Descriptor* SentInvitationAddedNotification_descriptor_;   // 0x0000000141E78260
extern Deletable_00000001411C0820* g_0000000141D20EC8;   // 0x0000000141D20EC8
extern const int g_000000014165D550_5[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* SentInvitationAddedNotification_reflection_;   // 0x0000000141E78290
extern const ::google::protobuf::Descriptor* SentInvitationRemovedNotification_descriptor_;   // 0x0000000141E782A0
extern Deletable_00000001411C0820* g_0000000141D20EA0;   // 0x0000000141D20EA0
extern const int g_000000014165D550_6[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* SentInvitationRemovedNotification_reflection_;   // 0x0000000141E78238
extern const ::google::protobuf::Descriptor* UpdateFriendStateNotification_descriptor_;   // 0x0000000141E78248
extern void* UpdateFriendStateNotification_reflection_;   // 0x0000000141E78240
extern Deletable_00000001411C0820* g_0000000141D20EB0;   // 0x0000000141D20EB0
extern const int g_000000014165D550_7[];   // 0x000000014165D550

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x00000001411BFF20
void sub_00000001411BFF20()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_listener_2eproto();
    const FileDescriptor_1406A2350* file = DescriptorPool_1406A2350::generated_pool()->FindFileByName(ProtoName_1406A2350("bgs/low/pb/client/api/client/v2/friends_listener.proto"));
#line 62 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\friends_listener.pb.cc"
    GOOGLE_CHECK(file != NULL);
    FriendAddedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(0);
    GeneratedMessageReflection_1406A2350* pReflection1 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)FriendAddedNotification_descriptor_, (Message_1406A2350* const&)g_0000000141D20EC0, (const int*)g_000000014165D550, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x38);
    void* pDescriptor1 = (void*)file->message_type(1);
    FriendAddedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection1;
    FriendRemovedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor1;
    GeneratedMessageReflection_1406A2350* pReflection3 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)FriendRemovedNotification_descriptor_, (Message_1406A2350* const&)g_0000000141D20ED0, (const int*)g_000000014165D550_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x38);
    void* pDescriptor3 = (void*)file->message_type(2);
    FriendRemovedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection3;
    ReceivedInvitationAddedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor3;
    GeneratedMessageReflection_1406A2350* pReflection5 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ReceivedInvitationAddedNotification_descriptor_, (Message_1406A2350* const&)g_0000000141D20EA8, (const int*)g_000000014165D550_3, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x38);
    void* pDescriptor5 = (void*)file->message_type(3);
    ReceivedInvitationAddedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection5;
    ReceivedInvitationRemovedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor5;
    GeneratedMessageReflection_1406A2350* pReflection7 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ReceivedInvitationRemovedNotification_descriptor_, (Message_1406A2350* const&)g_0000000141D20EB8, (const int*)g_000000014165D550_4, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x38);
    void* pDescriptor7 = (void*)file->message_type(4);
    ReceivedInvitationRemovedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection7;
    SentInvitationAddedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor7;
    GeneratedMessageReflection_1406A2350* pReflection9 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SentInvitationAddedNotification_descriptor_, (Message_1406A2350* const&)g_0000000141D20EC8, (const int*)g_000000014165D550_5, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x38);
    void* pDescriptor9 = (void*)file->message_type(5);
    SentInvitationAddedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection9;
    SentInvitationRemovedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor9;
    GeneratedMessageReflection_1406A2350* pReflection11 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SentInvitationRemovedNotification_descriptor_, (Message_1406A2350* const&)g_0000000141D20EA0, (const int*)g_000000014165D550_6, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x38);
    void* pDescriptor11 = (void*)file->message_type(6);
    SentInvitationRemovedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection11;
    UpdateFriendStateNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor11;
    UpdateFriendStateNotification_reflection_ = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)UpdateFriendStateNotification_descriptor_, (Message_1406A2350* const&)g_0000000141D20EB0, (const int*)g_000000014165D550_7, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x38);
}
