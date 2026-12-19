// iblis: std:c++17
// Written by contrib/families/protobuf_mergefrom.py from the disassembly.

void sub_0000000140A7CDE0(void* pTo, const void* pFrom);   // 0x0000000140A7CDE0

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
void sub_000000014005F130(void* pOwner, void* pData, __int64 nCount);   // 0x000000014005F130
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
        sub_000000014005F130((void*)&message_, (void*)szText, (__int64)(N - 1));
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

// Written by contrib/families/protobuf_mergefrom_message.py from the disassembly.

struct Message_1404E5600;
struct ProtoString_1413B9650;
struct Message_140064D90;
struct Message_140747070;
struct Owner_140747070;
struct Message_140747130;
struct Owner_140747130;

void sub_00000001404E5600(Message_1404E5600* pThis, const ProtoString_1413B9650* pValue);   // 0x00000001404E5600
void sub_0000000140064D90(Message_140064D90* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140064D90
Message_140747070* sub_0000000140747070(Owner_140747070* pThis);   // 0x0000000140747070
struct SubMerge_140749830
{
    void sub_0000000140749830(const void* pFrom);   // 0x0000000140749830
};
Message_140747130* sub_0000000140747130(Owner_140747130* pThis);   // 0x0000000140747130
struct SubMerge_14073E200
{
    void sub_000000014073E200(const void* pFrom);   // 0x000000014073E200
};

extern void* g_0000000141DDCE48;   // 0x0000000141DDCE48

struct Default_141DDCE48
{
    unsigned char pad_0[40];
    void* f_28;
    void* f_30;
};

struct Message_00000001407483C0
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    void* f_18;
    void* f_20;
    void* f_28;
    void* f_30;
    bool has_18() const { return (has_bits & 1u) != 0; }
    bool has_20() const { return (has_bits & 2u) != 0; }
    bool has_28() const { return (has_bits & 4u) != 0; }
    bool has_30() const { return (has_bits & 8u) != 0; }
    void MergeFrom(const Message_00000001407483C0& from);
};

// 0x00000001407483C0
void Message_00000001407483C0::MergeFrom(const Message_00000001407483C0& from)
{
#line 440 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\player_report.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits & 0xffu)
    {
        if (from.has_18())
        {
            sub_00000001404E5600(reinterpret_cast<Message_1404E5600*>(this), reinterpret_cast<const ProtoString_1413B9650*>(from.f_18));
        }
        if (from.has_20())
        {
            sub_0000000140064D90(reinterpret_cast<Message_140064D90*>(this), reinterpret_cast<const ProtoString_1413B9650*>(from.f_20));
        }
        if (from.has_28())
        {
            reinterpret_cast<SubMerge_140749830*>(sub_0000000140747070(reinterpret_cast<Owner_140747070*>(this)))->sub_0000000140749830(from.f_28 ? from.f_28 : reinterpret_cast<Default_141DDCE48*>(g_0000000141DDCE48)->f_28);
        }
        if (from.has_30())
        {
            reinterpret_cast<SubMerge_14073E200*>(sub_0000000140747130(reinterpret_cast<Owner_140747130*>(this)))->sub_000000014073E200(from.f_30 ? from.f_30 : reinterpret_cast<Default_141DDCE48*>(g_0000000141DDCE48)->f_30);
        }
    }
    sub_0000000140A7CDE0(&this->internal_metadata, &from.internal_metadata);
}
