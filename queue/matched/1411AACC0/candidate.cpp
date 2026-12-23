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

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Message_00000001411A9DB0
{
    void MergeFrom(const Message_00000001411A9DB0& from);   // 0x00000001411A9DB0
};
struct Message_00000001411A8980
{
    void MergeFrom(const Message_00000001411A8980& from);   // 0x00000001411A8980
};
struct Message_00000001411A77E0
{
    char aData[0x60];

    Message_00000001411A77E0();   // 0x00000001411A68D0
    void MergeFrom(const Message_00000001411A77E0& from);   // 0x00000001411A77E0
};
void sub_0000000140A7CDE0(void* pTo, const void* pFrom);   // 0x0000000140A7CDE0
struct Message_141199F70;
struct Owner_141199F70;
Message_141199F70* sub_0000000141199F70(Owner_141199F70* pThis);   // 0x0000000141199F70
struct Message_14119A030;
struct Owner_14119A030;
Message_14119A030* sub_000000014119A030(Owner_14119A030* pThis);   // 0x000000014119A030
struct SubMessage_14119A0F0;
struct Owner_14119A0F0;
struct Message_14119A0F0;
SubMessage_14119A0F0* sub_000000014119A0F0(Message_14119A0F0* pThis);   // 0x000000014119A0F0

struct Message_00000001411AACC0
{
    unsigned char head[8];                      // 0x00
    void* internal_metadata;                    // 0x08
    unsigned int has_bits;                      // 0x10
    int cached_size;                            // 0x14
    unsigned long long f_18;                    // 0x18
    Message_00000001411A9DB0* f_20;             // 0x20
    Message_00000001411A9DB0* f_28;             // 0x28
    Message_00000001411A77E0* f_30;             // 0x30
    Message_00000001411A8980* f_38;             // 0x38
    unsigned long long f_40;                    // 0x40
    unsigned long long f_48;                    // 0x48

    static Message_00000001411AACC0* default_instance_;   // 0x0000000141E0F9A8

    bool has_18() const { return (has_bits & 0x1u) != 0; }
    bool has_20() const { return (has_bits & 0x2u) != 0; }
    bool has_28() const { return (has_bits & 0x4u) != 0; }
    bool has_30() const { return (has_bits & 0x8u) != 0; }
    bool has_38() const { return (has_bits & 0x10u) != 0; }
    bool has_40() const { return (has_bits & 0x20u) != 0; }
    bool has_48() const { return (has_bits & 0x40u) != 0; }
    void set_18(unsigned long long value) { has_bits |= 0x1u; f_18 = value; }
    const Message_00000001411A9DB0& get_20() const { return f_20 != nullptr ? *f_20 : *default_instance_->f_20; }
    const Message_00000001411A9DB0& get_28() const { return f_28 != nullptr ? *f_28 : *default_instance_->f_28; }
    const Message_00000001411A77E0& get_30() const { return f_30 != nullptr ? *f_30 : *default_instance_->f_30; }
    const Message_00000001411A8980& get_38() const { return f_38 != nullptr ? *f_38 : *default_instance_->f_38; }
    void set_40(unsigned long long value) { has_bits |= 0x20u; f_40 = value; }
    void set_48(unsigned long long value) { has_bits |= 0x40u; f_48 = value; }
    Message_00000001411A77E0* mutable_30()
    {
        has_bits |= 0x8u;
        if (f_30 == nullptr)
            f_30 = new (GetAllocator()->Allocate(sizeof(Message_00000001411A77E0), 0x10)) Message_00000001411A77E0();
        return f_30;
    }

    void MergeFrom(const Message_00000001411AACC0& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x00000001411AACC0
void Message_00000001411AACC0::MergeFrom(const Message_00000001411AACC0& from)
{
#line 7765 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\channel_types.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits & 0xFFu)
    {
        if (from.has_18())
        {
            set_18(from.f_18);
        }
        if (from.has_20())
        {
            Message_00000001411A9DB0* pTo = (Message_00000001411A9DB0*)sub_0000000141199F70((Owner_141199F70*)this);
            pTo->MergeFrom(from.get_20());
        }
        if (from.has_28())
        {
            Message_00000001411A9DB0* pTo = (Message_00000001411A9DB0*)sub_000000014119A030((Owner_14119A030*)this);
            pTo->MergeFrom(from.get_28());
        }
        if (from.has_30())
        {
            Message_00000001411A77E0* pTo = mutable_30();
            pTo->MergeFrom(from.get_30());
        }
        if (from.has_38())
        {
            Message_00000001411A8980* pTo = (Message_00000001411A8980*)sub_000000014119A0F0((Message_14119A0F0*)((Owner_14119A0F0*)this));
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
    sub_0000000140A7CDE0(&internal_metadata, &from.internal_metadata);
}
