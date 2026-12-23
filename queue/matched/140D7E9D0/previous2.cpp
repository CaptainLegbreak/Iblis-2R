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

struct Default_141DEB900
{
    unsigned char pad_0[0x18];
    void* f_18;
    unsigned char pad_20[0x40];
    void* f_60;
    static void* default_instance_;   // 0x0000000141DEB900
};

struct Message_0000000140740E30;
struct Message_0000000140749830;
struct Message_140718AE0;
struct Message_140C82400;
struct Owner_140718AE0;
struct RepeatedPtrField_14075CFA0;
struct sub_000000014073F6D0_Object;
struct Message_0000000140740E30
{
    void MergeFrom(const Message_0000000140740E30& from);   // 0x0000000140740E30
};
struct Message_0000000140749830
{
    void MergeFrom(const Message_0000000140749830& from);   // 0x0000000140749830
};
struct RepeatedPtrField_14075CFA0
{
    void MergeFrom(const RepeatedPtrField_14075CFA0& other);   // 0x000000014075CFA0
};
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
void sub_0000000140A7CDE0(void* pTo, const void* pFrom);   // 0x0000000140A7CDE0
sub_000000014073F6D0_Object* sub_0000000140C82400(Message_140C82400* pThis);   // 0x0000000140C82400

struct Message_0000000140D7E9D0
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits[1];                      // 0x10
    unsigned char pad_14[0x4];
    void* f_18;                                 // 0x18
    unsigned char f_20[0x18];                   // 0x20
    unsigned char f_38[0x18];                   // 0x38
    unsigned long long f_50;                    // 0x50
    unsigned long long f_58;                    // 0x58
    void* f_60;                                 // 0x60

    bool has_60() const { return (has_bits[0] & 0x20u) != 0; }
    bool has_58() const { return (has_bits[0] & 0x10u) != 0; }
    bool has_50() const { return (has_bits[0] & 0x8u) != 0; }
    bool has_18() const { return (has_bits[0] & 0x1u) != 0; }
    const Message_0000000140749830& get_18() const { return f_18 ? *(const Message_0000000140749830*)f_18 : *(const Message_0000000140749830*)((Default_141DEB900*)Default_141DEB900::default_instance_)->f_18; }
    void set_50(unsigned long long value) { has_bits[0] |= 0x8u; f_50 = value; }
    void set_58(unsigned long long value) { has_bits[0] |= 0x10u; f_58 = value; }
    const Message_0000000140740E30& get_60() const { return f_60 ? *(const Message_0000000140740E30*)f_60 : *(const Message_0000000140740E30*)((Default_141DEB900*)Default_141DEB900::default_instance_)->f_60; }

    void MergeFrom(const Message_0000000140D7E9D0& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x0000000140D7E9D0
void Message_0000000140D7E9D0::MergeFrom(const Message_0000000140D7E9D0& from)
{
#line 515 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\item_trade_completed.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    ((RepeatedPtrField_14075CFA0*)&f_20)->MergeFrom(*(const RepeatedPtrField_14075CFA0*)&from.f_20);
    ((RepeatedPtrField_14075CFA0*)&f_38)->MergeFrom(*(const RepeatedPtrField_14075CFA0*)&from.f_38);
    if (from.has_bits[0] & 0xFFu)
    {
        if (from.has_18())
        {
            ((Message_0000000140749830*)sub_0000000140718AE0((Owner_140718AE0*)this))->MergeFrom(from.get_18());
        }
        if (from.has_50())
        {
            set_50(from.f_50);
        }
        if (from.has_58())
        {
            set_58(from.f_58);
        }
        if (from.has_60())
        {
            ((Message_0000000140740E30*)sub_0000000140C82400((Message_140C82400*)this))->MergeFrom(from.get_60());
        }
    }
    sub_0000000140A7CDE0(&internal_metadata, &from.internal_metadata);
}
