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

struct Default_141DEB8F0
{
    unsigned char pad_0[0x18];
    void* f_18;
    void* f_20;
    unsigned char pad_28[0x18];
    void* f_40;
    void* f_48;
    void* f_50;
    void* f_58;
    static void* default_instance_;   // 0x0000000141DEB8F0
};

struct Message_000000014073E200;
struct Message_0000000140740E30;
struct Message_0000000140749830;
struct Message_000000014075CDD0;
struct Message_0000000140D795A0;
struct Message_140718AE0;
struct Message_140721C60;
struct Message_140721D00;
struct Message_140721DA0;
struct Message_140721E60;
struct Message_140C825D0;
struct Owner_140718AE0;
struct Owner_140721DA0;
struct Owner_140C825D0;
struct RepeatedPtrField_140724610;
struct Message_000000014075A760;
struct SubMessage_140721C60;
struct SubMessage_140721D00;
struct sub_000000014073F6D0_Msg;
struct Message_000000014073E200
{
    void MergeFrom(const Message_000000014073E200& from);   // 0x000000014073E200
};
struct Message_0000000140740E30
{
    void MergeFrom(const Message_0000000140740E30& from);   // 0x0000000140740E30
};
struct Message_0000000140749830
{
    void MergeFrom(const Message_0000000140749830& from);   // 0x0000000140749830
};
struct Message_000000014075CDD0
{
    void MergeFrom(const Message_000000014075CDD0& from);   // 0x000000014075CDD0
};
struct Message_0000000140D795A0
{
    void MergeFrom(const Message_0000000140D795A0& from);   // 0x0000000140D795A0
};
struct RepeatedPtrField_140724610
{
    void MergeFrom(const RepeatedPtrField_140724610& other);   // 0x0000000140724610
};
struct Message_000000014075A760
{
    void MergeFrom(const Message_000000014075A760& from);   // 0x000000014075A760
};
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
SubMessage_140721C60* sub_0000000140721C60(Message_140721C60* pThis);   // 0x0000000140721C60
SubMessage_140721D00* sub_0000000140721D00(Message_140721D00* pThis);   // 0x0000000140721D00
Message_140721DA0* sub_0000000140721DA0(Owner_140721DA0* pOwner);   // 0x0000000140721DA0
sub_000000014073F6D0_Msg* sub_0000000140721E60(Message_140721E60* pThis);   // 0x0000000140721E60
void sub_0000000140A7CDE0(void* pTo, const void* pFrom);   // 0x0000000140A7CDE0
Message_140C825D0* sub_0000000140C825D0(Owner_140C825D0* pThis);   // 0x0000000140C825D0

struct Message_0000000140D7A950
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits[1];                      // 0x10
    unsigned char pad_14[0x4];
    void* f_18;                                 // 0x18
    void* f_20;                                 // 0x20
    unsigned char f_28[0x18];                   // 0x28
    void* f_40;                                 // 0x40
    void* f_48;                                 // 0x48
    void* f_50;                                 // 0x50
    void* f_58;                                 // 0x58

    bool has_58() const { return (has_bits[0] & 0x40u) != 0; }
    bool has_50() const { return (has_bits[0] & 0x20u) != 0; }
    bool has_48() const { return (has_bits[0] & 0x10u) != 0; }
    bool has_40() const { return (has_bits[0] & 0x8u) != 0; }
    bool has_20() const { return (has_bits[0] & 0x2u) != 0; }
    bool has_18() const { return (has_bits[0] & 0x1u) != 0; }
    const Message_0000000140749830& get_18() const { return f_18 ? *(const Message_0000000140749830*)f_18 : *(const Message_0000000140749830*)((Default_141DEB8F0*)Default_141DEB8F0::default_instance_)->f_18; }
    const Message_0000000140D795A0& get_20() const { return f_20 ? *(const Message_0000000140D795A0*)f_20 : *(const Message_0000000140D795A0*)((Default_141DEB8F0*)Default_141DEB8F0::default_instance_)->f_20; }
    const Message_000000014075CDD0& get_40() const { return f_40 ? *(const Message_000000014075CDD0*)f_40 : *(const Message_000000014075CDD0*)((Default_141DEB8F0*)Default_141DEB8F0::default_instance_)->f_40; }
    const void* get_48() const { return f_48 ? f_48 : ((Default_141DEB8F0*)Default_141DEB8F0::default_instance_)->f_48; }
    const Message_000000014073E200& get_50() const { return f_50 ? *(const Message_000000014073E200*)f_50 : *(const Message_000000014073E200*)((Default_141DEB8F0*)Default_141DEB8F0::default_instance_)->f_50; }
    const Message_0000000140740E30& get_58() const { return f_58 ? *(const Message_0000000140740E30*)f_58 : *(const Message_0000000140740E30*)((Default_141DEB8F0*)Default_141DEB8F0::default_instance_)->f_58; }

    void MergeFrom(const Message_0000000140D7A950& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x0000000140D7A950
void Message_0000000140D7A950::MergeFrom(const Message_0000000140D7A950& from)
{
#line 1007 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\game_quest_reward_update.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    ((RepeatedPtrField_140724610*)&f_28)->MergeFrom(*(const RepeatedPtrField_140724610*)&from.f_28);
    if (from.has_bits[0] & 0xFFu)
    {
        if (from.has_18())
        {
            ((Message_0000000140749830*)sub_0000000140718AE0((Owner_140718AE0*)this))->MergeFrom(from.get_18());
        }
        if (from.has_20())
        {
            ((Message_0000000140D795A0*)sub_0000000140C825D0((Owner_140C825D0*)this))->MergeFrom(from.get_20());
        }
        if (from.has_40())
        {
            ((Message_000000014075CDD0*)sub_0000000140721C60((Message_140721C60*)this))->MergeFrom(from.get_40());
        }
        if (from.has_48())
        {
            ((Message_000000014075A760*)sub_0000000140721D00((Message_140721D00*)this))->MergeFrom(*reinterpret_cast<const Message_000000014075A760*>(from.get_48()));
        }
        if (from.has_50())
        {
            ((Message_000000014073E200*)sub_0000000140721DA0((Owner_140721DA0*)this))->MergeFrom(from.get_50());
        }
        if (from.has_58())
        {
            ((Message_0000000140740E30*)sub_0000000140721E60((Message_140721E60*)this))->MergeFrom(from.get_58());
        }
    }
    sub_0000000140A7CDE0(&internal_metadata, &from.internal_metadata);
}
