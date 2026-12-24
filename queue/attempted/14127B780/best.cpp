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
void SetPool_14127B780(const DescriptorPool_140712050* p) { g_0000000141F25BB0 = p; }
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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto();   // 0x000000014127C6E0
// the offsets of a message's fields, and of a oneof's fields in its default instance
#define MESSAGE_FIELD_OFFSET(TYPE, FIELD) \
    static_cast<int>(reinterpret_cast<const char*>(&reinterpret_cast<const TYPE*>(16)->FIELD) - reinterpret_cast<const char*>(16))
#define DEFAULT_ONEOF_FIELD_OFFSET(ONEOF, FIELD) \
    static_cast<int>(reinterpret_cast<const char*>(&(ONEOF->FIELD)) - reinterpret_cast<const char*>(ONEOF))
// the messages' descriptors, reflections, default instances and field offsets
extern void* CreateOptions_descriptor_;   // 0x0000000141F679F8
extern void* CreateOptions_default_instance_;   // 0x0000000141E102E8
extern int g_0000000141749CD4[];   // 0x0000000141749CD4
extern void* CreateOptions_reflection_;   // 0x0000000141F679B0
extern void* StateOptions_descriptor_;   // 0x0000000141F67968
extern void* g_141E10300;   // 0x0000000141E10300
// iblis: differs the same object, seen through the types this unit names
extern int g_00000001417CEE98[];   // 0x00000001417CEE98
extern void* StateOptions_reflection_;   // 0x0000000141F67970
extern void* RestoreOptions_descriptor_;   // 0x0000000141F67988
extern void* g_141E10320;   // 0x0000000141E10320
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001417ECB60[];   // 0x00000001417ECB60
extern void* RestoreOptions_reflection_;   // 0x0000000141F679E0
extern void* SessionId_descriptor_;   // 0x0000000141F67980
struct Object_14127E900;
struct Message_141E10310
{
    static Object_14127E900* default_instance_;   // 0x0000000141E10310
};
extern int g_0000000141748AB8[];   // 0x0000000141748AB8
extern void* SessionId_reflection_;   // 0x0000000141F67958
extern void* BillingState_descriptor_;   // 0x0000000141F679A8
struct BillingState;
struct Message_141E102E0
{
    static BillingState* default_instance_;   // 0x0000000141E102E0
};
extern const int g_00000001417ECC18[];   // 0x00000001417ECC18
extern void* BillingState_reflection_;   // 0x0000000141F679B8
extern void* SessionConstraint_descriptor_;   // 0x0000000141F679C8
extern void* g_141E10330;   // 0x0000000141E10330
// iblis: differs the same object, seen through the types this unit names
extern int g_000000014174E950[];   // 0x000000014174E950
extern void* SessionConstraint_reflection_;   // 0x0000000141F67948
extern void* SessionState_descriptor_;   // 0x0000000141F679D0
struct SessionState;
struct Message_141E10318
{
    static SessionState* default_instance_;   // 0x0000000141E10318
};
extern const int g_0000000141748AB8_2[];   // 0x0000000141748AB8
extern void* BenefactorId_descriptor_;   // 0x0000000141F679A0
extern void* SessionState_reflection_;   // 0x0000000141F67990
extern void* g_0000000141F67950;   // 0x0000000141F67950
struct DefaultOneof_14127B780_0
{
    const void* p00;                                // 0x00
    const void* p08;                                // 0x08
    char unk0x10[0x8];
    const void* p18;                                // 0x18
};
extern void* g_141E102F8;   // 0x0000000141E102F8
// iblis: differs the same object, seen through the types this unit names
extern void* BenefactorId_reflection_;   // 0x0000000141F679D8
extern void* BenefactorState_descriptor_;   // 0x0000000141F679C0
struct BenefactorState;
struct Message_141E10328
{
    static BenefactorState* default_instance_;   // 0x0000000141E10328
};
extern const int g_00000001417ECA20[];   // 0x00000001417ECA20
extern void* BenefactorState_reflection_;   // 0x0000000141F679E8
extern void* SessionVariables_descriptor_;   // 0x0000000141F67A00
extern void* g_141E102F0;   // 0x0000000141E102F0
// iblis: differs the same object, seen through the types this unit names
extern int g_00000001417CBBE8[];   // 0x00000001417CBBE8
extern void* SessionVariables_reflection_;   // 0x0000000141F67978
extern void* SessionKey_descriptor_;   // 0x0000000141F67960
extern void* SessionKey_reflection_;   // 0x0000000141F679F0
extern void* SessionKey_default_instance_;   // 0x0000000141E10308
extern int g_000000014174A138[];   // 0x000000014174A138

__forceinline FieldOffsets<3> MakeOffsets_14127B780_0(const DefaultOneof_14127B780_0* pOneof)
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
// 0x000000014127B780
void sub_000000014127B780()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto();
    const DescriptorPool_140712050* pool = DescriptorPool_140712050::generated_pool();
    const FileDescriptor_140712050* file = pool->FindFileByName(ProtoName_140712050("bgs/low/pb/client/api/client/v2/session_types.proto"));
#line 80 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\session_types.pb.cc"
    GOOGLE_CHECK(file != NULL);
    CreateOptions_descriptor_ = (void*)file->message_type(0);
    GeneratedMessageReflection_140712050* pReflection1 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)CreateOptions_descriptor_, (Message_140712050* const&)CreateOptions_default_instance_, (const int*)g_0000000141749CD4, 0x10, 0x8, -1, 0x20);
    void* pDescriptor1 = (void*)file->message_type(1);
    CreateOptions_reflection_ = pReflection1;
    StateOptions_descriptor_ = pDescriptor1;
    GeneratedMessageReflection_140712050* pReflection3 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)StateOptions_descriptor_, (Message_140712050* const&)g_141E10300, (const int*)g_00000001417CEE98, 0x10, 0x8, -1, 0x20);
    void* pDescriptor3 = (void*)file->message_type(2);
    StateOptions_reflection_ = pReflection3;
    RestoreOptions_descriptor_ = pDescriptor3;
    GeneratedMessageReflection_140712050* pReflection5 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)RestoreOptions_descriptor_, (Message_140712050* const&)g_141E10320, (const int*)g_00000001417ECB60, 0x10, 0x8, -1, 0x50);
    void* pDescriptor5 = (void*)file->message_type(3);
    RestoreOptions_reflection_ = pReflection5;
    SessionId_descriptor_ = pDescriptor5;
    GeneratedMessageReflection_140712050* pReflection7 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SessionId_descriptor_, (Message_140712050* const&)Message_141E10310::default_instance_, (const int*)g_0000000141748AB8, 0x10, 0x8, -1, 0x38);
    void* pDescriptor7 = (void*)file->message_type(4);
    SessionId_reflection_ = pReflection7;
    BillingState_descriptor_ = pDescriptor7;
    GeneratedMessageReflection_140712050* pReflection9 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)BillingState_descriptor_, (Message_140712050* const&)Message_141E102E0::default_instance_, (const int*)g_00000001417ECC18, 0x10, 0x8, -1, 0x30);
    void* pDescriptor9 = (void*)file->message_type(5);
    BillingState_reflection_ = pReflection9;
    SessionConstraint_descriptor_ = pDescriptor9;
    GeneratedMessageReflection_140712050* pReflection11 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SessionConstraint_descriptor_, (Message_140712050* const&)g_141E10330, (const int*)g_000000014174E950, 0x10, 0x8, -1, 0x28);
    void* pDescriptor11 = (void*)file->message_type(6);
    SessionConstraint_reflection_ = pReflection11;
    SessionState_descriptor_ = pDescriptor11;
    GeneratedMessageReflection_140712050* pReflection13 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SessionState_descriptor_, (Message_140712050* const&)Message_141E10318::default_instance_, (const int*)g_0000000141748AB8_2, 0x10, 0x8, -1, 0x38);
    BenefactorId_descriptor_ = (void*)file->message_type(7);
    SessionState_reflection_ = pReflection13;
    static const FieldOffsets<3> g_0000000141F71A98(MakeOffsets_14127B780_0(reinterpret_cast<const DefaultOneof_14127B780_0*>(g_0000000141F67950)));
    GeneratedMessageReflection_140712050* pReflection15 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)BenefactorId_descriptor_, (Message_140712050* const&)g_141E102F8, g_0000000141F71A98.aOffsets, 0x10, 0x8, -1,
        reinterpret_cast<const void* const&>(g_0000000141F67950), 0x20, 0x28);
    void* pDescriptor15 = (void*)file->message_type(8);
    BenefactorId_reflection_ = pReflection15;
    BenefactorState_descriptor_ = pDescriptor15;
    GeneratedMessageReflection_140712050* pReflection17 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)BenefactorState_descriptor_, (Message_140712050* const&)Message_141E10328::default_instance_, (const int*)g_00000001417ECA20, 0x10, 0x8, -1, 0x28);
    void* pDescriptor17 = (void*)file->message_type(9);
    BenefactorState_reflection_ = pReflection17;
    SessionVariables_descriptor_ = pDescriptor17;
    GeneratedMessageReflection_140712050* pReflection19 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SessionVariables_descriptor_, (Message_140712050* const&)g_141E102F0, (const int*)g_00000001417CBBE8, 0x10, 0x8, -1, 0x28);
    void* pDescriptor19 = (void*)file->message_type(10);
    SessionVariables_reflection_ = pReflection19;
    SessionKey_descriptor_ = pDescriptor19;
    void* pMemory = GeneratedMessageReflection_140712050::operator new(sizeof(GeneratedMessageReflection_140712050));
    if (pMemory)
        SessionKey_reflection_ = new (pMemory) GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SessionKey_descriptor_, (Message_140712050* const&)SessionKey_default_instance_, (const int*)g_000000014174A138, 0x10, 0x8, -1, 0x28);
    else
        SessionKey_reflection_ = nullptr;
}
