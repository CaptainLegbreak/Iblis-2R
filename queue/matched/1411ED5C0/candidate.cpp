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
    __forceinline static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// protobuf_AddDesc of the file.
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();   // 0x00000001411EE5A0
// the messages' descriptors, reflections, default instances and field offsets
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ClientSdkVersionInfo_descriptor_;   // 0x0000000141E78648
extern void* ClientSdkVersionInfo_default_instance_;   // 0x0000000141D21098
extern int g_000000014165C690[];   // 0x000000014165C690
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ClientSdkVersionInfo_reflection_;   // 0x0000000141E78650
extern const ::google::protobuf::Descriptor* ConnectRequest_descriptor_;   // 0x0000000141E78638
struct Owner_1411F0400;
extern Owner_1411F0400* ConnectRequest_default_instance_;   // 0x0000000141D210A0
extern const int g_00000001416FE008[];   // 0x00000001416FE008
extern const ::google::protobuf::internal::GeneratedMessageReflection* ConnectRequest_reflection_;   // 0x0000000141E78668
extern const ::google::protobuf::Descriptor* ConnectionMeteringContentHandles_descriptor_;   // 0x0000000141E78670
struct Message_1411EE380;
extern Message_1411EE380* g_0000000141D21068;   // 0x0000000141D21068
extern int g_000000014165D0F0[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* ConnectionMeteringContentHandles_reflection_;   // 0x0000000141E786B0
extern const ::google::protobuf::Descriptor* ConnectResponse_descriptor_;   // 0x0000000141E78678
struct Parent_1411F1B20;
struct Message_141D210A8
{
    static Parent_1411F1B20* default_instance_;   // 0x0000000141D210A8
};
extern const int g_00000001416FE448[];   // 0x00000001416FE448
extern const ::google::protobuf::internal::GeneratedMessageReflection* ConnectResponse_reflection_;   // 0x0000000141E786B8
extern const ::google::protobuf::Descriptor* BoundService_descriptor_;   // 0x0000000141E78618
extern Message_1411EE380* g_0000000141D21080;   // 0x0000000141D21080
extern const int g_00000001416825B8[];   // 0x00000001416825B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* BoundService_reflection_;   // 0x0000000141E78658
extern const ::google::protobuf::Descriptor* BindRequest_descriptor_;   // 0x0000000141E78608
extern Message_1411EE380* g_0000000141D21060;   // 0x0000000141D21060
extern const int g_00000001416FDD98[];   // 0x00000001416FDD98
extern const ::google::protobuf::internal::GeneratedMessageReflection* BindRequest_reflection_;   // 0x0000000141E785F8
extern const ::google::protobuf::Descriptor* BindResponse_descriptor_;   // 0x0000000141E786A0
extern Message_1411EE380* g_0000000141D21058;   // 0x0000000141D21058
extern const int g_000000014165D0F0_2[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* BindResponse_reflection_;   // 0x0000000141E78680
extern const ::google::protobuf::Descriptor* EchoRequest_descriptor_;   // 0x0000000141E78688
struct Defaults_1411F3C60;
struct Message_141D21078
{
    static Defaults_1411F3C60* default_instance_;   // 0x0000000141D21078
};
extern const int g_00000001416E4A90[];   // 0x00000001416E4A90
extern const ::google::protobuf::internal::GeneratedMessageReflection* EchoRequest_reflection_;   // 0x0000000141E78610
extern const ::google::protobuf::Descriptor* EchoResponse_descriptor_;   // 0x0000000141E78600
extern Message_1411EE380* g_0000000141D21090;   // 0x0000000141D21090
extern const int g_000000014165D550[];   // 0x000000014165D550
extern const ::google::protobuf::internal::GeneratedMessageReflection* EchoResponse_reflection_;   // 0x0000000141E78620
extern const ::google::protobuf::Descriptor* DisconnectRequest_descriptor_;   // 0x0000000141E78628
extern Message_1411EE380* g_0000000141D21070;   // 0x0000000141D21070
extern const int g_000000014165D0F0_3[];   // 0x000000014165D0F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* DisconnectRequest_reflection_;   // 0x0000000141E78630
extern const ::google::protobuf::Descriptor* DisconnectNotification_descriptor_;   // 0x0000000141E786A8
extern Message_1411EE380* g_0000000141D21050;   // 0x0000000141D21050
extern const int g_0000000141661E38[];   // 0x0000000141661E38
extern const ::google::protobuf::internal::GeneratedMessageReflection* DisconnectNotification_reflection_;   // 0x0000000141E78660
extern const ::google::protobuf::Descriptor* EncryptRequest_descriptor_;   // 0x0000000141E78690
extern void* EncryptRequest_reflection_;   // 0x0000000141E78698
extern Message_1411EE380* g_0000000141D21088;   // 0x0000000141D21088
extern const int g_000000014164EBE0[];   // 0x000000014164EBE0

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x00000001411ED5C0
void sub_00000001411ED5C0()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
    const FileDescriptor_1406A2350* file = DescriptorPool_1406A2350::generated_pool()->FindFileByName(ProtoName_1406A2350("bgs/low/pb/client/connection_service.proto"));
#line 77 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\connection_service.pb.cc"
    GOOGLE_CHECK(file != NULL);
    ClientSdkVersionInfo_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(0);
    GeneratedMessageReflection_1406A2350* pReflection1 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ClientSdkVersionInfo_descriptor_, (Message_1406A2350* const&)ClientSdkVersionInfo_default_instance_, (const int*)g_000000014165C690, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor1 = (void*)file->message_type(1);
    ClientSdkVersionInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection1;
    ConnectRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor1;
    GeneratedMessageReflection_1406A2350* pReflection3 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ConnectRequest_descriptor_, (Message_1406A2350* const&)ConnectRequest_default_instance_, (const int*)g_00000001416FE008, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x38);
    void* pDescriptor3 = (void*)file->message_type(2);
    ConnectRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection3;
    ConnectionMeteringContentHandles_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor3;
    GeneratedMessageReflection_1406A2350* pReflection5 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ConnectionMeteringContentHandles_descriptor_, (Message_1406A2350* const&)g_0000000141D21068, (const int*)g_000000014165D0F0, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor5 = (void*)file->message_type(3);
    ConnectionMeteringContentHandles_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection5;
    ConnectResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor5;
    GeneratedMessageReflection_1406A2350* pReflection7 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ConnectResponse_descriptor_, (Message_1406A2350* const&)Message_141D210A8::default_instance_, (const int*)g_00000001416FE448, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x60);
    void* pDescriptor7 = (void*)file->message_type(4);
    ConnectResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection7;
    BoundService_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor7;
    GeneratedMessageReflection_1406A2350* pReflection9 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)BoundService_descriptor_, (Message_1406A2350* const&)g_0000000141D21080, (const int*)g_00000001416825B8, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor9 = (void*)file->message_type(5);
    BoundService_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection9;
    BindRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor9;
    GeneratedMessageReflection_1406A2350* pReflection11 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)BindRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D21060, (const int*)g_00000001416FDD98, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x78);
    void* pDescriptor11 = (void*)file->message_type(6);
    BindRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection11;
    BindResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor11;
    GeneratedMessageReflection_1406A2350* pReflection13 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)BindResponse_descriptor_, (Message_1406A2350* const&)g_0000000141D21058, (const int*)g_000000014165D0F0_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x30);
    void* pDescriptor13 = (void*)file->message_type(7);
    BindResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection13;
    EchoRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor13;
    GeneratedMessageReflection_1406A2350* pReflection15 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)EchoRequest_descriptor_, (Message_1406A2350* const&)Message_141D21078::default_instance_, (const int*)g_00000001416E4A90, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x40);
    void* pDescriptor15 = (void*)file->message_type(8);
    EchoRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection15;
    EchoResponse_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor15;
    GeneratedMessageReflection_1406A2350* pReflection17 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)EchoResponse_descriptor_, (Message_1406A2350* const&)g_0000000141D21090, (const int*)g_000000014165D550, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x28);
    void* pDescriptor17 = (void*)file->message_type(9);
    EchoResponse_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection17;
    DisconnectRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor17;
    GeneratedMessageReflection_1406A2350* pReflection19 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)DisconnectRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D21070, (const int*)g_000000014165D0F0_3, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x20);
    void* pDescriptor19 = (void*)file->message_type(10);
    DisconnectRequest_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection19;
    DisconnectNotification_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor19;
    GeneratedMessageReflection_1406A2350* pReflection21 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)DisconnectNotification_descriptor_, (Message_1406A2350* const&)g_0000000141D21050, (const int*)g_0000000141661E38, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x28);
    void* pDescriptor21 = (void*)file->message_type(11);
    DisconnectNotification_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection21;
    EncryptRequest_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor21;
    void* pMemory = GeneratedMessageReflection_1406A2350::operator new(sizeof(GeneratedMessageReflection_1406A2350));
    if (pMemory)
        EncryptRequest_reflection_ = new (pMemory) GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)EncryptRequest_descriptor_, (Message_1406A2350* const&)g_0000000141D21088, (const int*)g_000000014164EBE0, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x18);
    else
        EncryptRequest_reflection_ = nullptr;
}
