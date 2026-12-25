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
void SetPool_1411F6C80(const DescriptorPool_1406A2350* p) { g_0000000141E36940 = p; }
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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto();   // 0x00000001411F7BE0
// the offsets of a message's fields, and of a oneof's fields in its default instance
#define MESSAGE_FIELD_OFFSET(TYPE, FIELD) \
    static_cast<int>(reinterpret_cast<const char*>(&reinterpret_cast<const TYPE*>(16)->FIELD) - reinterpret_cast<const char*>(16))
#define DEFAULT_ONEOF_FIELD_OFFSET(ONEOF, FIELD) \
    static_cast<int>(reinterpret_cast<const char*>(&(ONEOF->FIELD)) - reinterpret_cast<const char*>(ONEOF))
// the messages' descriptors, reflections, default instances and field offsets
extern void* CreateOptions_descriptor_;   // 0x0000000141E78788
extern void* CreateOptions_default_instance_;   // 0x0000000141D210C0
extern int g_000000014165D0F0[];   // 0x000000014165D0F0
extern void* CreateOptions_reflection_;   // 0x0000000141E78740
extern void* StateOptions_descriptor_;   // 0x0000000141E786F8
extern void* g_141D210D8;   // 0x0000000141D210D8
// iblis: differs the same object, seen through the types this unit names
extern int g_00000001416E1468[];   // 0x00000001416E1468
extern void* StateOptions_reflection_;   // 0x0000000141E78700
extern void* RestoreOptions_descriptor_;   // 0x0000000141E78718
extern void* g_141D21100;   // 0x0000000141D21100
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001416FF670[];   // 0x00000001416FF670
extern void* RestoreOptions_reflection_;   // 0x0000000141E78770
extern void* SessionId_descriptor_;   // 0x0000000141E78710
struct Object_1411F9DB0;
struct Message_141D210F8
{
    static Object_1411F9DB0* default_instance_;   // 0x0000000141D210F8
};
extern int g_000000014165BEB8[];   // 0x000000014165BEB8
extern void* SessionId_reflection_;   // 0x0000000141E786E8
extern void* BillingState_descriptor_;   // 0x0000000141E78738
struct BillingState;
struct Message_141D210B8
{
    static BillingState* default_instance_;   // 0x0000000141D210B8
};
extern const int g_00000001416FF728[];   // 0x00000001416FF728
extern void* BillingState_reflection_;   // 0x0000000141E78748
extern void* SessionConstraint_descriptor_;   // 0x0000000141E78758
extern void* g_141D210E8;   // 0x0000000141D210E8
// iblis: differs the same object, seen through the types this unit names
extern int g_0000000141661E38[];   // 0x0000000141661E38
extern void* SessionConstraint_reflection_;   // 0x0000000141E786D8
extern void* SessionState_descriptor_;   // 0x0000000141E78760
struct SessionState;
struct Message_141D21108
{
    static SessionState* default_instance_;   // 0x0000000141D21108
};
extern const int g_000000014165BEB8_2[];   // 0x000000014165BEB8
extern void* BenefactorId_descriptor_;   // 0x0000000141E78730
extern void* SessionState_reflection_;   // 0x0000000141E78720
extern void* g_0000000141E786E0;   // 0x0000000141E786E0
struct DefaultOneof_1411F6C80_0
{
    const void* p00;                                // 0x00
    const void* p08;                                // 0x08
    char unk0x10[0x8];
    const void* p18;                                // 0x18
};
extern void* g_141D210D0;   // 0x0000000141D210D0
// iblis: differs the same object, seen through the types this unit names
extern void* BenefactorId_reflection_;   // 0x0000000141E78768
extern void* BenefactorState_descriptor_;   // 0x0000000141E78750
struct BenefactorState;
struct Message_141D210E0
{
    static BenefactorState* default_instance_;   // 0x0000000141D210E0
};
extern const int g_00000001416FF498[];   // 0x00000001416FF498
extern void* BenefactorState_reflection_;   // 0x0000000141E78778
extern void* SessionVariables_descriptor_;   // 0x0000000141E78790
extern void* g_141D210C8;   // 0x0000000141D210C8
// iblis: differs the same object, seen through the types this unit names
extern int g_00000001416DEAF8[];   // 0x00000001416DEAF8
extern void* SessionVariables_reflection_;   // 0x0000000141E78708
extern void* SessionKey_descriptor_;   // 0x0000000141E786F0
extern void* SessionKey_reflection_;   // 0x0000000141E78780
extern void* SessionKey_default_instance_;   // 0x0000000141D210F0
extern int g_000000014165D550[];   // 0x000000014165D550

__forceinline FieldOffsets<3> MakeOffsets_1411F6C80_0(const DefaultOneof_1411F6C80_0* pOneof)
{
    const int aOffsets[] = {
        DEFAULT_ONEOF_FIELD_OFFSET(pOneof, p00),
        DEFAULT_ONEOF_FIELD_OFFSET(pOneof, p08),
        DEFAULT_ONEOF_FIELD_OFFSET(pOneof, p18),
    };
    FieldOffsets<3> tOffsets;
    memcpy(tOffsets.aOffsets, aOffsets, sizeof(aOffsets));
    return tOffsets;
}

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x00000001411F6C80
void sub_00000001411F6C80()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto();
    const DescriptorPool_1406A2350* pool = DescriptorPool_1406A2350::generated_pool();
    const FileDescriptor_1406A2350* file = pool->FindFileByName(ProtoName_1406A2350("bgs/low/pb/client/api/client/v2/session_types.proto"));
#line 80 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\session_types.pb.cc"
    GOOGLE_CHECK(file != NULL);
    CreateOptions_descriptor_ = (void*)file->message_type(0);
    GeneratedMessageReflection_1406A2350* pReflection1 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)CreateOptions_descriptor_, (Message_1406A2350* const&)CreateOptions_default_instance_, (const int*)g_000000014165D0F0, 0x10, 0x8, -1, 0x20);
    void* pDescriptor1 = (void*)file->message_type(1);
    CreateOptions_reflection_ = pReflection1;
    StateOptions_descriptor_ = pDescriptor1;
    GeneratedMessageReflection_1406A2350* pReflection3 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)StateOptions_descriptor_, (Message_1406A2350* const&)g_141D210D8, (const int*)g_00000001416E1468, 0x10, 0x8, -1, 0x20);
    void* pDescriptor3 = (void*)file->message_type(2);
    StateOptions_reflection_ = pReflection3;
    RestoreOptions_descriptor_ = pDescriptor3;
    GeneratedMessageReflection_1406A2350* pReflection5 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)RestoreOptions_descriptor_, (Message_1406A2350* const&)g_141D21100, (const int*)g_00000001416FF670, 0x10, 0x8, -1, 0x50);
    void* pDescriptor5 = (void*)file->message_type(3);
    RestoreOptions_reflection_ = pReflection5;
    SessionId_descriptor_ = pDescriptor5;
    GeneratedMessageReflection_1406A2350* pReflection7 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SessionId_descriptor_, (Message_1406A2350* const&)Message_141D210F8::default_instance_, (const int*)g_000000014165BEB8, 0x10, 0x8, -1, 0x38);
    void* pDescriptor7 = (void*)file->message_type(4);
    SessionId_reflection_ = pReflection7;
    BillingState_descriptor_ = pDescriptor7;
    GeneratedMessageReflection_1406A2350* pReflection9 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)BillingState_descriptor_, (Message_1406A2350* const&)Message_141D210B8::default_instance_, (const int*)g_00000001416FF728, 0x10, 0x8, -1, 0x30);
    void* pDescriptor9 = (void*)file->message_type(5);
    BillingState_reflection_ = pReflection9;
    SessionConstraint_descriptor_ = pDescriptor9;
    GeneratedMessageReflection_1406A2350* pReflection11 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SessionConstraint_descriptor_, (Message_1406A2350* const&)g_141D210E8, (const int*)g_0000000141661E38, 0x10, 0x8, -1, 0x28);
    void* pDescriptor11 = (void*)file->message_type(6);
    SessionConstraint_reflection_ = pReflection11;
    SessionState_descriptor_ = pDescriptor11;
    GeneratedMessageReflection_1406A2350* pReflection13 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SessionState_descriptor_, (Message_1406A2350* const&)Message_141D21108::default_instance_, (const int*)g_000000014165BEB8_2, 0x10, 0x8, -1, 0x38);
    BenefactorId_descriptor_ = (void*)file->message_type(7);
    SessionState_reflection_ = pReflection13;
    static const FieldOffsets<3> g_0000000141E82848(MakeOffsets_1411F6C80_0(reinterpret_cast<const DefaultOneof_1411F6C80_0*>(g_0000000141E786E0)));
    GeneratedMessageReflection_1406A2350* pReflection15 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)BenefactorId_descriptor_, (Message_1406A2350* const&)g_141D210D0, g_0000000141E82848.aOffsets, 0x10, 0x8, -1,
        reinterpret_cast<const void* const&>(g_0000000141E786E0), 0x20, 0x28);
    void* pDescriptor15 = (void*)file->message_type(8);
    BenefactorId_reflection_ = pReflection15;
    BenefactorState_descriptor_ = pDescriptor15;
    GeneratedMessageReflection_1406A2350* pReflection17 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)BenefactorState_descriptor_, (Message_1406A2350* const&)Message_141D210E0::default_instance_, (const int*)g_00000001416FF498, 0x10, 0x8, -1, 0x28);
    void* pDescriptor17 = (void*)file->message_type(9);
    BenefactorState_reflection_ = pReflection17;
    SessionVariables_descriptor_ = pDescriptor17;
    GeneratedMessageReflection_1406A2350* pReflection19 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SessionVariables_descriptor_, (Message_1406A2350* const&)g_141D210C8, (const int*)g_00000001416DEAF8, 0x10, 0x8, -1, 0x28);
    void* pDescriptor19 = (void*)file->message_type(10);
    SessionVariables_reflection_ = pReflection19;
    SessionKey_descriptor_ = pDescriptor19;
    void* pMemory = GeneratedMessageReflection_1406A2350::operator new(sizeof(GeneratedMessageReflection_1406A2350));
    if (pMemory)
        SessionKey_reflection_ = new (pMemory) GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SessionKey_descriptor_, (Message_1406A2350* const&)SessionKey_default_instance_, (const int*)g_000000014165D550, 0x10, 0x8, -1, 0x28);
    else
        SessionKey_reflection_ = nullptr;
}
