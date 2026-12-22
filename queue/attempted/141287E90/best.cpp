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
void sub_000000014005F130(void* pOwner, void* pData, __int64 nCount);   // 0x000000014005F130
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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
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
        sub_000000014005F130((void*)&message_, (void*)szText, (__int64)(N - 1));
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

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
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
        const DescriptorPool_140712050* const& descriptor_pool = DescriptorPool_140712050::generated_pool();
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
    // with a oneof
    __forceinline GeneratedMessageReflection_140712050(const Descriptor_140712050* const& descriptor, Message_140712050* const& default_instance,
                                         const int offsets[], int has_bits_offset, int unknown_fields_offset, int extensions_offset,
                                         const void* const& default_oneof_instance, int oneof_case_offset,
                                         int object_size)
    {
        void* factory = sub_0000000140A69D80();
        const DescriptorPool_140712050* const& descriptor_pool = DescriptorPool_140712050::generated_pool();
        descriptor_ = descriptor;
        const Message_140712050* i = default_instance;
        offsets_ = offsets;
        
        const DescriptorPool_140712050* p = descriptor_pool;
        _ReadWriteBarrier();
        default_instance_ = i;
        default_oneof_instance_ = default_oneof_instance;
        pVtbl = g_000000014176BFB8;
        has_bits_offset_ = has_bits_offset;
        oneof_case_offset_ = oneof_case_offset;
        unknown_fields_offset_ = unknown_fields_offset;
        extensions_offset_ = extensions_offset;
        object_size_ = object_size;
        descriptor_pool_ = p == nullptr ? DescriptorPool_140712050::generated_pool() : p;
        message_factory_ = factory;
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// protobuf_AddDesc of the file.
void protobuf_AddDesc_141288510();   // 0x0000000141288510
// the messages' descriptors, reflections, default instances and field offsets
extern void* g_0000000141F67AA8;   // 0x0000000141F67AA8
struct Deletable_0000000141202AD0;
extern Deletable_0000000141202AD0* g_0000000141E10370;   // 0x0000000141E10370
// the offsets of a message's fields, and of a oneof's fields in its default instance
#define MESSAGE_FIELD_OFFSET(TYPE, FIELD) \
    static_cast<int>(reinterpret_cast<const char*>(&reinterpret_cast<const TYPE*>(16)->FIELD) - reinterpret_cast<const char*>(16))
#define DEFAULT_ONEOF_FIELD_OFFSET(ONEOF, FIELD) \
    static_cast<int>(reinterpret_cast<const char*>(&(ONEOF->FIELD)) - reinterpret_cast<const char*>(ONEOF))

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline int Barrier(int n) { _ReadWriteBarrier(); return n; }

struct Message_141E10370
{
    char unk0x00[0x18];
    void* p18;                                      // 0x18
    void* p20;                                      // 0x20
    void* p28;                                      // 0x28
    void* p30;                                      // 0x30
    void* p38;                                      // 0x38
};
struct DefaultOneof_141287E90
{
    const void* p00;                                // 0x00
    const void* p08;                                // 0x08
};
extern const DefaultOneof_141287E90* g_0000000141F67A78;   // 0x0000000141F67A78
extern void* g_0000000141F67A88;   // 0x0000000141F67A88
extern void* g_0000000141F67A80;   // 0x0000000141F67A80
struct Message_141E10368
{
    static Deletable_0000000141202AD0* g_0000000141E10378;   // 0x0000000141E10368
};
extern int g_000000014174B8D0[];   // 0x000000014174B8D0
extern void* g_0000000141F67AA0;   // 0x0000000141F67AA0
extern void* g_0000000141F67AB0;   // 0x0000000141F67AB0
extern void* g_0000000141F67A98;   // 0x0000000141F67A98
struct Message_141E10378
{
    static Deletable_0000000141202AD0* g_0000000141E10378;   // 0x0000000141E10378
};
extern const int g_00000001417519E0[];   // 0x00000001417519E0

// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x0000000141287E90
void sub_0000000141287E90()
{
    protobuf_AddDesc_141288510();
    const DescriptorPool_140712050* pPool = DescriptorPool_140712050::generated_pool();
    const FileDescriptor_140712050* file = pPool->FindFileByName(ProtoName_140712050("bgs/low/pb/client/api/client/v2/authentication_types.proto"));
#line 54 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\authentication_types.pb.cc"
    GOOGLE_CHECK(file != NULL);
    g_0000000141F67AA8 = (void*)file->message_type(0);
    static const int g_0000000141D37FA0[7] = {
        MESSAGE_FIELD_OFFSET(Message_141E10370, p18),
        MESSAGE_FIELD_OFFSET(Message_141E10370, p20),
        MESSAGE_FIELD_OFFSET(Message_141E10370, p28),
        (_ReadWriteBarrier(), DEFAULT_ONEOF_FIELD_OFFSET(g_0000000141F67A78, p00)),
        DEFAULT_ONEOF_FIELD_OFFSET(g_0000000141F67A78, p08),
        MESSAGE_FIELD_OFFSET(Message_141E10370, p30),
        MESSAGE_FIELD_OFFSET(Message_141E10370, p38),
    };
    GeneratedMessageReflection_140712050* pReflection1 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67AA8, (Message_140712050* const&)g_0000000141E10370, g_0000000141D37FA0, 0x10, 0x8, -1,
        reinterpret_cast<const void* const&>(g_0000000141F67A78), 0x40, 0x48);
    void* pDescriptor1 = (void*)file->message_type(1);
    g_0000000141F67A88 = pReflection1;
    g_0000000141F67A80 = pDescriptor1;
    GeneratedMessageReflection_140712050* pReflection3 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67A80, (Message_140712050* const&)Message_141E10368::g_0000000141E10378, (const int*)g_000000014174B8D0, 0x10, 0x8, -1,
        0x58);
    void* pDescriptor3 = (void*)file->message_type(2);
    g_0000000141F67AA0 = pReflection3;
    g_0000000141F67AB0 = pDescriptor3;
    g_0000000141F67A98 = new GeneratedMessageReflection_140712050(
        (const Descriptor_140712050* const&)g_0000000141F67AB0, (Message_140712050* const&)Message_141E10378::g_0000000141E10378, (const int*)g_00000001417519E0, 0x10, 0x8, -1,
        0x30);
}
