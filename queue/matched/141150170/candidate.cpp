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

struct Default_141D20A28
{
    unsigned char pad_0[0x20];
    void* f_20;
    void* f_28;
    static void* default_instance_;   // 0x0000000141D20A28
};

struct RepeatedPtrField_141088680;
struct Message_14114AFE0;
struct Message_14114B0A0;
struct Owner_14114AFE0;
struct Owner_14114B0A0;
struct SubMerge_14114F2A0;
struct SubMerge_14114F2A0
{
    void sub_000000014114F2A0(const void* pFrom);   // 0x000000014114F2A0
};
void sub_0000000140A030D0(void* pTo, const void* pFrom);   // 0x0000000140A030D0
struct RepeatedPtrField_141088680
{
    void MergeFrom(const RepeatedPtrField_141088680& other);   // 0x0000000141088680
};
Message_14114AFE0* sub_000000014114AFE0(Owner_14114AFE0* pThis);   // 0x000000014114AFE0
Message_14114B0A0* sub_000000014114B0A0(Owner_14114B0A0* pThis);   // 0x000000014114B0A0

struct Message_0000000141150170
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits;                      // 0x10
    unsigned char pad_14[0x4];
    unsigned long long f_18;                    // 0x18
    void* f_20;                                 // 0x20
    void* f_28;                                 // 0x28
    unsigned int f_30;                          // 0x30
    unsigned int f_34;                          // 0x34
    unsigned char f_38[0x18];                   // 0x38
    unsigned long long f_50;                    // 0x50
    unsigned long long f_58;                    // 0x58

    bool has_58() const { return (has_bits & 0x80u) != 0; }
    bool has_50() const { return (has_bits & 0x40u) != 0; }
    bool has_34() const { return (has_bits & 0x10u) != 0; }
    bool has_30() const { return (has_bits & 0x8u) != 0; }
    bool has_28() const { return (has_bits & 0x4u) != 0; }
    bool has_20() const { return (has_bits & 0x2u) != 0; }
    bool has_18() const { return (has_bits & 0x1u) != 0; }
    void set_18(unsigned long long value) { has_bits |= 0x1u; f_18 = value; }
    const void* get_20() const { return f_20 ? f_20 : ((Default_141D20A28*)Default_141D20A28::default_instance_)->f_20; }
    const void* get_28() const { return f_28 ? f_28 : ((Default_141D20A28*)Default_141D20A28::default_instance_)->f_28; }
    void set_30(unsigned int value) { has_bits |= 0x8u; f_30 = value; }
    void set_34(unsigned int value) { has_bits |= 0x10u; f_34 = value; }
    void set_50(unsigned long long value) { has_bits |= 0x40u; f_50 = value; }
    void set_58(unsigned long long value) { has_bits |= 0x80u; f_58 = value; }

    void MergeFrom(const Message_0000000141150170& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x0000000141150170
void Message_0000000141150170::MergeFrom(const Message_0000000141150170& from)
{
#line 2418 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\friends_types.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    ((RepeatedPtrField_141088680*)&f_38)->MergeFrom(*(const RepeatedPtrField_141088680*)((const RepeatedPtrField_141088680*)&from.f_38));
    if (from.has_bits & 0xFFu)
    {
        if (from.has_18())
        {
            set_18(from.f_18);
        }
        if (from.has_20())
        {
            ((SubMerge_14114F2A0*)sub_000000014114AFE0((Owner_14114AFE0*)this))->sub_000000014114F2A0(from.get_20());
        }
        if (from.has_28())
        {
            ((SubMerge_14114F2A0*)sub_000000014114B0A0((Owner_14114B0A0*)this))->sub_000000014114F2A0(from.get_28());
        }
        if (from.has_30())
        {
            set_30(from.f_30);
        }
        if (from.has_34())
        {
            set_34(from.f_34);
        }
        if (from.has_50())
        {
            set_50(from.f_50);
        }
        if (from.has_58())
        {
            set_58(from.f_58);
        }
    }
    sub_0000000140A030D0(&internal_metadata, &from.internal_metadata);
}
