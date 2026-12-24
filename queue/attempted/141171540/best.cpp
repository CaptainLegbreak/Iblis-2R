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
        (reinterpret_cast<String_140035890*>(&message_))->append(szText, N - 1);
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
void SetPool_141171540(const DescriptorPool_140712050* p) { g_0000000141F25BB0 = p; }
__forceinline const DescriptorPool_140712050* DescriptorPool_140712050::generated_pool()
{
    sub_0000000140A80830();
    return g_0000000141F25BB0;
}
// MessageFactory::generated_factory()
void* sub_0000000140A69D80();   // 0x0000000140A69D80

struct Message_140712050;
extern void* g_000000014176BFB8[];   // 0x000000014176BFB8


void* sub_0000000140BD1BC0(unsigned long long nSize);   // 0x0000000140BD1BC0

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
    __forceinline static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// MessageFactory::generated_factory
inline void* generated_factory() { return sub_0000000140A69D80(); }

// The same class where the original build stopped inlining its constructor and operator new.
struct Reflection_140A71910
{
    char aData[0x50];

    Reflection_140A71910(const Descriptor_140712050* descriptor, Message_140712050* default_instance, const int* offsets, int has_bits_offset,
                         int unknown_fields_offset, int extensions_offset, const DescriptorPool_140712050* pool, void* factory, int object_size);   // 0x0000000140A71910

    static void* operator new(unsigned long long nSize) noexcept { return sub_0000000140BD1BC0(nSize); }
    static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
};

// The constructor with a oneof, likewise.
struct Reflection_140A71980
{
    char aData[0x50];

    Reflection_140A71980(const Descriptor_140712050* descriptor, Message_140712050* default_instance, const int* offsets, int has_bits_offset,
                         int unknown_fields_offset, int extensions_offset, const void* default_oneof_instance, int oneof_case_offset,
                         const DescriptorPool_140712050* pool, void* factory, int object_size);   // 0x0000000140A71980

    static void* operator new(unsigned long long nSize) noexcept { return sub_0000000140BD1BC0(nSize); }
};

#include <cstring>

// The offsets of a oneof's fields. The original has them in a plain static table that is filled at run time. Our compiler folds such a
// table to static data, so here a function makes the table and returns it by value.
template <int N>
struct FieldOffsets
{
    int aOffsets[N];

    FieldOffsets() {}
};

#define DEFAULT_ONEOF_FIELD_OFFSET(ONEOF, FIELD) \
    static_cast<int>(reinterpret_cast<const char*>(&(ONEOF->FIELD)) - reinterpret_cast<const char*>(ONEOF))

// protobuf_AddDesc of the file.
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x0000000141173F50
// the messages' descriptors, reflections, default instances and field offsets
namespace google { namespace protobuf { class Descriptor; } }
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::Descriptor* AccountId_descriptor_;   // 0x0000000141F66430
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountId_reflection_;   // 0x0000000141F66290
extern void* g_0000000141E0F8C8;   // 0x0000000141E0F8C8
extern const int g_0000000141749CD4[];   // 0x0000000141749CD4
extern const ::google::protobuf::Descriptor* AccountLicense_descriptor_;   // 0x0000000141F66350
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountLicense_reflection_;   // 0x0000000141F66348
extern void* g_0000000141E0F848;   // 0x0000000141E0F848
extern const int g_000000014174E950[];   // 0x000000014174E950
extern const ::google::protobuf::Descriptor* GameAccountHandle_descriptor_;   // 0x0000000141F66310
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountHandle_reflection_;   // 0x0000000141F66488
extern void* g_0000000141E0F8E0;   // 0x0000000141E0F8E0
extern const int g_00000001417CBBE8[];   // 0x00000001417CBBE8
extern const ::google::protobuf::Descriptor* AccountReference_descriptor_;   // 0x0000000141F66300
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountReference_reflection_;   // 0x0000000141F663B8
extern void* AccountReference_default_instance_;   // 0x0000000141E0F918
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001417CB618[];   // 0x00000001417CB618
extern const ::google::protobuf::Descriptor* Identity_descriptor_;   // 0x0000000141F663D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* Identity_reflection_;   // 0x0000000141F663E8
extern void* Identity_default_instance_;   // 0x0000000141E0F938
extern const int g_000000014174A138[];   // 0x000000014174A138
extern const ::google::protobuf::Descriptor* ProgramTag_descriptor_;   // 0x0000000141F663C0
extern const ::google::protobuf::internal::GeneratedMessageReflection* ProgramTag_reflection_;   // 0x0000000141F662F0
extern void* g_0000000141E0F8D0;   // 0x0000000141E0F8D0
extern const int g_000000014176F700[];   // 0x000000014176F700
extern const ::google::protobuf::Descriptor* RegionTag_descriptor_;   // 0x0000000141F66250
extern const ::google::protobuf::internal::GeneratedMessageReflection* RegionTag_reflection_;   // 0x0000000141F66270
extern void* g_0000000141E0F8E8;   // 0x0000000141E0F8E8
extern const int g_000000014176F700_2[];   // 0x000000014176F700
extern const ::google::protobuf::Descriptor* AccountFieldTags_descriptor_;   // 0x0000000141F66440
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountFieldTags_reflection_;   // 0x0000000141F662A8
extern void* g_0000000141E0F8F0;   // 0x0000000141E0F8F0
extern const int g_00000001417CB968[];   // 0x00000001417CB968
extern const ::google::protobuf::Descriptor* GameAccountFieldTags_descriptor_;   // 0x0000000141F663A0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountFieldTags_reflection_;   // 0x0000000141F66478
extern void* g_0000000141E0F8B8;   // 0x0000000141E0F8B8
extern const int g_00000001417CA938[];   // 0x00000001417CA938
extern const ::google::protobuf::Descriptor* AccountFieldOptions_descriptor_;   // 0x0000000141F662E0
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountFieldOptions_reflection_;   // 0x0000000141F66458
extern void* g_0000000141E0F868;   // 0x0000000141E0F868
extern const int g_00000001417CB770[];   // 0x00000001417CB770
extern const ::google::protobuf::Descriptor* GameAccountFieldOptions_descriptor_;   // 0x0000000141F663F8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountFieldOptions_reflection_;   // 0x0000000141F66408
extern void* g_0000000141E0F850;   // 0x0000000141E0F850
extern const int g_00000001417CB2C8[];   // 0x00000001417CB2C8
extern const ::google::protobuf::Descriptor* SubscriberReference_descriptor_;   // 0x0000000141F66428
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscriberReference_reflection_;   // 0x0000000141F66390
extern void* SubscriberReference_default_instance_;   // 0x0000000141E0F928
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001417CABA8[];   // 0x00000001417CABA8
extern const ::google::protobuf::Descriptor* OptIns_descriptor_;   // 0x0000000141F66288
extern const ::google::protobuf::internal::GeneratedMessageReflection* OptIns_reflection_;   // 0x0000000141F66278
extern void* g_0000000141E0F898;   // 0x0000000141E0F898
extern const int g_0000000141749CD4_2[];   // 0x0000000141749CD4
extern const ::google::protobuf::Descriptor* AccountLevelInfo_descriptor_;   // 0x0000000141F662C0
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountLevelInfo_reflection_;   // 0x0000000141F663F0
extern void* default_instance_;   // 0x0000000141E0F908
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001417CB1E0[];   // 0x00000001417CB1E0
extern const ::google::protobuf::Descriptor* PrivacyInfo_descriptor_;   // 0x0000000141F662F8
extern const ::google::protobuf::internal::GeneratedMessageReflection* PrivacyInfo_reflection_;   // 0x0000000141F66380
extern void* g_0000000141E0F828;   // 0x0000000141E0F828
extern const int g_00000001417CB568[];   // 0x00000001417CB568
extern const ::google::protobuf::Descriptor* ParentalControlInfo_descriptor_;   // 0x0000000141F664A0
extern const ::google::protobuf::internal::GeneratedMessageReflection* ParentalControlInfo_reflection_;   // 0x0000000141F66268
extern void* ParentalControlInfo_default_instance_;   // 0x0000000141E0F8A8
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001417CBEC8[];   // 0x00000001417CBEC8
extern const ::google::protobuf::Descriptor* PlayScheduleRestriction_descriptor_;   // 0x0000000141F662A0
extern const ::google::protobuf::internal::GeneratedMessageReflection* PlayScheduleRestriction_reflection_;   // 0x0000000141F664B8
extern void* PlayScheduleRestriction_default_instance_;   // 0x0000000141E0F890
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001417CBCB0[];   // 0x00000001417CBCB0
extern const ::google::protobuf::Descriptor* GameLevelInfo_descriptor_;   // 0x0000000141F663D0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameLevelInfo_reflection_;   // 0x0000000141F662B8
extern void* GameLevelInfo_default_instance_;   // 0x0000000141E0F910
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001417CC278[];   // 0x00000001417CC278
extern const ::google::protobuf::Descriptor* GameTimeInfo_descriptor_;   // 0x0000000141F66338
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameTimeInfo_reflection_;   // 0x0000000141F662D8
extern void* g_0000000141E0F860;   // 0x0000000141E0F860
extern const int g_00000001417CB6C8[];   // 0x00000001417CB6C8
extern const ::google::protobuf::Descriptor* GameTimeRemainingInfo_descriptor_;   // 0x0000000141F66470
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameTimeRemainingInfo_reflection_;   // 0x0000000141F66318
extern void* g_0000000141E0F8C0;   // 0x0000000141E0F8C0
extern const int g_00000001417CA938_2[];   // 0x00000001417CA938
extern const ::google::protobuf::Descriptor* GameStatus_descriptor_;   // 0x0000000141F662B0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameStatus_reflection_;   // 0x0000000141F66400
extern void* g_0000000141E0F8A0;   // 0x0000000141E0F8A0
extern const int g_00000001417CBC00[];   // 0x00000001417CBC00
extern const ::google::protobuf::Descriptor* RAFInfo_descriptor_;   // 0x0000000141F66480
extern const ::google::protobuf::internal::GeneratedMessageReflection* RAFInfo_reflection_;   // 0x0000000141F66410
extern void* RAFInfo_default_instance_;   // 0x0000000141E0F830
// iblis: differs the same object, seen through the types this unit names
extern const int g_0000000141749CD4_3[];   // 0x0000000141749CD4
extern const ::google::protobuf::Descriptor* GameSessionInfo_descriptor_;   // 0x0000000141F66320
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameSessionInfo_reflection_;   // 0x0000000141F66280
extern void* GameSessionInfo_default_instance_;   // 0x0000000141E0F880
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001417CB410[];   // 0x00000001417CB410
extern const ::google::protobuf::Descriptor* GameSessionUpdateInfo_descriptor_;   // 0x0000000141F66450
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameSessionUpdateInfo_reflection_;   // 0x0000000141F662D0
extern void* GameSessionUpdateInfo_default_instance_;   // 0x0000000141E0F8B0
// iblis: differs the same object, seen through the types this unit names
extern const int g_0000000141749CD4_4[];   // 0x0000000141749CD4
extern const ::google::protobuf::Descriptor* GameSessionLocation_descriptor_;   // 0x0000000141F66308
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameSessionLocation_reflection_;   // 0x0000000141F66330
extern void* GameSessionLocation_default_instance_;   // 0x0000000141E0F888
// iblis: differs the same object, seen through the types this unit names
extern const int g_0000000141770208[];   // 0x0000000141770208
extern const ::google::protobuf::Descriptor* CAIS_descriptor_;   // 0x0000000141F66248
extern const ::google::protobuf::internal::GeneratedMessageReflection* CAIS_reflection_;   // 0x0000000141F66438
extern void* g_0000000141E0F8D8;   // 0x0000000141E0F8D8
extern const int g_00000001417CBBE8_2[];   // 0x00000001417CBBE8
extern const ::google::protobuf::Descriptor* GameAccountList_descriptor_;   // 0x0000000141F66260
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountList_reflection_;   // 0x0000000141F664A8
extern void* g_0000000141E0F840;   // 0x0000000141E0F840
extern const int g_00000001417CBBF8[];   // 0x00000001417CBBF8
extern const ::google::protobuf::Descriptor* SecurityStatus_descriptor_;   // 0x0000000141F664C0
extern const ::google::protobuf::internal::GeneratedMessageReflection* SecurityStatus_reflection_;   // 0x0000000141F66468
extern void* g_0000000141E0F870;   // 0x0000000141E0F870
extern const int g_00000001417CB2C8_2[];   // 0x00000001417CB2C8
extern const ::google::protobuf::Descriptor* AccountState_descriptor_;   // 0x0000000141F663A8
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountState_reflection_;   // 0x0000000141F662E8
extern void* AccountState_default_instance_;   // 0x0000000141E0F940
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001417CAC60[];   // 0x00000001417CAC60
extern const ::google::protobuf::Descriptor* AccountStateTagged_descriptor_;   // 0x0000000141F66378
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountStateTagged_reflection_;   // 0x0000000141F66258
extern void* AccountStateTagged_default_instance_;   // 0x0000000141E0F920
// iblis: differs the same object, seen through the types this unit names
extern const int g_000000014174A138_2[];   // 0x000000014174A138
extern const ::google::protobuf::Descriptor* GameAccountState_descriptor_;   // 0x0000000141F663E0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountState_reflection_;   // 0x0000000141F66368
extern void* GameAccountState_default_instance_;   // 0x0000000141E0F930
// iblis: differs the same object, seen through the types this unit names
extern const int g_0000000141748AB8[];   // 0x0000000141748AB8
extern const ::google::protobuf::Descriptor* GameAccountStateTagged_descriptor_;   // 0x0000000141F66328
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountStateTagged_reflection_;   // 0x0000000141F66490
extern void* GameAccountStateTagged_default_instance_;   // 0x0000000141E0F818
// iblis: differs the same object, seen through the types this unit names
extern const int g_000000014174A138_3[];   // 0x000000014174A138
extern const ::google::protobuf::Descriptor* AuthorizedData_descriptor_;   // 0x0000000141F664B0
extern const ::google::protobuf::internal::GeneratedMessageReflection* AuthorizedData_reflection_;   // 0x0000000141F66298
extern void* AuthorizedData_default_instance_;   // 0x0000000141E0F838
// iblis: differs the same object, seen through the types this unit names
extern const int g_000000014174A138_4[];   // 0x000000014174A138
extern const ::google::protobuf::Descriptor* IgrId_descriptor_;   // 0x0000000141F66418
extern const ::google::protobuf::internal::GeneratedMessageReflection* IgrId_reflection_;   // 0x0000000141F66420
extern void* g_0000000141E0F878;   // 0x0000000141E0F878
extern const ::google::protobuf::Descriptor* IgrAddress_descriptor_;   // 0x0000000141F66370
extern const ::google::protobuf::internal::GeneratedMessageReflection* IgrAddress_reflection_;   // 0x0000000141F66358
extern void* IgrAddress_default_instance_;   // 0x0000000141E0F900
// iblis: differs the same object, seen through the types this unit names
extern const int g_000000014174A138_5[];   // 0x000000014174A138
extern const ::google::protobuf::Descriptor* AccountPrivacySetting_descriptor_;   // 0x0000000141F66388
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountPrivacySetting_reflection_;   // 0x0000000141F66498
extern void* g_0000000141E0F810;   // 0x0000000141E0F810
extern const int g_00000001417CB8C0[];   // 0x00000001417CB8C0
extern const ::google::protobuf::Descriptor* AccountInfo_descriptor_;   // 0x0000000141F66398
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountInfo_reflection_;   // 0x0000000141F66448
extern void* AccountInfo_default_instance_;   // 0x0000000141E0F820
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001417CBCC0[];   // 0x00000001417CBCC0
extern const ::google::protobuf::Descriptor* RestrictionStatus_descriptor_;   // 0x0000000141F66360
extern const ::google::protobuf::internal::GeneratedMessageReflection* RestrictionStatus_reflection_;   // 0x0000000141F66460
extern void* g_0000000141E0F858;   // 0x0000000141E0F858
extern const int g_000000014174E950_2[];   // 0x000000014174E950
extern const ::google::protobuf::Descriptor* AccountPlatformRestrictionInfo_descriptor_;   // 0x0000000141F663C8
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountPlatformRestrictionInfo_reflection_;   // 0x0000000141F662C8
extern void* AccountPlatformRestrictionInfo_default_instance_;   // 0x0000000141E0F8F8
// iblis: differs the same object, seen through the types this unit names
extern const int g_000000014174A138_6[];   // 0x000000014174A138
extern void* g_0000000141F663B0;   // 0x0000000141F663B0
struct DefaultOneof_141171540
{
    const void* p00;                                // 0x00
    const void* p08;                                // 0x08
    const void* p10;                                // 0x10
    const void* p18;                                // 0x18
};
__forceinline FieldOffsets<4> MakeOffsets_141171540(const DefaultOneof_141171540* pOneof)
{
    const int aOffsets[] = {
        DEFAULT_ONEOF_FIELD_OFFSET(pOneof, p00),
        DEFAULT_ONEOF_FIELD_OFFSET(pOneof, p08),
        DEFAULT_ONEOF_FIELD_OFFSET(pOneof, p10),
        DEFAULT_ONEOF_FIELD_OFFSET(pOneof, p18),
    };
    FieldOffsets<4> tOffsets;
    memcpy(tOffsets.aOffsets, aOffsets, sizeof(aOffsets));
    return tOffsets;
}

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x0000000141171540
void sub_0000000141171540()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
    const DescriptorPool_140712050* pool = DescriptorPool_140712050::generated_pool();
    const FileDescriptor_140712050* file = pool->FindFileByName(ProtoName_140712050("bgs/low/pb/client/account_types.proto"));
#line 164 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\account_types.pb.cc"
    GOOGLE_CHECK(file != NULL);
    AccountId_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(0);
    GeneratedMessageReflection_140712050* pReflection1 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)AccountId_descriptor_, (Message_140712050* const&)g_0000000141E0F8C8, (const int*)g_0000000141749CD4, 0x10, 0x8, -1, 0x20);
    void* pDescriptor1 = (void*)file->message_type(1);
    AccountId_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection1;
    AccountLicense_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor1;
    GeneratedMessageReflection_140712050* pReflection3 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)AccountLicense_descriptor_, (Message_140712050* const&)g_0000000141E0F848, (const int*)g_000000014174E950, 0x10, 0x8, -1, 0x28);
    void* pDescriptor3 = (void*)file->message_type(2);
    AccountLicense_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection3;
    GameAccountHandle_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor3;
    GeneratedMessageReflection_140712050* pReflection5 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GameAccountHandle_descriptor_, (Message_140712050* const&)g_0000000141E0F8E0, (const int*)g_00000001417CBBE8, 0x10, 0x8, -1, 0x28);
    void* pDescriptor5 = (void*)file->message_type(3);
    GameAccountHandle_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection5;
    AccountReference_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor5;
    GeneratedMessageReflection_140712050* pReflection7 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)AccountReference_descriptor_, (Message_140712050* const&)AccountReference_default_instance_, (const int*)g_00000001417CB618, 0x10, 0x8, -1, 0x40);
    void* pDescriptor7 = (void*)file->message_type(4);
    AccountReference_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection7;
    Identity_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor7;
    GeneratedMessageReflection_140712050* pReflection9 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)Identity_descriptor_, (Message_140712050* const&)Identity_default_instance_, (const int*)g_000000014174A138, 0x10, 0x8, -1, 0x28);
    void* pDescriptor9 = (void*)file->message_type(5);
    Identity_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection9;
    ProgramTag_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor9;
    GeneratedMessageReflection_140712050* pReflection11 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)ProgramTag_descriptor_, (Message_140712050* const&)g_0000000141E0F8D0, (const int*)g_000000014176F700, 0x10, 0x8, -1, 0x20);
    void* pDescriptor11 = (void*)file->message_type(6);
    ProgramTag_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection11;
    RegionTag_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor11;
    GeneratedMessageReflection_140712050* pReflection13 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)RegionTag_descriptor_, (Message_140712050* const&)g_0000000141E0F8E8, (const int*)g_000000014176F700_2, 0x10, 0x8, -1, 0x20);
    void* pDescriptor13 = (void*)file->message_type(7);
    RegionTag_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection13;
    AccountFieldTags_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor13;
    GeneratedMessageReflection_140712050* pReflection15 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)AccountFieldTags_descriptor_, (Message_140712050* const&)g_0000000141E0F8F0, (const int*)g_00000001417CB968, 0x10, 0x8, -1, 0x70);
    void* pDescriptor15 = (void*)file->message_type(8);
    AccountFieldTags_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection15;
    GameAccountFieldTags_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor15;
    GeneratedMessageReflection_140712050* pReflection17 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GameAccountFieldTags_descriptor_, (Message_140712050* const&)g_0000000141E0F8B8, (const int*)g_00000001417CA938, 0x10, 0x8, -1, 0x28);
    void* pDescriptor17 = (void*)file->message_type(9);
    GameAccountFieldTags_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection17;
    AccountFieldOptions_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor17;
    GeneratedMessageReflection_140712050* pReflection19 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)AccountFieldOptions_descriptor_, (Message_140712050* const&)g_0000000141E0F868, (const int*)g_00000001417CB770, 0x10, 0x8, -1, 0x20);
    void* pDescriptor19 = (void*)file->message_type(10);
    AccountFieldOptions_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection19;
    GameAccountFieldOptions_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor19;
    GeneratedMessageReflection_140712050* pReflection21 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GameAccountFieldOptions_descriptor_, (Message_140712050* const&)g_0000000141E0F850, (const int*)g_00000001417CB2C8, 0x10, 0x8, -1, 0x20);
    void* pDescriptor21 = (void*)file->message_type(11);
    GameAccountFieldOptions_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection21;
    SubscriberReference_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor21;
    GeneratedMessageReflection_140712050* pReflection23 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)SubscriberReference_descriptor_, (Message_140712050* const&)SubscriberReference_default_instance_, (const int*)g_00000001417CABA8, 0x10, 0x8, -1, 0x50);
    void* pDescriptor23 = (void*)file->message_type(12);
    SubscriberReference_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection23;
    OptIns_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor23;
    GeneratedMessageReflection_140712050* pReflection25 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)OptIns_descriptor_, (Message_140712050* const&)g_0000000141E0F898, (const int*)g_0000000141749CD4_2, 0x10, 0x8, -1, 0x30);
    void* pDescriptor25 = (void*)file->message_type(13);
    OptIns_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection25;
    AccountLevelInfo_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor25;
    GeneratedMessageReflection_140712050* pReflection27 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)AccountLevelInfo_descriptor_, (Message_140712050* const&)default_instance_, (const int*)g_00000001417CB1E0, 0x10, 0x8, -1, 0x80);
    void* pDescriptor27 = (void*)file->message_type(14);
    AccountLevelInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection27;
    PrivacyInfo_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor27;
    GeneratedMessageReflection_140712050* pReflection29 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)PrivacyInfo_descriptor_, (Message_140712050* const&)g_0000000141E0F828, (const int*)g_00000001417CB568, 0x10, 0x8, -1, 0x20);
    void* pDescriptor29 = (void*)file->message_type(15);
    PrivacyInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection29;
    ParentalControlInfo_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor29;
    GeneratedMessageReflection_140712050* pReflection31 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)ParentalControlInfo_descriptor_, (Message_140712050* const&)ParentalControlInfo_default_instance_, (const int*)g_00000001417CBEC8, 0x10, 0x8, -1, 0x40);
    void* pDescriptor31 = (void*)file->message_type(16);
    ParentalControlInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection31;
    PlayScheduleRestriction_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor31;
    GeneratedMessageReflection_140712050* pReflection33 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)PlayScheduleRestriction_descriptor_, (Message_140712050* const&)PlayScheduleRestriction_default_instance_, (const int*)g_00000001417CBCB0, 0x10, 0x8, -1, 0x30);
    void* pDescriptor33 = (void*)file->message_type(17);
    PlayScheduleRestriction_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection33;
    GameLevelInfo_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor33;
    GeneratedMessageReflection_140712050* pReflection35 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)GameLevelInfo_descriptor_, (Message_140712050* const&)GameLevelInfo_default_instance_, (const int*)g_00000001417CC278, 0x10, 0x8, -1, 0x50);
    void* pDescriptor35 = (void*)file->message_type(18);
    GameLevelInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection35;
    GameTimeInfo_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor35;
    GameTimeInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new (GeneratedMessageReflection_140712050::operator new(sizeof(GeneratedMessageReflection_140712050))) Reflection_140A71910(
        (const Descriptor_140712050*)((void*)GameTimeInfo_descriptor_), (Message_140712050*)g_0000000141E0F860, (const int*)g_00000001417CB6C8, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x28);
    GameTimeRemainingInfo_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(19);
    GameTimeRemainingInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)GameTimeRemainingInfo_descriptor_), (Message_140712050*)g_0000000141E0F8C0, (const int*)g_00000001417CA938_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x28);
    GameStatus_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(20);
    GameStatus_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)GameStatus_descriptor_), (Message_140712050*)g_0000000141E0F8A0, (const int*)g_00000001417CBC00, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x28);
    RAFInfo_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(21);
    RAFInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)RAFInfo_descriptor_), (Message_140712050*)RAFInfo_default_instance_, (const int*)g_0000000141749CD4_3, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x20);
    GameSessionInfo_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(22);
    GameSessionInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)GameSessionInfo_descriptor_), (Message_140712050*)GameSessionInfo_default_instance_, (const int*)g_00000001417CB410, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x40);
    GameSessionUpdateInfo_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(23);
    GameSessionUpdateInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)GameSessionUpdateInfo_descriptor_), (Message_140712050*)GameSessionUpdateInfo_default_instance_, (const int*)g_0000000141749CD4_4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x20);
    GameSessionLocation_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(24);
    GameSessionLocation_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)GameSessionLocation_descriptor_), (Message_140712050*)GameSessionLocation_default_instance_, (const int*)g_0000000141770208, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x30);
    CAIS_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(25);
    CAIS_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)CAIS_descriptor_), (Message_140712050*)g_0000000141E0F8D8, (const int*)g_00000001417CBBE8_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x28);
    GameAccountList_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(26);
    GameAccountList_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)GameAccountList_descriptor_), (Message_140712050*)g_0000000141E0F840, (const int*)g_00000001417CBBF8, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x38);
    SecurityStatus_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(27);
    SecurityStatus_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)SecurityStatus_descriptor_), (Message_140712050*)g_0000000141E0F870, (const int*)g_00000001417CB2C8_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x20);
    AccountState_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(28);
    AccountState_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)AccountState_descriptor_), (Message_140712050*)AccountState_default_instance_, (const int*)g_00000001417CAC60, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x88);
    AccountStateTagged_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(29);
    AccountStateTagged_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)AccountStateTagged_descriptor_), (Message_140712050*)AccountStateTagged_default_instance_, (const int*)g_000000014174A138_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x28);
    GameAccountState_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(30);
    GameAccountState_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)GameAccountState_descriptor_), (Message_140712050*)GameAccountState_default_instance_, (const int*)g_0000000141748AB8, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x38);
    GameAccountStateTagged_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(31);
    GameAccountStateTagged_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)GameAccountStateTagged_descriptor_), (Message_140712050*)GameAccountStateTagged_default_instance_, (const int*)g_000000014174A138_3, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x28);
    AuthorizedData_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(32);
    AuthorizedData_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)AuthorizedData_descriptor_), (Message_140712050*)AuthorizedData_default_instance_, (const int*)g_000000014174A138_4, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x30);
    IgrId_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(33);
    static const FieldOffsets<4> g_0000000141F71A30(MakeOffsets_141171540(reinterpret_cast<const DefaultOneof_141171540*>(g_0000000141F663B0)));
    IgrId_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71980(
        (const Descriptor_140712050*)((void*)IgrId_descriptor_), (Message_140712050*)g_0000000141E0F878, (const int*)g_0000000141F71A30.aOffsets, 0x10, 0x8, -1,
        g_0000000141F663B0, 0x20,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x28);
    IgrAddress_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(34);
    IgrAddress_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)IgrAddress_descriptor_), (Message_140712050*)IgrAddress_default_instance_, (const int*)g_000000014174A138_5, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x28);
    AccountPrivacySetting_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(35);
    AccountPrivacySetting_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)AccountPrivacySetting_descriptor_), (Message_140712050*)g_0000000141E0F810, (const int*)g_00000001417CB8C0, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x20);
    AccountInfo_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(36);
    AccountInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)AccountInfo_descriptor_), (Message_140712050*)AccountInfo_default_instance_, (const int*)g_00000001417CBCC0, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x68);
    RestrictionStatus_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(37);
    RestrictionStatus_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_140A71910(
        (const Descriptor_140712050*)((void*)RestrictionStatus_descriptor_), (Message_140712050*)g_0000000141E0F858, (const int*)g_000000014174E950_2, 0x10, 0x8, -1,
        DescriptorPool_140712050::generated_pool(), generated_factory(), 0x28);
    AccountPlatformRestrictionInfo_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(38);
    void* pMemory = Reflection_140A71910::operator new(sizeof(Reflection_140A71910));
    if (pMemory)
        AccountPlatformRestrictionInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new (pMemory) Reflection_140A71910(
            (const Descriptor_140712050*)((void*)AccountPlatformRestrictionInfo_descriptor_), (Message_140712050*)AccountPlatformRestrictionInfo_default_instance_, (const int*)g_000000014174A138_6, 0x10, 0x8, -1,
            DescriptorPool_140712050::generated_pool(), generated_factory(), 0x28);
    else
        AccountPlatformRestrictionInfo_reflection_ = nullptr;
}
