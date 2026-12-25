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
        (reinterpret_cast<String_1400357E0*>(&message_))->append(szText, N - 1);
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
void SetPool_1410ED090(const DescriptorPool_1406A2350* p) { g_0000000141E36940 = p; }
__forceinline const DescriptorPool_1406A2350* DescriptorPool_1406A2350::generated_pool()
{
    sub_0000000140A06AA0();
    return g_0000000141E36940;
}
// MessageFactory::generated_factory()
void* sub_00000001409F0070();   // 0x00000001409F0070

struct Message_1406A2350;
extern void* g_000000014167EDC8[];   // 0x000000014167EDC8


void* sub_0000000140B56FD0(unsigned long long nSize);   // 0x0000000140B56FD0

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
    __forceinline static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// MessageFactory::generated_factory
inline void* generated_factory() { return sub_00000001409F0070(); }

// The same class where the original build stopped inlining its constructor and operator new.
struct Reflection_1409F7C00
{
    char aData[0x50];

    Reflection_1409F7C00(const Descriptor_1406A2350* descriptor, Message_1406A2350* default_instance, const int* offsets, int has_bits_offset,
                         int unknown_fields_offset, int extensions_offset, const DescriptorPool_1406A2350* pool, void* factory, int object_size);   // 0x00000001409F7C00

    static void* operator new(unsigned long long nSize) noexcept { return sub_0000000140B56FD0(nSize); }
    static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
};

// The constructor with a oneof, likewise.
struct Reflection_1409F7C70
{
    char aData[0x50];

    Reflection_1409F7C70(const Descriptor_1406A2350* descriptor, Message_1406A2350* default_instance, const int* offsets, int has_bits_offset,
                         int unknown_fields_offset, int extensions_offset, const void* default_oneof_instance, int oneof_case_offset,
                         const DescriptorPool_1406A2350* pool, void* factory, int object_size);   // 0x00000001409F7C70

    static void* operator new(unsigned long long nSize) noexcept { return sub_0000000140B56FD0(nSize); }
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
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();   // 0x00000001410EFAA0
// the messages' descriptors, reflections, default instances and field offsets
namespace google { namespace protobuf { class Descriptor; } }
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::Descriptor* AccountId_descriptor_;   // 0x0000000141E771C0
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountId_reflection_;   // 0x0000000141E77020
extern void* g_0000000141D206D8;   // 0x0000000141D206D8
extern const int g_000000014165D0F0[];   // 0x000000014165D0F0
extern const ::google::protobuf::Descriptor* AccountLicense_descriptor_;   // 0x0000000141E770E0
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountLicense_reflection_;   // 0x0000000141E770D8
extern void* g_0000000141D20670;   // 0x0000000141D20670
extern const int g_0000000141661E38[];   // 0x0000000141661E38
extern const ::google::protobuf::Descriptor* GameAccountHandle_descriptor_;   // 0x0000000141E770A0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountHandle_reflection_;   // 0x0000000141E77218
extern void* g_0000000141D206E8;   // 0x0000000141D206E8
extern const int g_00000001416DEAF8[];   // 0x00000001416DEAF8
extern const ::google::protobuf::Descriptor* AccountReference_descriptor_;   // 0x0000000141E77090
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountReference_reflection_;   // 0x0000000141E77148
extern void* AccountReference_default_instance_;   // 0x0000000141D20650
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001416DE0C8[];   // 0x00000001416DE0C8
extern const ::google::protobuf::Descriptor* Identity_descriptor_;   // 0x0000000141E77168
extern const ::google::protobuf::internal::GeneratedMessageReflection* Identity_reflection_;   // 0x0000000141E77178
extern void* Identity_default_instance_;   // 0x0000000141D20718
extern const int g_000000014165D550[];   // 0x000000014165D550
extern const ::google::protobuf::Descriptor* ProgramTag_descriptor_;   // 0x0000000141E77150
extern const ::google::protobuf::internal::GeneratedMessageReflection* ProgramTag_reflection_;   // 0x0000000141E77080
extern void* g_0000000141D206E0;   // 0x0000000141D206E0
extern const int g_00000001416825B8[];   // 0x00000001416825B8
extern const ::google::protobuf::Descriptor* RegionTag_descriptor_;   // 0x0000000141E76FE0
extern const ::google::protobuf::internal::GeneratedMessageReflection* RegionTag_reflection_;   // 0x0000000141E77000
extern void* g_0000000141D20700;   // 0x0000000141D20700
extern const int g_00000001416825B8_2[];   // 0x00000001416825B8
extern const ::google::protobuf::Descriptor* AccountFieldTags_descriptor_;   // 0x0000000141E771D0
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountFieldTags_reflection_;   // 0x0000000141E77038
extern void* g_0000000141D206F8;   // 0x0000000141D206F8
extern const int g_00000001416DE9A8[];   // 0x00000001416DE9A8
extern const ::google::protobuf::Descriptor* GameAccountFieldTags_descriptor_;   // 0x0000000141E77130
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountFieldTags_reflection_;   // 0x0000000141E77208
extern void* g_0000000141D206B8;   // 0x0000000141D206B8
extern const int g_00000001416DD6E8[];   // 0x00000001416DD6E8
extern const ::google::protobuf::Descriptor* AccountFieldOptions_descriptor_;   // 0x0000000141E77070
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountFieldOptions_reflection_;   // 0x0000000141E771E8
extern void* g_0000000141D20680;   // 0x0000000141D20680
extern const int g_00000001416DE670[];   // 0x00000001416DE670
extern const ::google::protobuf::Descriptor* GameAccountFieldOptions_descriptor_;   // 0x0000000141E77188
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountFieldOptions_reflection_;   // 0x0000000141E77198
extern void* g_0000000141D20668;   // 0x0000000141D20668
extern const int g_00000001416DDA30[];   // 0x00000001416DDA30
extern const ::google::protobuf::Descriptor* SubscriberReference_descriptor_;   // 0x0000000141E771B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscriberReference_reflection_;   // 0x0000000141E77120
extern void* SubscriberReference_default_instance_;   // 0x0000000141D20638
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001416DD790[];   // 0x00000001416DD790
extern const ::google::protobuf::Descriptor* OptIns_descriptor_;   // 0x0000000141E77018
extern const ::google::protobuf::internal::GeneratedMessageReflection* OptIns_reflection_;   // 0x0000000141E77008
extern void* g_0000000141D20690;   // 0x0000000141D20690
extern const int g_000000014165D0F0_2[];   // 0x000000014165D0F0
extern const ::google::protobuf::Descriptor* AccountLevelInfo_descriptor_;   // 0x0000000141E77050
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountLevelInfo_reflection_;   // 0x0000000141E77180
extern void* default_instance_;   // 0x0000000141D206D0
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001416DDF30[];   // 0x00000001416DDF30
extern const ::google::protobuf::Descriptor* PrivacyInfo_descriptor_;   // 0x0000000141E77088
extern const ::google::protobuf::internal::GeneratedMessageReflection* PrivacyInfo_reflection_;   // 0x0000000141E77110
extern void* g_0000000141D205F8;   // 0x0000000141D205F8
extern const int g_00000001416DE0B0[];   // 0x00000001416DE0B0
extern const ::google::protobuf::Descriptor* ParentalControlInfo_descriptor_;   // 0x0000000141E77230
extern const ::google::protobuf::internal::GeneratedMessageReflection* ParentalControlInfo_reflection_;   // 0x0000000141E76FF8
extern void* ParentalControlInfo_default_instance_;   // 0x0000000141D206A8
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001416DEBA8[];   // 0x00000001416DEBA8
extern const ::google::protobuf::Descriptor* PlayScheduleRestriction_descriptor_;   // 0x0000000141E77030
extern const ::google::protobuf::internal::GeneratedMessageReflection* PlayScheduleRestriction_reflection_;   // 0x0000000141E77248
extern void* PlayScheduleRestriction_default_instance_;   // 0x0000000141D20658
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001416DE9A0[];   // 0x00000001416DE9A0
extern const ::google::protobuf::Descriptor* GameLevelInfo_descriptor_;   // 0x0000000141E77160
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameLevelInfo_reflection_;   // 0x0000000141E77048
extern void* GameLevelInfo_default_instance_;   // 0x0000000141D20708
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001416DE648[];   // 0x00000001416DE648
extern const ::google::protobuf::Descriptor* GameTimeInfo_descriptor_;   // 0x0000000141E770C8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameTimeInfo_reflection_;   // 0x0000000141E77068
extern void* g_0000000141D20688;   // 0x0000000141D20688
extern const int g_00000001416DE178[];   // 0x00000001416DE178
extern const ::google::protobuf::Descriptor* GameTimeRemainingInfo_descriptor_;   // 0x0000000141E77200
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameTimeRemainingInfo_reflection_;   // 0x0000000141E770A8
extern void* g_0000000141D206B0;   // 0x0000000141D206B0
extern const int g_00000001416DD6E8_2[];   // 0x00000001416DD6E8
extern const ::google::protobuf::Descriptor* GameStatus_descriptor_;   // 0x0000000141E77040
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameStatus_reflection_;   // 0x0000000141E77190
extern void* g_0000000141D20698;   // 0x0000000141D20698
extern const int g_00000001416DEBC8[];   // 0x00000001416DEBC8
extern const ::google::protobuf::Descriptor* RAFInfo_descriptor_;   // 0x0000000141E77210
extern const ::google::protobuf::internal::GeneratedMessageReflection* RAFInfo_reflection_;   // 0x0000000141E771A0
extern void* RAFInfo_default_instance_;   // 0x0000000141D20610
// iblis: differs the same object, seen through the types this unit names
extern const int g_000000014165D0F0_3[];   // 0x000000014165D0F0
extern const ::google::protobuf::Descriptor* GameSessionInfo_descriptor_;   // 0x0000000141E770B0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameSessionInfo_reflection_;   // 0x0000000141E77010
extern void* GameSessionInfo_default_instance_;   // 0x0000000141D20630
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001416DDE70[];   // 0x00000001416DDE70
extern const ::google::protobuf::Descriptor* GameSessionUpdateInfo_descriptor_;   // 0x0000000141E771E0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameSessionUpdateInfo_reflection_;   // 0x0000000141E77060
extern void* GameSessionUpdateInfo_default_instance_;   // 0x0000000141D206A0
// iblis: differs the same object, seen through the types this unit names
extern const int g_000000014165D0F0_4[];   // 0x000000014165D0F0
extern const ::google::protobuf::Descriptor* GameSessionLocation_descriptor_;   // 0x0000000141E77098
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameSessionLocation_reflection_;   // 0x0000000141E770C0
extern void* GameSessionLocation_default_instance_;   // 0x0000000141D20628
// iblis: differs the same object, seen through the types this unit names
extern const int g_0000000141683010[];   // 0x0000000141683010
extern const ::google::protobuf::Descriptor* CAIS_descriptor_;   // 0x0000000141E76FD8
extern const ::google::protobuf::internal::GeneratedMessageReflection* CAIS_reflection_;   // 0x0000000141E771C8
extern void* g_0000000141D206F0;   // 0x0000000141D206F0
extern const int g_00000001416DEAF8_2[];   // 0x00000001416DEAF8
extern const ::google::protobuf::Descriptor* GameAccountList_descriptor_;   // 0x0000000141E76FF0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountList_reflection_;   // 0x0000000141E77238
extern void* g_0000000141D20660;   // 0x0000000141D20660
extern const int g_00000001416DEB08[];   // 0x00000001416DEB08
extern const ::google::protobuf::Descriptor* SecurityStatus_descriptor_;   // 0x0000000141E77250
extern const ::google::protobuf::internal::GeneratedMessageReflection* SecurityStatus_reflection_;   // 0x0000000141E771F8
extern void* g_0000000141D20618;   // 0x0000000141D20618
extern const int g_00000001416DDA30_2[];   // 0x00000001416DDA30
extern const ::google::protobuf::Descriptor* AccountState_descriptor_;   // 0x0000000141E77138
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountState_reflection_;   // 0x0000000141E77078
extern void* AccountState_default_instance_;   // 0x0000000141D20710
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001416DD848[];   // 0x00000001416DD848
extern const ::google::protobuf::Descriptor* AccountStateTagged_descriptor_;   // 0x0000000141E77108
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountStateTagged_reflection_;   // 0x0000000141E76FE8
extern void* AccountStateTagged_default_instance_;   // 0x0000000141D20648
// iblis: differs the same object, seen through the types this unit names
extern const int g_000000014165D550_2[];   // 0x000000014165D550
extern const ::google::protobuf::Descriptor* GameAccountState_descriptor_;   // 0x0000000141E77170
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountState_reflection_;   // 0x0000000141E770F8
extern void* GameAccountState_default_instance_;   // 0x0000000141D20640
// iblis: differs the same object, seen through the types this unit names
extern const int g_000000014165BEB8[];   // 0x000000014165BEB8
extern const ::google::protobuf::Descriptor* GameAccountStateTagged_descriptor_;   // 0x0000000141E770B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountStateTagged_reflection_;   // 0x0000000141E77220
extern void* GameAccountStateTagged_default_instance_;   // 0x0000000141D205E8
// iblis: differs the same object, seen through the types this unit names
extern const int g_000000014165D550_3[];   // 0x000000014165D550
extern const ::google::protobuf::Descriptor* AuthorizedData_descriptor_;   // 0x0000000141E77240
extern const ::google::protobuf::internal::GeneratedMessageReflection* AuthorizedData_reflection_;   // 0x0000000141E77028
extern void* AuthorizedData_default_instance_;   // 0x0000000141D20608
// iblis: differs the same object, seen through the types this unit names
extern const int g_000000014165D550_4[];   // 0x000000014165D550
extern const ::google::protobuf::Descriptor* IgrId_descriptor_;   // 0x0000000141E771A8
extern const ::google::protobuf::internal::GeneratedMessageReflection* IgrId_reflection_;   // 0x0000000141E771B0
extern void* g_0000000141D20620;   // 0x0000000141D20620
extern const ::google::protobuf::Descriptor* IgrAddress_descriptor_;   // 0x0000000141E77100
extern const ::google::protobuf::internal::GeneratedMessageReflection* IgrAddress_reflection_;   // 0x0000000141E770E8
extern void* IgrAddress_default_instance_;   // 0x0000000141D206C0
// iblis: differs the same object, seen through the types this unit names
extern const int g_000000014165D550_5[];   // 0x000000014165D550
extern const ::google::protobuf::Descriptor* AccountPrivacySetting_descriptor_;   // 0x0000000141E77118
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountPrivacySetting_reflection_;   // 0x0000000141E77228
extern void* g_0000000141D205F0;   // 0x0000000141D205F0
extern const int g_00000001416DE860[];   // 0x00000001416DE860
extern const ::google::protobuf::Descriptor* AccountInfo_descriptor_;   // 0x0000000141E77128
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountInfo_reflection_;   // 0x0000000141E771D8
extern void* AccountInfo_default_instance_;   // 0x0000000141D20600
// iblis: differs the same object, seen through the types this unit names
extern const int g_00000001416DEC80[];   // 0x00000001416DEC80
extern const ::google::protobuf::Descriptor* RestrictionStatus_descriptor_;   // 0x0000000141E770F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* RestrictionStatus_reflection_;   // 0x0000000141E771F0
extern void* g_0000000141D20678;   // 0x0000000141D20678
extern const int g_0000000141661E38_2[];   // 0x0000000141661E38
extern const ::google::protobuf::Descriptor* AccountPlatformRestrictionInfo_descriptor_;   // 0x0000000141E77158
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountPlatformRestrictionInfo_reflection_;   // 0x0000000141E77058
extern void* AccountPlatformRestrictionInfo_default_instance_;   // 0x0000000141D206C8
// iblis: differs the same object, seen through the types this unit names
extern const int g_000000014165D550_6[];   // 0x000000014165D550
extern void* g_0000000141E77140;   // 0x0000000141E77140
struct DefaultOneof_1410ED090
{
    const void* p00;                                // 0x00
    const void* p08;                                // 0x08
    const void* p10;                                // 0x10
    const void* p18;                                // 0x18
};
__forceinline FieldOffsets<4> MakeOffsets_1410ED090(const DefaultOneof_1410ED090* pOneof)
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
// 0x00000001410ED090
void sub_00000001410ED090()
{
    protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2faccount_types_2eproto();
    const DescriptorPool_1406A2350* pool = DescriptorPool_1406A2350::generated_pool();
    const FileDescriptor_1406A2350* file = pool->FindFileByName(ProtoName_1406A2350("bgs/low/pb/client/account_types.proto"));
#line 164 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\account_types.pb.cc"
    GOOGLE_CHECK(file != NULL);
    AccountId_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(0);
    GeneratedMessageReflection_1406A2350* pReflection1 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)AccountId_descriptor_, (Message_1406A2350* const&)g_0000000141D206D8, (const int*)g_000000014165D0F0, 0x10, 0x8, -1, 0x20);
    void* pDescriptor1 = (void*)file->message_type(1);
    AccountId_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection1;
    AccountLicense_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor1;
    GeneratedMessageReflection_1406A2350* pReflection3 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)AccountLicense_descriptor_, (Message_1406A2350* const&)g_0000000141D20670, (const int*)g_0000000141661E38, 0x10, 0x8, -1, 0x28);
    void* pDescriptor3 = (void*)file->message_type(2);
    AccountLicense_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection3;
    GameAccountHandle_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor3;
    GeneratedMessageReflection_1406A2350* pReflection5 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GameAccountHandle_descriptor_, (Message_1406A2350* const&)g_0000000141D206E8, (const int*)g_00000001416DEAF8, 0x10, 0x8, -1, 0x28);
    void* pDescriptor5 = (void*)file->message_type(3);
    GameAccountHandle_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection5;
    AccountReference_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor5;
    GeneratedMessageReflection_1406A2350* pReflection7 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)AccountReference_descriptor_, (Message_1406A2350* const&)AccountReference_default_instance_, (const int*)g_00000001416DE0C8, 0x10, 0x8, -1, 0x40);
    void* pDescriptor7 = (void*)file->message_type(4);
    AccountReference_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection7;
    Identity_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor7;
    GeneratedMessageReflection_1406A2350* pReflection9 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)Identity_descriptor_, (Message_1406A2350* const&)Identity_default_instance_, (const int*)g_000000014165D550, 0x10, 0x8, -1, 0x28);
    void* pDescriptor9 = (void*)file->message_type(5);
    Identity_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection9;
    ProgramTag_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor9;
    GeneratedMessageReflection_1406A2350* pReflection11 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ProgramTag_descriptor_, (Message_1406A2350* const&)g_0000000141D206E0, (const int*)g_00000001416825B8, 0x10, 0x8, -1, 0x20);
    void* pDescriptor11 = (void*)file->message_type(6);
    ProgramTag_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection11;
    RegionTag_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor11;
    GeneratedMessageReflection_1406A2350* pReflection13 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)RegionTag_descriptor_, (Message_1406A2350* const&)g_0000000141D20700, (const int*)g_00000001416825B8_2, 0x10, 0x8, -1, 0x20);
    void* pDescriptor13 = (void*)file->message_type(7);
    RegionTag_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection13;
    AccountFieldTags_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor13;
    GeneratedMessageReflection_1406A2350* pReflection15 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)AccountFieldTags_descriptor_, (Message_1406A2350* const&)g_0000000141D206F8, (const int*)g_00000001416DE9A8, 0x10, 0x8, -1, 0x70);
    void* pDescriptor15 = (void*)file->message_type(8);
    AccountFieldTags_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection15;
    GameAccountFieldTags_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor15;
    GeneratedMessageReflection_1406A2350* pReflection17 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GameAccountFieldTags_descriptor_, (Message_1406A2350* const&)g_0000000141D206B8, (const int*)g_00000001416DD6E8, 0x10, 0x8, -1, 0x28);
    void* pDescriptor17 = (void*)file->message_type(9);
    GameAccountFieldTags_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection17;
    AccountFieldOptions_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor17;
    GeneratedMessageReflection_1406A2350* pReflection19 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)AccountFieldOptions_descriptor_, (Message_1406A2350* const&)g_0000000141D20680, (const int*)g_00000001416DE670, 0x10, 0x8, -1, 0x20);
    void* pDescriptor19 = (void*)file->message_type(10);
    AccountFieldOptions_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection19;
    GameAccountFieldOptions_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor19;
    GeneratedMessageReflection_1406A2350* pReflection21 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GameAccountFieldOptions_descriptor_, (Message_1406A2350* const&)g_0000000141D20668, (const int*)g_00000001416DDA30, 0x10, 0x8, -1, 0x20);
    void* pDescriptor21 = (void*)file->message_type(11);
    GameAccountFieldOptions_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection21;
    SubscriberReference_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor21;
    GeneratedMessageReflection_1406A2350* pReflection23 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)SubscriberReference_descriptor_, (Message_1406A2350* const&)SubscriberReference_default_instance_, (const int*)g_00000001416DD790, 0x10, 0x8, -1, 0x50);
    void* pDescriptor23 = (void*)file->message_type(12);
    SubscriberReference_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection23;
    OptIns_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor23;
    GeneratedMessageReflection_1406A2350* pReflection25 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)OptIns_descriptor_, (Message_1406A2350* const&)g_0000000141D20690, (const int*)g_000000014165D0F0_2, 0x10, 0x8, -1, 0x30);
    void* pDescriptor25 = (void*)file->message_type(13);
    OptIns_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection25;
    AccountLevelInfo_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor25;
    GeneratedMessageReflection_1406A2350* pReflection27 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)AccountLevelInfo_descriptor_, (Message_1406A2350* const&)default_instance_, (const int*)g_00000001416DDF30, 0x10, 0x8, -1, 0x80);
    void* pDescriptor27 = (void*)file->message_type(14);
    AccountLevelInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection27;
    PrivacyInfo_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor27;
    GeneratedMessageReflection_1406A2350* pReflection29 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)PrivacyInfo_descriptor_, (Message_1406A2350* const&)g_0000000141D205F8, (const int*)g_00000001416DE0B0, 0x10, 0x8, -1, 0x20);
    void* pDescriptor29 = (void*)file->message_type(15);
    PrivacyInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection29;
    ParentalControlInfo_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor29;
    GeneratedMessageReflection_1406A2350* pReflection31 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)ParentalControlInfo_descriptor_, (Message_1406A2350* const&)ParentalControlInfo_default_instance_, (const int*)g_00000001416DEBA8, 0x10, 0x8, -1, 0x40);
    void* pDescriptor31 = (void*)file->message_type(16);
    ParentalControlInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection31;
    PlayScheduleRestriction_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor31;
    GeneratedMessageReflection_1406A2350* pReflection33 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)PlayScheduleRestriction_descriptor_, (Message_1406A2350* const&)PlayScheduleRestriction_default_instance_, (const int*)g_00000001416DE9A0, 0x10, 0x8, -1, 0x30);
    void* pDescriptor33 = (void*)file->message_type(17);
    PlayScheduleRestriction_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection33;
    GameLevelInfo_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor33;
    GeneratedMessageReflection_1406A2350* pReflection35 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)GameLevelInfo_descriptor_, (Message_1406A2350* const&)GameLevelInfo_default_instance_, (const int*)g_00000001416DE648, 0x10, 0x8, -1, 0x50);
    void* pDescriptor35 = (void*)file->message_type(18);
    GameLevelInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)pReflection35;
    GameTimeInfo_descriptor_ = (const ::google::protobuf::Descriptor*)pDescriptor35;
    GameTimeInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new (GeneratedMessageReflection_1406A2350::operator new(sizeof(GeneratedMessageReflection_1406A2350))) Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)GameTimeInfo_descriptor_), (Message_1406A2350*)g_0000000141D20688, (const int*)g_00000001416DE178, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x28);
    GameTimeRemainingInfo_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(19);
    GameTimeRemainingInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)GameTimeRemainingInfo_descriptor_), (Message_1406A2350*)g_0000000141D206B0, (const int*)g_00000001416DD6E8_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x28);
    GameStatus_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(20);
    GameStatus_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)GameStatus_descriptor_), (Message_1406A2350*)g_0000000141D20698, (const int*)g_00000001416DEBC8, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x28);
    RAFInfo_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(21);
    RAFInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)RAFInfo_descriptor_), (Message_1406A2350*)RAFInfo_default_instance_, (const int*)g_000000014165D0F0_3, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x20);
    GameSessionInfo_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(22);
    GameSessionInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)GameSessionInfo_descriptor_), (Message_1406A2350*)GameSessionInfo_default_instance_, (const int*)g_00000001416DDE70, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x40);
    GameSessionUpdateInfo_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(23);
    GameSessionUpdateInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)GameSessionUpdateInfo_descriptor_), (Message_1406A2350*)GameSessionUpdateInfo_default_instance_, (const int*)g_000000014165D0F0_4, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x20);
    GameSessionLocation_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(24);
    GameSessionLocation_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)GameSessionLocation_descriptor_), (Message_1406A2350*)GameSessionLocation_default_instance_, (const int*)g_0000000141683010, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x30);
    CAIS_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(25);
    CAIS_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)CAIS_descriptor_), (Message_1406A2350*)g_0000000141D206F0, (const int*)g_00000001416DEAF8_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x28);
    GameAccountList_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(26);
    GameAccountList_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)GameAccountList_descriptor_), (Message_1406A2350*)g_0000000141D20660, (const int*)g_00000001416DEB08, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x38);
    SecurityStatus_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(27);
    SecurityStatus_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)SecurityStatus_descriptor_), (Message_1406A2350*)g_0000000141D20618, (const int*)g_00000001416DDA30_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x20);
    AccountState_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(28);
    AccountState_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)AccountState_descriptor_), (Message_1406A2350*)AccountState_default_instance_, (const int*)g_00000001416DD848, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x88);
    AccountStateTagged_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(29);
    AccountStateTagged_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)AccountStateTagged_descriptor_), (Message_1406A2350*)AccountStateTagged_default_instance_, (const int*)g_000000014165D550_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x28);
    GameAccountState_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(30);
    GameAccountState_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)GameAccountState_descriptor_), (Message_1406A2350*)GameAccountState_default_instance_, (const int*)g_000000014165BEB8, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x38);
    GameAccountStateTagged_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(31);
    GameAccountStateTagged_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)GameAccountStateTagged_descriptor_), (Message_1406A2350*)GameAccountStateTagged_default_instance_, (const int*)g_000000014165D550_3, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x28);
    AuthorizedData_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(32);
    AuthorizedData_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)AuthorizedData_descriptor_), (Message_1406A2350*)AuthorizedData_default_instance_, (const int*)g_000000014165D550_4, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x30);
    IgrId_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(33);
    static const FieldOffsets<4> g_0000000141E827E0(MakeOffsets_1410ED090(reinterpret_cast<const DefaultOneof_1410ED090*>(g_0000000141E77140)));
    IgrId_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C70(
        (const Descriptor_1406A2350*)((void*)IgrId_descriptor_), (Message_1406A2350*)g_0000000141D20620, (const int*)g_0000000141E827E0.aOffsets, 0x10, 0x8, -1,
        g_0000000141E77140, 0x20,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x28);
    IgrAddress_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(34);
    IgrAddress_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)IgrAddress_descriptor_), (Message_1406A2350*)IgrAddress_default_instance_, (const int*)g_000000014165D550_5, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x28);
    AccountPrivacySetting_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(35);
    AccountPrivacySetting_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)AccountPrivacySetting_descriptor_), (Message_1406A2350*)g_0000000141D205F0, (const int*)g_00000001416DE860, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x20);
    AccountInfo_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(36);
    AccountInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)AccountInfo_descriptor_), (Message_1406A2350*)AccountInfo_default_instance_, (const int*)g_00000001416DEC80, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x68);
    RestrictionStatus_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(37);
    RestrictionStatus_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new Reflection_1409F7C00(
        (const Descriptor_1406A2350*)((void*)RestrictionStatus_descriptor_), (Message_1406A2350*)g_0000000141D20678, (const int*)g_0000000141661E38_2, 0x10, 0x8, -1,
        DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x28);
    AccountPlatformRestrictionInfo_descriptor_ = (const ::google::protobuf::Descriptor*)file->message_type(38);
    void* pMemory = Reflection_1409F7C00::operator new(sizeof(Reflection_1409F7C00));
    if (pMemory)
        AccountPlatformRestrictionInfo_reflection_ = (const ::google::protobuf::internal::GeneratedMessageReflection*)new (pMemory) Reflection_1409F7C00(
            (const Descriptor_1406A2350*)((void*)AccountPlatformRestrictionInfo_descriptor_), (Message_1406A2350*)AccountPlatformRestrictionInfo_default_instance_, (const int*)g_000000014165D550_6, 0x10, 0x8, -1,
            DescriptorPool_1406A2350::generated_pool(), generated_factory(), 0x28);
    else
        AccountPlatformRestrictionInfo_reflection_ = nullptr;
}
