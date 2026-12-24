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
void sub_000000014005EEE0(void* pOwner, void* pData, __int64 nCount);   // 0x000000014005EEE0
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
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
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
        sub_000000014005EEE0((void*)&message_, (void*)szText, (__int64)(N - 1));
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

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

struct GeneratedMessageReflection_1406A2350
{
    void** pVtbl;                                   // 0x00
    const Descriptor_1406A2350* descriptor_;        // 0x08
    const Message_1406A2350* g_0000000141D20968;     // 0x10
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
        const DescriptorPool_1406A2350* const& descriptor_pool = DescriptorPool_1406A2350::generated_pool();
        descriptor_ = descriptor;
        g_0000000141D20968 = default_instance;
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
    // with a oneof
    __forceinline GeneratedMessageReflection_1406A2350(const Descriptor_1406A2350* const& descriptor, Message_1406A2350* const& default_instance,
                                         const int offsets[], int has_bits_offset, int unknown_fields_offset, int extensions_offset,
                                         const void* const& default_oneof_instance, int oneof_case_offset,
                                         int object_size)
    {
        void* factory = sub_00000001409F0070();
        const DescriptorPool_1406A2350* const& descriptor_pool = DescriptorPool_1406A2350::generated_pool();
        descriptor_ = descriptor;
        const Message_1406A2350* i = default_instance;
        offsets_ = offsets;
        const DescriptorPool_1406A2350* p = descriptor_pool;
        _ReadWriteBarrier();
        g_0000000141D20968 = i;
        default_oneof_instance_ = default_oneof_instance;
        pVtbl = g_000000014167EDC8;
        has_bits_offset_ = has_bits_offset;
        oneof_case_offset_ = oneof_case_offset;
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
void protobuf_AddDesc_1411422D0();   // 0x00000001411422D0
// the messages' descriptors, reflections, default instances and field offsets
extern void* g_0000000141E77748;   // 0x0000000141E77748
struct Deletable_0000000141112BA0;
struct Message_141D20968
{
    static Deletable_0000000141112BA0* g_0000000141D20968;   // 0x0000000141D20968
};
// the offsets of a message's fields, and of a oneof's fields in its default instance
#define MESSAGE_FIELD_OFFSET(TYPE, FIELD) \
    static_cast<int>(reinterpret_cast<const char*>(&reinterpret_cast<const TYPE*>(16)->FIELD) - reinterpret_cast<const char*>(16))
#define DEFAULT_ONEOF_FIELD_OFFSET(ONEOF, FIELD) \
    static_cast<int>(reinterpret_cast<const char*>(&(ONEOF->FIELD)) - reinterpret_cast<const char*>(ONEOF))
struct Message_141141C30
{
    char unk0x00[0x18];
    void* p18;                                      // 0x18
};
struct DefaultOneof_141141C30
{
    const void* p00;                                // 0x00
    const void* p08;                                // 0x08
    const void* p10;                                // 0x10
    const void* p18;                                // 0x18
    const void* p20;                                // 0x20
    const void* p28;                                // 0x28
};
extern const DefaultOneof_141141C30* g_0000000141E77720;   // 0x0000000141E77720
extern void* g_0000000141E77738;   // 0x0000000141E77738
extern void* g_0000000141E77740;   // 0x0000000141E77740
struct Message_141D20960
{
    static Deletable_0000000141112BA0* g_0000000141D20968;   // 0x0000000141D20960
};
extern const int g_000000014165D550[];   // 0x000000014165D550
extern void* g_0000000141E77728;   // 0x0000000141E77728
extern void* g_0000000141E77710;   // 0x0000000141E77710
extern void* g_0000000141E77718;   // 0x0000000141E77718
extern Deletable_0000000141112BA0* g_0000000141D20970;   // 0x0000000141D20970
extern const int g_00000001416DEB08[];   // 0x00000001416DEB08

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x0000000141141C30
void sub_0000000141141C30()
{
    protobuf_AddDesc_1411422D0();
    const DescriptorPool_1406A2350* pool = DescriptorPool_1406A2350::generated_pool();
    const FileDescriptor_1406A2350* file = pool->FindFileByName(ProtoName_1406A2350("bgs/low/pb/client/api/client/v2/attribute_types.proto"));
#line 57 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\attribute_types.pb.cc"
    GOOGLE_CHECK(file != NULL);
    g_0000000141E77748 = (void*)file->message_type(0);
    static const int g_0000000141E827F8[7] = {
        (_ReadWriteBarrier(), DEFAULT_ONEOF_FIELD_OFFSET(g_0000000141E77720, p00)),
        DEFAULT_ONEOF_FIELD_OFFSET(g_0000000141E77720, p08),
        DEFAULT_ONEOF_FIELD_OFFSET(g_0000000141E77720, p10),
        DEFAULT_ONEOF_FIELD_OFFSET(g_0000000141E77720, p18),
        DEFAULT_ONEOF_FIELD_OFFSET(g_0000000141E77720, p20),
        DEFAULT_ONEOF_FIELD_OFFSET(g_0000000141E77720, p28),
        MESSAGE_FIELD_OFFSET(Message_141141C30, p18),
    };
    GeneratedMessageReflection_1406A2350* pReflection1 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)g_0000000141E77748, (Message_1406A2350* const&)Message_141D20968::g_0000000141D20968, g_0000000141E827F8, 0x10, 0x8, -1,
        reinterpret_cast<const void* const&>(g_0000000141E77720), 0x20, 0x28);
    void* pDescriptor1 = (void*)file->message_type(1);
    g_0000000141E77738 = pReflection1;
    g_0000000141E77740 = pDescriptor1;
    GeneratedMessageReflection_1406A2350* pReflection3 = new GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)g_0000000141E77740, (Message_1406A2350* const&)Message_141D20960::g_0000000141D20968, (const int*)g_000000014165D550, 0x10, 0x8, -1, 0x28);
    void* pDescriptor3 = (void*)file->message_type(2);
    g_0000000141E77728 = pReflection3;
    g_0000000141E77710 = pDescriptor3;
    void* pMemory = GeneratedMessageReflection_1406A2350::operator new(sizeof(GeneratedMessageReflection_1406A2350));
    if (pMemory)
        g_0000000141E77718 = new (pMemory) GeneratedMessageReflection_1406A2350(
        (const Descriptor_1406A2350* const&)g_0000000141E77710, (Message_1406A2350* const&)g_0000000141D20970, (const int*)g_00000001416DEB08, 0x10, 0x8, -1, 0x38);
    else
        g_0000000141E77718 = nullptr;
}
