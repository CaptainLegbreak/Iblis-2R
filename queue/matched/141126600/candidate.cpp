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

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Message_00000001411256F0
{
    void MergeFrom(const Message_00000001411256F0& from);   // 0x00000001411256F0
};
struct Message_00000001411242C0
{
    void MergeFrom(const Message_00000001411242C0& from);   // 0x00000001411242C0
};
struct Message_0000000141123120
{
    char aData[0x60];

    Message_0000000141123120();   // 0x0000000141122210
    void MergeFrom(const Message_0000000141123120& from);   // 0x0000000141123120
};
void sub_0000000140A030D0(void* pTo, const void* pFrom);   // 0x0000000140A030D0
struct Message_1411158B0;
struct Owner_1411158B0;
Message_1411158B0* sub_00000001411158B0(Owner_1411158B0* pThis);   // 0x00000001411158B0
struct Message_141115970;
struct Owner_141115970;
Message_141115970* sub_0000000141115970(Owner_141115970* pThis);   // 0x0000000141115970
struct SubMessage_141115A30;
struct Owner_141115A30;
struct Message_141115A30;
SubMessage_141115A30* sub_0000000141115A30(Message_141115A30* pThis);   // 0x0000000141115A30

struct Message_0000000141126600
{
    unsigned char head[8];                      // 0x00
    void* internal_metadata;                    // 0x08
    unsigned int has_bits;                      // 0x10
    int cached_size;                            // 0x14
    unsigned long long f_18;                    // 0x18
    Message_00000001411256F0* f_20;             // 0x20
    Message_00000001411256F0* f_28;             // 0x28
    Message_0000000141123120* f_30;             // 0x30
    Message_00000001411242C0* f_38;             // 0x38
    unsigned long long f_40;                    // 0x40
    unsigned long long f_48;                    // 0x48

    static Message_0000000141126600* default_instance_;   // 0x0000000141D207E8

    bool has_18() const { return (has_bits & 0x1u) != 0; }
    bool has_20() const { return (has_bits & 0x2u) != 0; }
    bool has_28() const { return (has_bits & 0x4u) != 0; }
    bool has_30() const { return (has_bits & 0x8u) != 0; }
    bool has_38() const { return (has_bits & 0x10u) != 0; }
    bool has_40() const { return (has_bits & 0x20u) != 0; }
    bool has_48() const { return (has_bits & 0x40u) != 0; }
    void set_18(unsigned long long value) { has_bits |= 0x1u; f_18 = value; }
    const Message_00000001411256F0& get_20() const { return f_20 != nullptr ? *f_20 : *default_instance_->f_20; }
    const Message_00000001411256F0& get_28() const { return f_28 != nullptr ? *f_28 : *default_instance_->f_28; }
    const Message_0000000141123120& get_30() const { return f_30 != nullptr ? *f_30 : *default_instance_->f_30; }
    const Message_00000001411242C0& get_38() const { return f_38 != nullptr ? *f_38 : *default_instance_->f_38; }
    void set_40(unsigned long long value) { has_bits |= 0x20u; f_40 = value; }
    void set_48(unsigned long long value) { has_bits |= 0x40u; f_48 = value; }
    Message_0000000141123120* mutable_30()
    {
        has_bits |= 0x8u;
        if (f_30 == nullptr)
            f_30 = new (GetAllocator()->Allocate(sizeof(Message_0000000141123120), 0x10)) Message_0000000141123120();
        return f_30;
    }

    void MergeFrom(const Message_0000000141126600& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x0000000141126600
void Message_0000000141126600::MergeFrom(const Message_0000000141126600& from)
{
#line 7765 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\channel_types.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits & 0xFFu)
    {
        if (from.has_18())
        {
            set_18(from.f_18);
        }
        if (from.has_20())
        {
            Message_00000001411256F0* pTo = (Message_00000001411256F0*)sub_00000001411158B0((Owner_1411158B0*)this);
            pTo->MergeFrom(from.get_20());
        }
        if (from.has_28())
        {
            Message_00000001411256F0* pTo = (Message_00000001411256F0*)sub_0000000141115970((Owner_141115970*)this);
            pTo->MergeFrom(from.get_28());
        }
        if (from.has_30())
        {
            Message_0000000141123120* pTo = mutable_30();
            pTo->MergeFrom(from.get_30());
        }
        if (from.has_38())
        {
            Message_00000001411242C0* pTo = (Message_00000001411242C0*)sub_0000000141115A30((Message_141115A30*)((Owner_141115A30*)this));
            pTo->MergeFrom(from.get_38());
        }
        if (from.has_40())
        {
            set_40(from.f_40);
        }
        if (from.has_48())
        {
            set_48(from.f_48);
        }
    }
    sub_0000000140A030D0(&internal_metadata, &from.internal_metadata);
}
