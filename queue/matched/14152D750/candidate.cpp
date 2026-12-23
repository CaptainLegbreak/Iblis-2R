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

struct ProtoString_Typed
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    void Append(const ProtoString_Typed& from)
    {
        sub_000000014005F130((String_140035890*)this, (const char*)from.pData, from.nSize);
    }
};

struct Default_141E113D8
{
    unsigned char pad_0[0x38];
    void* f_38;
    unsigned char pad_40[0x18];
    void* f_58;
    static void* default_instance_;   // 0x0000000141E113D8
};

struct Message_000000014152C900;
struct Message_140C32A00;
struct Message_140C32AB0;
struct Message_140C32B60;
struct Message_1414F1F50;
struct Owner_1414F1F50;
struct ProtoString_1413B9650;
struct SubMerge_1415180E0;
struct Message_000000014152C900
{
    void MergeFrom(const Message_000000014152C900& from);   // 0x000000014152C900
};
struct SubMerge_1415180E0
{
    void MergeFrom(const void* pFrom);   // 0x00000001415180E0
    // iblis: differs called here on the sub-message; the established declaration only takes its address
};
void sub_0000000140C32A00(Message_140C32A00* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C32A00
void sub_0000000140C32AB0(Message_140C32AB0* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C32AB0
void sub_0000000140C32B60(Message_140C32B60* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C32B60
Message_1414F1F50* sub_00000001414F1F50(Owner_1414F1F50* p);   // 0x00000001414F1F50
struct Message_1414FDB40;
struct Owner_1414FDB40;
Message_1414FDB40* sub_00000001414FDB40(Owner_1414FDB40* pThis);   // 0x00000001414FDB40

struct Message_000000014152D750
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
    const void* get_38() const { return f_38 ? f_38 : ((Default_141E113D8*)Default_141E113D8::default_instance_)->f_38; }
    const Message_000000014152C900& get_58() const { return f_58 ? *(const Message_000000014152C900*)f_58 : *(const Message_000000014152C900*)((Default_141E113D8*)Default_141E113D8::default_instance_)->f_58; }

    void MergeFrom(const Message_000000014152D750& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x000000014152D750
void Message_000000014152D750::MergeFrom(const Message_000000014152D750& from)
{
#line 603 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\telemetry-standard-messages-blizzard\\1.0.1\\src\\telemetry_envelope.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits & 0xFFu)
    {
        if (from.has_38())
        {
            ((SubMerge_1415180E0*)sub_00000001414F1F50((Owner_1414F1F50*)this))->MergeFrom(from.get_38());
        }
        if (from.has_40())
        {
            sub_0000000140C32A00((Message_140C32A00*)this, (const ProtoString_1413B9650*)from.f_40);
        }
        if (from.has_48())
        {
            sub_0000000140C32AB0((Message_140C32AB0*)this, (const ProtoString_1413B9650*)from.f_48);
        }
        if (from.has_50())
        {
            sub_0000000140C32B60((Message_140C32B60*)this, (const ProtoString_1413B9650*)from.f_50);
        }
        if (from.has_58())
        {
            ((Message_000000014152C900*)((void*)sub_00000001414FDB40((Owner_1414FDB40*)this)))->MergeFrom(from.get_58());
        }
    }
    field_8.Append(from.field_8);
}
