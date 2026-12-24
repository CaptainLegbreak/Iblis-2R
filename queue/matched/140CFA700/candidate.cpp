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

struct Default_141CFC6D0
{
    unsigned char pad_0[0x18];
    void* f_18;
    unsigned char pad_20[0x40];
    void* f_60;
    static void* default_instance_;   // 0x0000000141CFC6D0
};

struct Message_00000001406D1130;
struct Message_00000001406D9B30;
struct Message_1406A8DE0;
struct Message_140C06AD0;
struct Owner_1406A8DE0;
struct RepeatedPtrField_1406ED2A0;
struct sub_00000001406CF9D0_Msg;
struct Message_00000001406D1130
{
    void MergeFrom(const Message_00000001406D1130& from);   // 0x00000001406D1130
};
struct Message_00000001406D9B30
{
    void MergeFrom(const Message_00000001406D9B30& from);   // 0x00000001406D9B30
};
struct RepeatedPtrField_1406ED2A0
{
    void MergeFrom(const RepeatedPtrField_1406ED2A0& other);   // 0x00000001406ED2A0
};
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
void sub_0000000140A030D0(void* pTo, const void* pFrom);   // 0x0000000140A030D0
sub_00000001406CF9D0_Msg* sub_0000000140C06AD0(Message_140C06AD0* pThis);   // 0x0000000140C06AD0

struct Message_0000000140CFA700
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
    const Message_00000001406D9B30& get_18() const { return f_18 ? *(const Message_00000001406D9B30*)f_18 : *(const Message_00000001406D9B30*)((Default_141CFC6D0*)Default_141CFC6D0::default_instance_)->f_18; }
    void set_50(unsigned long long value) { has_bits[0] |= 0x8u; f_50 = value; }
    void set_58(unsigned long long value) { has_bits[0] |= 0x10u; f_58 = value; }
    const Message_00000001406D1130& get_60() const { return f_60 ? *(const Message_00000001406D1130*)f_60 : *(const Message_00000001406D1130*)((Default_141CFC6D0*)Default_141CFC6D0::default_instance_)->f_60; }

    void MergeFrom(const Message_0000000140CFA700& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x0000000140CFA700
void Message_0000000140CFA700::MergeFrom(const Message_0000000140CFA700& from)
{
#line 515 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\protobuf\\D2Proto\\item_trade_completed.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    ((RepeatedPtrField_1406ED2A0*)&f_20)->MergeFrom(*(const RepeatedPtrField_1406ED2A0*)&from.f_20);
    ((RepeatedPtrField_1406ED2A0*)&f_38)->MergeFrom(*(const RepeatedPtrField_1406ED2A0*)&from.f_38);
    if (from.has_bits[0] & 0xFFu)
    {
        if (from.has_18())
        {
            ((Message_00000001406D9B30*)sub_00000001406A8DE0((Owner_1406A8DE0*)this))->MergeFrom(from.get_18());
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
            ((Message_00000001406D1130*)sub_0000000140C06AD0((Message_140C06AD0*)this))->MergeFrom(from.get_60());
        }
    }
    sub_0000000140A030D0(&internal_metadata, &from.internal_metadata);
}
