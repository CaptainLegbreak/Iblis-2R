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

struct ProtoString_Typed
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    void Append(const ProtoString_Typed& from)
    {
        ((String_1400357E0*)this)->append((const char*)from.pData, from.nSize);
    }
};

struct Default_141D221C8
{
    unsigned char pad_0[0x38];
    void* f_38;
    unsigned char pad_40[0x18];
    void* f_58;
    static void* default_instance_;   // 0x0000000141D221C8
};

struct Message_000000014149E2C0;
struct Message_140BB7A90;
struct Message_140BB7B40;
struct Message_140BB7BF0;
struct Message_141463920;
struct Owner_141463920;
struct ProtoString_14132B2C0;
struct SubMerge_141489AA0;
struct Message_000000014149E2C0
{
    void MergeFrom(const Message_000000014149E2C0& from);   // 0x000000014149E2C0
};
struct SubMerge_141489AA0
{
    void MergeFrom(const void* pFrom);   // 0x0000000141489AA0
    // iblis: differs called here on the sub-message; the established declaration only takes its address
};
void sub_0000000140BB7A90(Message_140BB7A90* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB7A90
void sub_0000000140BB7B40(Message_140BB7B40* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB7B40
void sub_0000000140BB7BF0(Message_140BB7BF0* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB7BF0
Message_141463920* sub_0000000141463920(Owner_141463920* p);   // 0x0000000141463920
struct Message_14146F510;
struct Owner_14146F510;
Message_14146F510* sub_000000014146F510(Owner_14146F510* pThis);   // 0x000000014146F510

struct Message_000000014149F110
{
    unsigned char head[8];                      // 0x00
    ProtoString_Typed field_8;                  // 0x08
    unsigned int has_bits;                      // 0x30
    unsigned char pad_34[0x4];
    void* f_38;                                 // 0x38
    void* f_40;                                 // 0x40
    void* f_48;                                 // 0x48
    void* f_50;                                 // 0x50
    void* f_58;                                 // 0x58

    bool has_58() const { return (has_bits & 0x10u) != 0; }
    bool has_50() const { return (has_bits & 0x8u) != 0; }
    bool has_48() const { return (has_bits & 0x4u) != 0; }
    bool has_40() const { return (has_bits & 0x2u) != 0; }
    bool has_38() const { return (has_bits & 0x1u) != 0; }
    const void* get_38() const { return f_38 ? f_38 : ((Default_141D221C8*)Default_141D221C8::default_instance_)->f_38; }
    const Message_000000014149E2C0& get_58() const { return f_58 ? *(const Message_000000014149E2C0*)f_58 : *(const Message_000000014149E2C0*)((Default_141D221C8*)Default_141D221C8::default_instance_)->f_58; }

    void MergeFrom(const Message_000000014149F110& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x000000014149F110
void Message_000000014149F110::MergeFrom(const Message_000000014149F110& from)
{
#line 603 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\telemetry-standard-messages-blizzard\\1.0.1\\src\\telemetry_envelope.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits & 0xFFu)
    {
        if (from.has_38())
        {
            ((SubMerge_141489AA0*)sub_0000000141463920((Owner_141463920*)this))->MergeFrom(from.get_38());
        }
        if (from.has_40())
        {
            sub_0000000140BB7A90((Message_140BB7A90*)this, (const ProtoString_14132B2C0*)from.f_40);
        }
        if (from.has_48())
        {
            sub_0000000140BB7B40((Message_140BB7B40*)this, (const ProtoString_14132B2C0*)from.f_48);
        }
        if (from.has_50())
        {
            sub_0000000140BB7BF0((Message_140BB7BF0*)this, (const ProtoString_14132B2C0*)from.f_50);
        }
        if (from.has_58())
        {
            ((Message_000000014149E2C0*)((void*)sub_000000014146F510((Owner_14146F510*)this)))->MergeFrom(from.get_58());
        }
    }
    field_8.Append(from.field_8);
}
