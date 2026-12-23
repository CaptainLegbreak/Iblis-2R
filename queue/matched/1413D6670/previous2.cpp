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

struct Message_140C32A00;
struct Message_140C32AB0;
struct Message_140C32B60;
struct ProtoString_1413B9650;
void sub_0000000140C32A00(Message_140C32A00* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C32A00
void sub_0000000140C32AB0(Message_140C32AB0* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C32AB0
void sub_0000000140C32B60(Message_140C32B60* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C32B60

struct Message_00000001413D6670
{
    unsigned char head[8];                      // 0x00
    ProtoString_Typed field_8;                  // 0x08
    unsigned int has_bits[1];                   // 0x30
    unsigned char pad_34[0x4];
    unsigned long long f_38;                    // 0x38
    void* f_40;                                 // 0x40
    void* f_48;                                 // 0x48
    void* f_50;                                 // 0x50
    unsigned int f_58;                          // 0x58
    unsigned char f_5C;                         // 0x5C
    unsigned char f_5D;                         // 0x5D
    unsigned char pad_5E[0x2];
    unsigned int f_60;                          // 0x60
    unsigned int f_64;                          // 0x64

    bool has_64() const { return (has_bits[0] & 0x100u) != 0; }
    bool has_60() const { return (has_bits[0] & 0x80u) != 0; }
    bool has_5D() const { return (has_bits[0] & 0x40u) != 0; }
    bool has_5C() const { return (has_bits[0] & 0x20u) != 0; }
    bool has_58() const { return (has_bits[0] & 0x10u) != 0; }
    bool has_50() const { return (has_bits[0] & 0x8u) != 0; }
    bool has_48() const { return (has_bits[0] & 0x4u) != 0; }
    bool has_40() const { return (has_bits[0] & 0x2u) != 0; }
    bool has_38() const { return (has_bits[0] & 0x1u) != 0; }
    void set_38(unsigned long long value) { has_bits[0] |= 0x1u; f_38 = value; }
    void set_58(unsigned int value) { has_bits[0] |= 0x10u; f_58 = value; }
    void set_5C(unsigned char value) { has_bits[0] |= 0x20u; f_5C = value; }
    void set_5D(unsigned char value) { has_bits[0] |= 0x40u; f_5D = value; }
    void set_60(unsigned int value) { has_bits[0] |= 0x80u; f_60 = value; }
    void set_64(unsigned int value) { has_bits[0] |= 0x100u; f_64 = value; }

    void MergeFrom(const Message_00000001413D6670& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x00000001413D6670
void Message_00000001413D6670::MergeFrom(const Message_00000001413D6670& from)
{
#line 1860 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\game_management.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits[0] & 0xFFu)
    {
        if (from.has_38())
        {
            set_38(from.f_38);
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
            set_58(from.f_58);
        }
        if (from.has_5C())
        {
            set_5C(from.f_5C);
        }
        if (from.has_5D())
        {
            set_5D(from.f_5D);
        }
        if (from.has_60())
        {
            set_60(from.f_60);
        }
    }
    if (from.has_bits[0] & 0xFF00u)
    {
        if (from.has_64())
        {
            set_64(from.f_64);
        }
    }
    field_8.Append(from.field_8);
}
