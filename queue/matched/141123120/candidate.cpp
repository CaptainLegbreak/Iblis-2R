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
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
void sub_00000001409F2240();   // 0x00000001409F2240

struct ProtobufMessage_ProtoMerge
{
};

void sub_00000001409F6580(const ProtobufMessage_ProtoMerge& from, ProtobufMessage_ProtoMerge* pTo);   // 0x00000001409F6580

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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct ProtoString_14132B2C0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    ProtoString_14132B2C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

void sub_0000000140A030D0(void* pTo, const void* pFrom);   // 0x0000000140A030D0

struct RepeatedPtrField_141088680
{
    void MergeFrom(const RepeatedPtrField_141088680& other);   // 0x0000000141088680
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();   // 0x0000000141117700
struct Message_0000000141120900
{
    void MergeFrom(const Message_0000000141120900& from);   // 0x0000000141120900
    static Message_0000000141120900* default_instance_;   // 0x0000000141D207A0
    static const Message_0000000141120900& default_instance()
    {
        if (default_instance_ == nullptr)
            protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        return *default_instance_;
    }
};
struct Message_0000000141118C70
{
    void MergeFrom(const Message_0000000141118C70& from);   // 0x0000000141118C70
};
struct Message_0000000141119480
{
    void MergeFrom(const Message_0000000141119480& from);   // 0x0000000141119480
};
struct Owner_14107F180;
struct Value_14107F180;
Value_14107F180* sub_000000014107F180(Owner_14107F180* pThis);   // 0x000000014107F180
struct Message_141115620;
struct Owner_141115620;
Message_141115620* sub_0000000141115620(Owner_141115620* pMessage);   // 0x0000000141115620
struct Holder_141115830;
void* sub_0000000141115830(Holder_141115830* pMessage);   // 0x0000000141115830

struct Message_0000000141123120
{
    unsigned char head[8];                      // 0x00
    void* internal_metadata;                    // 0x08
    unsigned int has_bits[1];                   // 0x10
    int cached_size;                            // 0x14
    Message_0000000141118C70* f_18;             // 0x18
    Message_0000000141119480* f_20;             // 0x20
    ProtoString_14132B2C0* f_28;                // 0x28
    unsigned char f_30[0x18];                   // 0x30
    unsigned int f_48;                          // 0x48
    unsigned int f_4C;                          // 0x4C
    Message_0000000141120900* value;            // 0x50, a oneof with the one case 110
    int value_case;                             // 0x58

    static Message_0000000141123120* default_instance_;   // 0x0000000141D20800

    bool has_18() const { return (has_bits[0] & 0x1u) != 0; }
    bool has_20() const { return (has_bits[0] & 0x2u) != 0; }
    bool has_28() const { return (has_bits[0] & 0x4u) != 0; }
    bool has_48() const { return (has_bits[0] & 0x8u) != 0; }
    bool has_4C() const { return (has_bits[0] & 0x20u) != 0; }
    const Message_0000000141118C70& get_18() const { return f_18 != nullptr ? *f_18 : *default_instance_->f_18; }
    const Message_0000000141119480& get_20() const { return f_20 != nullptr ? *f_20 : *default_instance_->f_20; }
    const Message_0000000141120900& get_value() const { return value_case == 110 ? *value : Message_0000000141120900::default_instance(); }
    void set_28(ProtoString_14132B2C0* pValue)
    {
        has_bits[0] |= 0x4u;
        if (f_28 == g_0000000141CFBD30)
        {
            f_28 = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
        }
        ProtoString_14132B2C0* pString = f_28;
        if (pString != pValue)
        {
            ((String_1400357E0*)pString)->assign(pValue->pData, pValue->nSize);
        }
    }
    void set_48(unsigned int v) { has_bits[0] |= 0x8u; f_48 = v; }
    void set_4C(unsigned int v) { has_bits[0] |= 0x20u; f_4C = v; }

    void MergeFrom(const Message_0000000141123120& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x0000000141123120
void Message_0000000141123120::MergeFrom(const Message_0000000141123120& from)
{
#line 6091 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\channel_types.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    ((RepeatedPtrField_141088680*)&f_30)->MergeFrom(*(const RepeatedPtrField_141088680*)&from.f_30);
    switch (from.value_case)
    {
    case 110:
    {
        Message_0000000141120900* pTo = (Message_0000000141120900*)sub_0000000141115830((Holder_141115830*)this);
        pTo->MergeFrom(from.get_value());
        break;
    }
    }
    if (from.has_bits[0] & 0xFFu)
    {
        if (from.has_18())
        {
            Message_0000000141118C70* pTo = (Message_0000000141118C70*)sub_000000014107F180((Owner_14107F180*)this);
            pTo->MergeFrom(from.get_18());
        }
        if (from.has_20())
        {
            Message_0000000141119480* pTo = (Message_0000000141119480*)sub_0000000141115620((Owner_141115620*)this);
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
    sub_0000000140A030D0(&internal_metadata, &from.internal_metadata);
}
