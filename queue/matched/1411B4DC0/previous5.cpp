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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();   // 0x00000001411B68B0
// the messages' descriptors, reflections, default instances and field offsets
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* CreateSessionRequest_descriptor_;   // 0x0000000141F66850
struct Message;
struct Message_141E0FAD0
{
    static Message* default_instance_;   // 0x0000000141E0FAD0
};
extern const int g_00000001417D1A60[];   // 0x00000001417D1A60
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* CreateSessionRequest_reflection_;   // 0x0000000141F668A8
extern const ::google::protobuf::Descriptor* CreateSessionResponse_descriptor_;   // 0x0000000141F668E0
struct Message_1411B64D0;
extern Message_1411B64D0* g_0000000141E0FAB0;   // 0x0000000141E0FAB0
extern const int g_000000014174A138[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* CreateSessionResponse_reflection_;   // 0x0000000141F66878
extern const ::google::protobuf::Descriptor* UpdateSessionRequest_descriptor_;   // 0x0000000141F66860
struct Message_141E0FAB8
{
    static Message* default_instance_;   // 0x0000000141E0FAB8
};
extern int g_0000000141749290[];   // 0x0000000141749290
extern const ::google::protobuf::internal::GeneratedMessageReflection* UpdateSessionRequest_reflection_;   // 0x0000000141F66838
extern const ::google::protobuf::Descriptor* DestroySessionRequest_descriptor_;   // 0x0000000141F667C8
struct Message_141E0FAE8
{
    static Message* default_instance_;   // 0x0000000141E0FAE8
};
extern const int g_000000014174A138_2[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* DestroySessionRequest_reflection_;   // 0x0000000141F66868
extern const ::google::protobuf::Descriptor* GetSessionStateByBenefactorRequest_descriptor_;   // 0x0000000141F66888
struct Message_141E0FAC8
{
    static Message* default_instance_;   // 0x0000000141E0FAC8
};
extern const int g_0000000141770208[];   // 0x0000000141770208
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSessionStateByBenefactorRequest_reflection_;   // 0x0000000141F667C0
extern const ::google::protobuf::Descriptor* GetSessionStateByBenefactorResponse_descriptor_;   // 0x0000000141F668E8
struct Default_1411BB4E0;
struct Message_141E0FB20
{
    static Default_1411BB4E0* default_instance_;   // 0x0000000141E0FB20
};
extern const int g_000000014176F9E0[];   // 0x000000014176F9E0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSessionStateByBenefactorResponse_reflection_;   // 0x0000000141F667B8
extern const ::google::protobuf::Descriptor* MarkSessionsAliveRequest_descriptor_;   // 0x0000000141F66808
extern Message_1411B64D0* g_0000000141E0FAD8;   // 0x0000000141E0FAD8
extern int g_0000000141749CD4[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* MarkSessionsAliveRequest_reflection_;   // 0x0000000141F668D0
extern const ::google::protobuf::Descriptor* MarkSessionsAliveResponse_descriptor_;   // 0x0000000141F66818
extern Message_1411B64D0* g_0000000141E0FB30;   // 0x0000000141E0FB30
extern const int g_0000000141749CD4_2[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* MarkSessionsAliveResponse_reflection_;   // 0x0000000141F66830
extern const ::google::protobuf::Descriptor* GetSessionStateRequest_descriptor_;   // 0x0000000141F667A8
struct Message_141E0FB18
{
    static Message* default_instance_;   // 0x0000000141E0FB18
};
extern const int g_000000014174A138_3[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSessionStateRequest_reflection_;   // 0x0000000141F667B0
extern const ::google::protobuf::Descriptor* GetSessionStateResponse_descriptor_;   // 0x0000000141F66820
struct Message_141E0FAA8
{
    static void* default_instance_;   // 0x0000000141E0FAA8
};
extern const int g_000000014174A138_4[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSessionStateResponse_reflection_;   // 0x0000000141F66840
extern const ::google::protobuf::Descriptor* GetSignedSessionStateRequest_descriptor_;   // 0x0000000141F668C8
struct Message_141E0FB28
{
    static Message* default_instance_;   // 0x0000000141E0FB28
};
extern const int g_0000000141749CD4_3[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSignedSessionStateRequest_reflection_;   // 0x0000000141F66828
extern const ::google::protobuf::Descriptor* GetSignedSessionStateResponse_descriptor_;   // 0x0000000141F667D8
extern Message_1411B64D0* g_0000000141E0FB08;   // 0x0000000141E0FB08
extern const int g_0000000141749CD4_4[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetSignedSessionStateResponse_reflection_;   // 0x0000000141F66900
extern const ::google::protobuf::Descriptor* RefreshSessionKeyRequest_descriptor_;   // 0x0000000141F66890
extern Message_1411B64D0* RefreshSessionKeyRequest_default_instance_;   // 0x0000000141E0FB00
extern const int g_000000014174A138_5[];   // 0x000000014174A138
extern const ::google::protobuf::internal::GeneratedMessageReflection* RefreshSessionKeyRequest_reflection_;   // 0x0000000141F667F8
extern const ::google::protobuf::Descriptor* RefreshSessionKeyResponse_descriptor_;   // 0x0000000141F668F8
extern Message_1411B64D0* g_0000000141E0FAF0;   // 0x0000000141E0FAF0
extern const int g_0000000141749CD4_5[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* RefreshSessionKeyResponse_reflection_;   // 0x0000000141F667F0
extern const ::google::protobuf::Descriptor* GetGameSessionInfoRequest_descriptor_;   // 0x0000000141F66800
struct Message_141E0FB40
{
    static Message* default_instance_;   // 0x0000000141E0FB40
};
extern const int g_0000000141749CD4_6[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetGameSessionInfoRequest_reflection_;   // 0x0000000141F66908
extern const ::google::protobuf::Descriptor* GetGameSessionInfoResponse_descriptor_;   // 0x0000000141F66880
struct Message_141E0FAF8
{
    static Message* default_instance_;   // 0x0000000141E0FAF8
};
extern const int g_0000000141749CD4_7[];   // 0x0000000141749CD4
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetGameSessionInfoResponse_reflection_;   // 0x0000000141F66848
extern const ::google::protobuf::Descriptor* SessionCreatedNotification_descriptor_;   // 0x0000000141F66810
struct Message_141E0FB50
{
    static Message* default_instance_;   // 0x0000000141E0FB50
};
extern const int g_00000001417D2410[];   // 0x00000001417D2410
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionCreatedNotification_reflection_;   // 0x0000000141F668A0
extern const ::google::protobuf::Descriptor* SessionDestroyedNotification_descriptor_;   // 0x0000000141F668C0
struct Message_141E0FB48
{
    static Message* default_instance_;   // 0x0000000141E0FB48
};
extern const int g_00000001417D1A50[];   // 0x00000001417D1A50
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionDestroyedNotification_reflection_;   // 0x0000000141F667E8
extern const ::google::protobuf::Descriptor* SessionUpdatedNotification_descriptor_;   // 0x0000000141F668F0
struct Message_141E0FB38
{
    static Message* default_instance_;   // 0x0000000141E0FB38
};
extern const int g_0000000141770208_2[];   // 0x0000000141770208
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionUpdatedNotification_reflection_;   // 0x0000000141F667D0
extern const ::google::protobuf::Descriptor* SessionGameTimeWarningNotification_descriptor_;   // 0x0000000141F66898
struct Message_141E0FAC0
{
    static Message* default_instance_;   // 0x0000000141E0FAC0
};
extern const int g_000000014174DB70[];   // 0x000000014174DB70
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionGameTimeWarningNotification_reflection_;   // 0x0000000141F66870
extern const ::google::protobuf::Descriptor* SessionQueueUpdatedNotification_descriptor_;   // 0x0000000141F668B8
struct Message_141E0FB10
{
    static Message* default_instance_;   // 0x0000000141E0FB10
};
extern const int g_0000000141758530[];   // 0x0000000141758530
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionQueueUpdatedNotification_reflection_;   // 0x0000000141F668B0
extern const ::google::protobuf::Descriptor* SessionQueueEndNotification_descriptor_;   // 0x0000000141F667E0
extern void* SessionQueueEndNotification_reflection_;   // 0x0000000141F668D8
struct Message_141E0FAE0
{
    static Message* default_instance_;   // 0x0000000141E0FAE0
};
extern const int g_0000000141749290_2[];   // 0x0000000141749290

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x00000001411B4DC0
void sub_00000001411B4DC0()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
    const FileDescriptor_140712050* file = DescriptorPool_140712050::generated_pool()->FindFileByName(ProtoName_140712050("bgs/low/pb/client/session_service.proto"));
#line 106 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\session_service.pb.cc"
    GOOGLE_CHECK(file != NULL);
    CreateSessionRequest_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(0);
    GeneratedMessageReflection_140712050* pReflection1 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)CreateSessionRequest_descriptor_, (Message_140712050* const&)Message_141E0FAD0::default_instance_, (const int*)g_00000001417D1A60, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x60);
    void* pDescriptor1 = (void*)file->message_type(1);
    CreateSessionRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection1;
    CreateSessionResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor1;
    GeneratedMessageReflection_140712050* pReflection3 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)CreateSessionResponse_descriptor_, (Message_140712050* const&)g_0000000141E0FAB0, (const int*)g_000000014174A138, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor3 = (void*)file->message_type(2);
    CreateSessionResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection3;
    UpdateSessionRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor3;
    GeneratedMessageReflection_140712050* pReflection5 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)UpdateSessionRequest_descriptor_, (Message_140712050* const&)Message_141E0FAB8::default_instance_, (const int*)g_0000000141749290, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor5 = (void*)file->message_type(3);
    UpdateSessionRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection5;
    DestroySessionRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor5;
    GeneratedMessageReflection_140712050* pReflection7 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)DestroySessionRequest_descriptor_, (Message_140712050* const&)Message_141E0FAE8::default_instance_, (const int*)g_000000014174A138_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor7 = (void*)file->message_type(4);
    DestroySessionRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection7;
    GetSessionStateByBenefactorRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor7;
    GeneratedMessageReflection_140712050* pReflection9 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetSessionStateByBenefactorRequest_descriptor_, (Message_140712050* const&)Message_141E0FAC8::default_instance_, (const int*)g_0000000141770208, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor9 = (void*)file->message_type(5);
    GetSessionStateByBenefactorRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection9;
    GetSessionStateByBenefactorResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor9;
    GeneratedMessageReflection_140712050* pReflection11 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetSessionStateByBenefactorResponse_descriptor_, (Message_140712050* const&)Message_141E0FB20::default_instance_, (const int*)g_000000014176F9E0, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x40);
    void* pDescriptor11 = (void*)file->message_type(6);
    GetSessionStateByBenefactorResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection11;
    MarkSessionsAliveRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor11;
    GeneratedMessageReflection_140712050* pReflection13 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)MarkSessionsAliveRequest_descriptor_, (Message_140712050* const&)g_0000000141E0FAD8, (const int*)g_0000000141749CD4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor13 = (void*)file->message_type(7);
    MarkSessionsAliveRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection13;
    MarkSessionsAliveResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor13;
    GeneratedMessageReflection_140712050* pReflection15 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)MarkSessionsAliveResponse_descriptor_, (Message_140712050* const&)g_0000000141E0FB30, (const int*)g_0000000141749CD4_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor15 = (void*)file->message_type(8);
    MarkSessionsAliveResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection15;
    GetSessionStateRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor15;
    GeneratedMessageReflection_140712050* pReflection17 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetSessionStateRequest_descriptor_, (Message_140712050* const&)Message_141E0FB18::default_instance_, (const int*)g_000000014174A138_3, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor17 = (void*)file->message_type(9);
    GetSessionStateRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection17;
    GetSessionStateResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor17;
    GeneratedMessageReflection_140712050* pReflection19 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetSessionStateResponse_descriptor_, (Message_140712050* const&)Message_141E0FAA8::default_instance_, (const int*)g_000000014174A138_4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor19 = (void*)file->message_type(10);
    GetSessionStateResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection19;
    GetSignedSessionStateRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor19;
    GeneratedMessageReflection_140712050* pReflection21 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetSignedSessionStateRequest_descriptor_, (Message_140712050* const&)Message_141E0FB28::default_instance_, (const int*)g_0000000141749CD4_3, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor21 = (void*)file->message_type(11);
    GetSignedSessionStateRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection21;
    GetSignedSessionStateResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor21;
    GeneratedMessageReflection_140712050* pReflection23 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetSignedSessionStateResponse_descriptor_, (Message_140712050* const&)g_0000000141E0FB08, (const int*)g_0000000141749CD4_4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor23 = (void*)file->message_type(12);
    GetSignedSessionStateResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection23;
    RefreshSessionKeyRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor23;
    GeneratedMessageReflection_140712050* pReflection25 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)RefreshSessionKeyRequest_descriptor_, (Message_140712050* const&)RefreshSessionKeyRequest_default_instance_, (const int*)g_000000014174A138_5, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x28);
    void* pDescriptor25 = (void*)file->message_type(13);
    RefreshSessionKeyRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection25;
    RefreshSessionKeyResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor25;
    GeneratedMessageReflection_140712050* pReflection27 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)RefreshSessionKeyResponse_descriptor_, (Message_140712050* const&)g_0000000141E0FAF0, (const int*)g_0000000141749CD4_5, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor27 = (void*)file->message_type(14);
    RefreshSessionKeyResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection27;
    GetGameSessionInfoRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor27;
    GeneratedMessageReflection_140712050* pReflection29 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetGameSessionInfoRequest_descriptor_, (Message_140712050* const&)Message_141E0FB40::default_instance_, (const int*)g_0000000141749CD4_6, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor29 = (void*)file->message_type(15);
    GetGameSessionInfoRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection29;
    GetGameSessionInfoResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor29;
    GeneratedMessageReflection_140712050* pReflection31 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GetGameSessionInfoResponse_descriptor_, (Message_140712050* const&)Message_141E0FAF8::default_instance_, (const int*)g_0000000141749CD4_7, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x20);
    void* pDescriptor31 = (void*)file->message_type(16);
    GetGameSessionInfoResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection31;
    SessionCreatedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor31;
    GeneratedMessageReflection_140712050* pReflection33 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SessionCreatedNotification_descriptor_, (Message_140712050* const&)Message_141E0FB50::default_instance_, (const int*)g_00000001417D2410, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x40);
    void* pDescriptor33 = (void*)file->message_type(17);
    SessionCreatedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection33;
    SessionDestroyedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor33;
    GeneratedMessageReflection_140712050* pReflection35 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SessionDestroyedNotification_descriptor_, (Message_140712050* const&)Message_141E0FB48::default_instance_, (const int*)g_00000001417D1A50, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor35 = (void*)file->message_type(18);
    SessionDestroyedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection35;
    SessionUpdatedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor35;
    GeneratedMessageReflection_140712050* pReflection37 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SessionUpdatedNotification_descriptor_, (Message_140712050* const&)Message_141E0FB38::default_instance_, (const int*)g_0000000141770208_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor37 = (void*)file->message_type(19);
    SessionUpdatedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection37;
    SessionGameTimeWarningNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor37;
    GeneratedMessageReflection_140712050* pReflection39 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SessionGameTimeWarningNotification_descriptor_, (Message_140712050* const&)Message_141E0FAC0::default_instance_, (const int*)g_000000014174DB70, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
    void* pDescriptor39 = (void*)file->message_type(20);
    SessionGameTimeWarningNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection39;
    SessionQueueUpdatedNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor39;
    GeneratedMessageReflection_140712050* pReflection41 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SessionQueueUpdatedNotification_descriptor_, (Message_140712050* const&)Message_141E0FB10::default_instance_, (const int*)g_0000000141758530, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x40);
    void* pDescriptor41 = (void*)file->message_type(21);
    SessionQueueUpdatedNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection41;
    SessionQueueEndNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor41;
    SessionQueueEndNotification_reflection_ = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SessionQueueEndNotification_descriptor_, (Message_140712050* const&)Message_141E0FAE0::default_instance_, (const int*)g_0000000141749290_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x30);
}
