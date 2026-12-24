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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto();   // 0x00000001412132A0
// the messages' descriptors, reflections, default instances and field offsets
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* Message_descriptor_;   // 0x0000000141E78960
struct Deletable_00000001406A4420;
extern Deletable_00000001406A4420* Message_default_instance_;   // 0x0000000141D21210
extern const int g_0000000141702C40[];   // 0x0000000141702C40
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* Message_reflection_;   // 0x0000000141E789C0
extern const ::google::protobuf::Descriptor* ListChannelsOptions_descriptor_;   // 0x0000000141E789A8
struct Owner_141215050;
struct Message_141D21220
{
    static Owner_141215050* default_instance_;   // 0x0000000141D21220
};
extern const int g_00000001417026C8[];   // 0x00000001417026C8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ListChannelsOptions_reflection_;   // 0x0000000141E78968
extern const ::google::protobuf::Descriptor* ChannelDescription_descriptor_;   // 0x0000000141E789A0
struct Object_1412159B0;
extern Object_1412159B0* ChannelDescription_default_instance_;   // 0x0000000141D211F0
extern const int g_0000000141683010[];   // 0x0000000141683010
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelDescription_reflection_;   // 0x0000000141E78978
extern const ::google::protobuf::Descriptor* ChannelInfo_descriptor_;   // 0x0000000141E78940
extern Deletable_00000001406A4420* ChannelInfo_default_instance_;   // 0x0000000141D211F8
extern const int g_000000014165D550[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelInfo_reflection_;   // 0x0000000141E789B8
extern const ::google::protobuf::Descriptor* ChannelState_descriptor_;   // 0x0000000141E78988
extern Deletable_00000001406A4420* g_0000000141D21208;   // 0x0000000141D21208
extern const int g_0000000141702C48[];   // 0x0000000141702C48
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelState_reflection_;   // 0x0000000141E78998
extern const ::google::protobuf::Descriptor* MemberAccountInfo_descriptor_;   // 0x0000000141E78970
extern Deletable_00000001406A4420* MemberAccountInfo_default_instance_;   // 0x0000000141D211E0
extern int g_000000014165D0F0[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberAccountInfo_reflection_;   // 0x0000000141E789D0
extern const ::google::protobuf::Descriptor* MemberState_descriptor_;   // 0x0000000141E78950
struct Message_141D21218
{
    static void* default_instance_;   // 0x0000000141D21218
};
extern const int g_0000000141682F60[];   // 0x0000000141682F60
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberState_reflection_;   // 0x0000000141E78990
extern const ::google::protobuf::Descriptor* Member_descriptor_;   // 0x0000000141E789B0
struct Message14129E0B0;
struct Message_141D211D8
{
    static Message14129E0B0* default_instance_;   // 0x0000000141D211D8
};
extern const int g_000000014165D550_2[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* Member_reflection_;   // 0x0000000141E78948
extern const ::google::protobuf::Descriptor* SubscriberId_descriptor_;   // 0x0000000141E789C8
extern void* SubscriberId_reflection_;   // 0x0000000141E78958
struct Message14129E920;
extern Message14129E920* SubscriberId_default_instance_;   // 0x0000000141D21200
extern int g_000000014165C690[];   // 0x000000014165C690

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x00000001412125B0
void sub_00000001412125B0()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto();
    const FileDescriptor_1406A2350* file = DescriptorPool_1406A2350::generated_pool()->FindFileByName(ProtoName_1406A2350("bgs/low/pb/client/channel_types.proto"));
#line 68 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\channel_types.pb.cc"
    GOOGLE_CHECK(file != NULL);
    Message_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(0);
    GeneratedMessageReflection_1406A2350* pReflection1 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)Message_descriptor_, (Message_1406A2350* const&)Message_default_instance_, (const int*)g_0000000141702C40, 0x38, 0x30, 8,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x58);
    void* pDescriptor1 = (void*)file->message_type(1);
    Message_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection1;
    ListChannelsOptions_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor1;
    GeneratedMessageReflection_1406A2350* pReflection3 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ListChannelsOptions_descriptor_, (Message_1406A2350* const&)Message_141D21220::default_instance_, (const int*)g_00000001417026C8, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x48);
    void* pDescriptor3 = (void*)file->message_type(2);
    ListChannelsOptions_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection3;
    ChannelDescription_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor3;
    GeneratedMessageReflection_1406A2350* pReflection5 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ChannelDescription_descriptor_, (Message_1406A2350* const&)ChannelDescription_default_instance_, (const int*)g_0000000141683010, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor5 = (void*)file->message_type(3);
    ChannelDescription_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection5;
    ChannelInfo_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor5;
    GeneratedMessageReflection_1406A2350* pReflection7 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ChannelInfo_descriptor_, (Message_1406A2350* const&)ChannelInfo_default_instance_, (const int*)g_000000014165D550, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x38);
    void* pDescriptor7 = (void*)file->message_type(4);
    ChannelInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection7;
    ChannelState_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor7;
    GeneratedMessageReflection_1406A2350* pReflection9 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ChannelState_descriptor_, (Message_1406A2350* const&)g_0000000141D21208, (const int*)g_0000000141702C48, 0x38, 0x30, 8,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x98);
    void* pDescriptor9 = (void*)file->message_type(5);
    ChannelState_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection9;
    MemberAccountInfo_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor9;
    GeneratedMessageReflection_1406A2350* pReflection11 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)MemberAccountInfo_descriptor_, (Message_1406A2350* const&)MemberAccountInfo_default_instance_, (const int*)g_000000014165D0F0, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor11 = (void*)file->message_type(6);
    MemberAccountInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection11;
    MemberState_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor11;
    GeneratedMessageReflection_1406A2350* pReflection13 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)MemberState_descriptor_, (Message_1406A2350* const&)Message_141D21218::default_instance_, (const int*)g_0000000141682F60, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x58);
    void* pDescriptor13 = (void*)file->message_type(7);
    MemberState_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection13;
    Member_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor13;
    GeneratedMessageReflection_1406A2350* pReflection15 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)Member_descriptor_, (Message_1406A2350* const&)Message_141D211D8::default_instance_, (const int*)g_000000014165D550_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x28);
    void* pDescriptor15 = (void*)file->message_type(8);
    Member_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection15;
    SubscriberId_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor15;
    SubscriberId_reflection_ = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SubscriberId_descriptor_, (Message_1406A2350* const&)SubscriberId_default_instance_, (const int*)g_000000014165C690, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
}
