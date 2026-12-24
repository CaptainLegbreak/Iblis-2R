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

struct Default_141D207C0
{
    unsigned char pad_0[0x18];
    void* f_18;
    unsigned char pad_20[0x20];
    void* f_40;
    static void* default_instance_;   // 0x0000000141D207C0
};

struct RepeatedPtrField_141088680;
struct Message_0000000141119480;
struct Message_000000014111ACD0;
struct Message_14005FE90;
struct Message_140BE5720;
struct Msg_140BE57E0;
struct Owner_140BE5720;
struct Owner_140BE57E0;
struct ProtoString_14132B2C0;
struct Message_0000000141119480
{
    void MergeFrom(const Message_0000000141119480& from);   // 0x0000000141119480
};
struct Message_000000014111ACD0
{
    void MergeFrom(const Message_000000014111ACD0& from);   // 0x000000014111ACD0
};
void sub_000000014005FE90(Message_14005FE90* pThis, const ProtoString_14132B2C0* pValue);   // 0x000000014005FE90
void sub_0000000140A030D0(void* pTo, const void* pFrom);   // 0x0000000140A030D0
Message_140BE5720* sub_0000000140BE5720(Owner_140BE5720* pThis);   // 0x0000000140BE5720
Msg_140BE57E0* sub_0000000140BE57E0(Owner_140BE57E0* pThis);   // 0x0000000140BE57E0
struct RepeatedPtrField_141088680
{
    void MergeFrom(const RepeatedPtrField_141088680& other);   // 0x0000000141088680
};

struct Message_000000014111CBB0
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits;                      // 0x10
    unsigned char pad_14[0x4];
    void* f_18;                                 // 0x18
    void* f_20;                                 // 0x20
    unsigned char f_28[0x18];                   // 0x28
    void* f_40;                                 // 0x40
    unsigned int f_48;                          // 0x48

    bool has_40() const { return (has_bits & 0x10u) != 0; }
    bool has_48() const { return (has_bits & 0x4u) != 0; }
    bool has_20() const { return (has_bits & 0x2u) != 0; }
    bool has_18() const { return (has_bits & 0x1u) != 0; }
    const Message_0000000141119480& get_18() const { return f_18 ? *(const Message_0000000141119480*)f_18 : *(const Message_0000000141119480*)((Default_141D207C0*)Default_141D207C0::default_instance_)->f_18; }
    void set_48(unsigned int value) { has_bits |= 0x4u; f_48 = value; }
    const Message_000000014111ACD0& get_40() const { return f_40 ? *(const Message_000000014111ACD0*)f_40 : *(const Message_000000014111ACD0*)((Default_141D207C0*)Default_141D207C0::default_instance_)->f_40; }

    void MergeFrom(const Message_000000014111CBB0& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x000000014111CBB0
void Message_000000014111CBB0::MergeFrom(const Message_000000014111CBB0& from)
{
#line 3047 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\channel_types.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    ((RepeatedPtrField_141088680*)&f_28)->MergeFrom(*(const RepeatedPtrField_141088680*)((const RepeatedPtrField_141088680*)&from.f_28));
    if (from.has_bits & 0xFFu)
    {
        if (from.has_18())
        {
            ((Message_0000000141119480*)sub_0000000140BE5720((Owner_140BE5720*)this))->MergeFrom(from.get_18());
        }
        if (from.has_20())
        {
            sub_000000014005FE90((Message_14005FE90*)this, (const ProtoString_14132B2C0*)from.f_20);
        }
        if (from.has_48())
        {
            set_48(from.f_48);
        }
        if (from.has_40())
        {
            ((Message_000000014111ACD0*)sub_0000000140BE57E0((Owner_140BE57E0*)this))->MergeFrom(from.get_40());
        }
    }
    sub_0000000140A030D0(&internal_metadata, &from.internal_metadata);
}
