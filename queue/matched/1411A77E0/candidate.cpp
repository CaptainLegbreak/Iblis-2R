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

struct ProtobufMessage_ProtoMerge
{
};

void sub_0000000140A70290(const ProtobufMessage_ProtoMerge& from, ProtobufMessage_ProtoMerge* pTo);   // 0x0000000140A70290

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

#define GOOGLE_CHECK_NE(A, B) GOOGLE_CHECK((A) != (B))
#define GOOGLE_CHECK(EXPRESSION) \
    (EXPRESSION) ? (void)0 : LogFinisher_ProtoMerge() = LogMessage_ProtoMerge(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    ProtoString_1413B9650()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

void sub_0000000140A7CDE0(void* pTo, const void* pFrom);   // 0x0000000140A7CDE0

struct RepeatedPtrField_14110CA40
{
    void MergeFrom(const RepeatedPtrField_14110CA40& other);   // 0x000000014110CA40
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();   // 0x000000014119BDC0
struct Message_00000001411A4FC0
{
    void MergeFrom(const Message_00000001411A4FC0& from);   // 0x00000001411A4FC0
    static Message_00000001411A4FC0* default_instance_;   // 0x0000000141E0FA28
    static const Message_00000001411A4FC0& default_instance()
    {
        if (default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        return *default_instance_;
    }
};
struct Message_000000014119D330
{
    void MergeFrom(const Message_000000014119D330& from);   // 0x000000014119D330
};
struct Message_000000014119DB40
{
    void MergeFrom(const Message_000000014119DB40& from);   // 0x000000014119DB40
};
struct Owner_141103540;
struct Value_141103540;
Value_141103540* sub_0000000141103540(Owner_141103540* pThis);   // 0x0000000141103540
struct Message_141199CE0;
struct Owner_141199CE0;
Message_141199CE0* sub_0000000141199CE0(Owner_141199CE0* pMessage);   // 0x0000000141199CE0
struct Holder_141199EF0;
void* sub_0000000141199EF0(Holder_141199EF0* pMessage);   // 0x0000000141199EF0

struct Message_00000001411A77E0
{
    unsigned char head[8];                      // 0x00
    void* internal_metadata;                    // 0x08
    unsigned int has_bits[1];                   // 0x10
    int cached_size;                            // 0x14
    Message_000000014119D330* f_18;             // 0x18
    Message_000000014119DB40* f_20;             // 0x20
    ProtoString_1413B9650* f_28;                // 0x28
    unsigned char f_30[0x18];                   // 0x30
    unsigned int f_48;                          // 0x48
    unsigned int f_4C;                          // 0x4C
    Message_00000001411A4FC0* value;            // 0x50, a oneof with the one case 110
    int value_case;                             // 0x58

    static Message_00000001411A77E0* default_instance_;   // 0x0000000141E0F9C0

    bool has_18() const { return (has_bits[0] & 0x1u) != 0; }
    bool has_20() const { return (has_bits[0] & 0x2u) != 0; }
    bool has_28() const { return (has_bits[0] & 0x4u) != 0; }
    bool has_48() const { return (has_bits[0] & 0x8u) != 0; }
    bool has_4C() const { return (has_bits[0] & 0x20u) != 0; }
    const Message_000000014119D330& get_18() const { return f_18 != nullptr ? *f_18 : *default_instance_->f_18; }
    const Message_000000014119DB40& get_20() const { return f_20 != nullptr ? *f_20 : *default_instance_->f_20; }
    const Message_00000001411A4FC0& get_value() const { return value_case == 110 ? *value : Message_00000001411A4FC0::default_instance(); }
    void set_28(ProtoString_1413B9650* pValue)
    {
        has_bits[0] |= 0x4u;
        if (f_28 == g_0000000141DEAF58)
        {
            f_28 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_28;
        if (pString != pValue)
        {
            sub_0000000140069E00(pString, pValue->pData, pValue->nSize);
        }
    }
    void set_48(unsigned int v) { has_bits[0] |= 0x8u; f_48 = v; }
    void set_4C(unsigned int v) { has_bits[0] |= 0x20u; f_4C = v; }

    void MergeFrom(const Message_00000001411A77E0& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x00000001411A77E0
void Message_00000001411A77E0::MergeFrom(const Message_00000001411A77E0& from)
{
#line 6091 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\channel_types.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    ((RepeatedPtrField_14110CA40*)&f_30)->MergeFrom(*(const RepeatedPtrField_14110CA40*)&from.f_30);
    switch (from.value_case)
    {
    case 110:
    {
        Message_00000001411A4FC0* pTo = (Message_00000001411A4FC0*)sub_0000000141199EF0((Holder_141199EF0*)this);
        pTo->MergeFrom(from.get_value());
        break;
    }
    }
    if (from.has_bits[0] & 0xFFu)
    {
        if (from.has_18())
        {
            Message_000000014119D330* pTo = (Message_000000014119D330*)sub_0000000141103540((Owner_141103540*)this);
            pTo->MergeFrom(from.get_18());
        }
        if (from.has_20())
        {
            Message_000000014119DB40* pTo = (Message_000000014119DB40*)sub_0000000141199CE0((Owner_141199CE0*)this);
            pTo->MergeFrom(from.get_20());
        }
        if (from.has_28())
        {
            set_28(from.f_28);
        }
        if (from.has_48())
        {
            set_48(from.f_48);
        }
        if (from.has_4C())
        {
            set_4C(from.f_4C);
        }
    }
    sub_0000000140A7CDE0(&internal_metadata, &from.internal_metadata);
}
