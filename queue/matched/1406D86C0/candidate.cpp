// iblis: std:c++17
// Written by contrib/families/protobuf_mergefrom.py from the disassembly.

void sub_0000000140A030D0(void* pTo, const void* pFrom);   // 0x0000000140A030D0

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

// Written by contrib/families/protobuf_mergefrom_message.py from the disassembly.

struct Message_140498EC0;
struct ProtoString_14132B2C0;
struct Message_14005FE90;
struct Message_1406D7370;
struct Owner_1406D7370;
struct Message_1406D7430;
struct Owner_1406D7430;

void sub_0000000140498EC0(Message_140498EC0* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140498EC0
void sub_000000014005FE90(Message_14005FE90* pThis, const ProtoString_14132B2C0* pValue);   // 0x000000014005FE90
Message_1406D7370* sub_00000001406D7370(Owner_1406D7370* pThis);   // 0x00000001406D7370
struct SubMerge_1406D9B30
{
    void MergeFrom(const void* pFrom);   // 0x00000001406D9B30
};
Message_1406D7430* sub_00000001406D7430(Owner_1406D7430* pThis);   // 0x00000001406D7430
struct SubMerge_1406CE500
{
    void MergeFrom(const void* pFrom);   // 0x00000001406CE500
};

extern void* PlayerReport_default_instance_;   // 0x0000000141CEDC38

struct Default_141CEDC38
{
    unsigned char pad_0[40];
    void* f_28;
    void* f_30;
};

struct Message_00000001406D86C0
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
    void MergeFrom(const Message_00000001406D86C0& from);
};

// 0x00000001406D86C0
void Message_00000001406D86C0::MergeFrom(const Message_00000001406D86C0& from)
{
#line 440 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\protobuf\\D2Proto\\player_report.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits & 0xffu)
    {
        if (from.has_18())
        {
            sub_0000000140498EC0(reinterpret_cast<Message_140498EC0*>(this), reinterpret_cast<const ProtoString_14132B2C0*>(from.f_18));
        }
        if (from.has_20())
        {
            sub_000000014005FE90(reinterpret_cast<Message_14005FE90*>(this), reinterpret_cast<const ProtoString_14132B2C0*>(from.f_20));
        }
        if (from.has_28())
        {
            reinterpret_cast<SubMerge_1406D9B30*>(sub_00000001406D7370(reinterpret_cast<Owner_1406D7370*>(this)))->MergeFrom(from.f_28 ? from.f_28 : reinterpret_cast<Default_141CEDC38*>(PlayerReport_default_instance_)->f_28);
        }
        if (from.has_30())
        {
            reinterpret_cast<SubMerge_1406CE500*>(sub_00000001406D7430(reinterpret_cast<Owner_1406D7430*>(this)))->MergeFrom(from.f_30 ? from.f_30 : reinterpret_cast<Default_141CEDC38*>(PlayerReport_default_instance_)->f_30);
        }
    }
    sub_0000000140A030D0(&this->internal_metadata, &from.internal_metadata);
}
