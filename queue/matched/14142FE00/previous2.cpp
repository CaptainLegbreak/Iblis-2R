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


void sub_0000000140735B70(void* pTo, const void* pFrom);   // 0x0000000140735B70
// iblis: differs repeated field merge keeps a void* physical view of the field object
void sub_0000000140C2B580(void* pThis, const void* pValue);   // 0x0000000140C2B580
// iblis: differs keeps a void* view of the string/field merge helper argument
void sub_0000000140C32A00(void* pThis, const void* pValue);   // 0x0000000140C32A00
// iblis: differs keeps a void* view of the string/field merge helper argument

struct Message_000000014142FE00
{
    unsigned char head[8];
    ProtoString_Typed field_8;
    unsigned int has_bits;
    unsigned char pad_34[4];
    const void* f_38;
    const void* f_40;
    unsigned int f_48;
    unsigned char f_4c;
    unsigned char pad_4d[3];
    unsigned char f_50[0x10];
    unsigned int f_60;
    bool has_38() const { return (has_bits & 1u) != 0; }
    bool has_40() const { return (has_bits & 2u) != 0; }
    bool has_48() const { return (has_bits & 4u) != 0; }
    bool has_4c() const { return (has_bits & 8u) != 0; }
    bool has_60() const { return (has_bits & 0x10u) != 0; }
    void set_48(unsigned int v) { has_bits |= 4u; f_48 = v; }
    void set_4c(unsigned char v) { has_bits |= 8u; f_4c = v; }
    void set_60(unsigned int v) { has_bits |= 0x10u; f_60 = v; }
    void MergeFrom(const Message_000000014142FE00& from);
};

// 0x000000014142FE00
void Message_000000014142FE00::MergeFrom(const Message_000000014142FE00& from)
{
#line 386 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\pb_telemetry\\telemetry\\game_site_ping.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    sub_0000000140735B70(&this->f_50, &from.f_50);
    if (from.has_bits & 0xffu)
    {
        if (from.has_38())
        {
            sub_0000000140C2B580(this, from.f_38);
        }
        if (from.has_40())
        {
            sub_0000000140C32A00(this, from.f_40);
        }
        if (from.has_48())
        {
            set_48(from.f_48);
        }
        if (from.has_4c())
        {
            set_4c(from.f_4c);
        }
        if (from.has_60())
        {
            set_60(from.f_60);
        }
    }
    field_8.Append(from.field_8);
}
