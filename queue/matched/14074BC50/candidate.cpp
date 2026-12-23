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

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    ProtoString_1413B9650()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

void sub_0000000140A7CDE0(void* pTo, const void* pFrom);   // 0x0000000140A7CDE0

struct Message_000000014074BC50
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits[1];                   // 0x10
    unsigned char pad_14[0x4];
    unsigned int f_18;                          // 0x18
    unsigned int f_1C;                          // 0x1C
    ProtoString_1413B9650* f_20;                // 0x20
    unsigned int f_28;                          // 0x28
    unsigned int f_2C;                          // 0x2C
    unsigned int f_30;                          // 0x30
    unsigned int f_34;                          // 0x34
    unsigned int f_38;                          // 0x38
    unsigned int f_3C;                          // 0x3C
    unsigned int f_40;                          // 0x40
    unsigned int f_44;                          // 0x44
    unsigned int f_48;                          // 0x48
    unsigned int f_4C;                          // 0x4C
    unsigned int f_50;                          // 0x50
    unsigned int f_54;                          // 0x54
    unsigned int f_58;                          // 0x58
    unsigned int f_5C;                          // 0x5C
    unsigned int f_60;                          // 0x60
    unsigned int f_64;                          // 0x64
    unsigned int f_68;                          // 0x68

    bool has_68() const { return (has_bits[0] & 0x80000u) != 0; }
    bool has_64() const { return (has_bits[0] & 0x40000u) != 0; }
    bool has_60() const { return (has_bits[0] & 0x20000u) != 0; }
    bool has_5C() const { return (has_bits[0] & 0x10000u) != 0; }
    bool has_58() const { return (has_bits[0] & 0x8000u) != 0; }
    bool has_54() const { return (has_bits[0] & 0x4000u) != 0; }
    bool has_50() const { return (has_bits[0] & 0x2000u) != 0; }
    bool has_4C() const { return (has_bits[0] & 0x1000u) != 0; }
    bool has_48() const { return (has_bits[0] & 0x800u) != 0; }
    bool has_44() const { return (has_bits[0] & 0x400u) != 0; }
    bool has_40() const { return (has_bits[0] & 0x200u) != 0; }
    bool has_3C() const { return (has_bits[0] & 0x100u) != 0; }
    bool has_38() const { return (has_bits[0] & 0x80u) != 0; }
    bool has_34() const { return (has_bits[0] & 0x40u) != 0; }
    bool has_30() const { return (has_bits[0] & 0x20u) != 0; }
    bool has_2C() const { return (has_bits[0] & 0x10u) != 0; }
    bool has_20() const { return (has_bits[0] & 0x8u) != 0; }
    bool has_28() const { return (has_bits[0] & 0x4u) != 0; }
    bool has_1C() const { return (has_bits[0] & 0x2u) != 0; }
    bool has_18() const { return (has_bits[0] & 0x1u) != 0; }
    void set_18(unsigned int value) { has_bits[0] |= 0x1u; f_18 = value; }
    void set_1C(unsigned int value) { has_bits[0] |= 0x2u; f_1C = value; }
    void set_28(unsigned int value) { has_bits[0] |= 0x4u; f_28 = value; }
    void set_20(ProtoString_1413B9650* pValue)
    {
        has_bits[0] |= 0x8u;
        if (f_20 == g_0000000141DEAF58)
        {
            f_20 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_20;
        if (pString != pValue)
        {
            sub_0000000140069E00(pString, pValue->pData, pValue->nSize);
        }
    }
    void set_2C(unsigned int value) { has_bits[0] |= 0x10u; f_2C = value; }
    void set_30(unsigned int value) { has_bits[0] |= 0x20u; f_30 = value; }
    void set_34(unsigned int value) { has_bits[0] |= 0x40u; f_34 = value; }
    void set_38(unsigned int value) { has_bits[0] |= 0x80u; f_38 = value; }
    void set_3C(unsigned int value) { has_bits[0] |= 0x100u; f_3C = value; }
    void set_40(unsigned int value) { has_bits[0] |= 0x200u; f_40 = value; }
    void set_44(unsigned int value) { has_bits[0] |= 0x400u; f_44 = value; }
    void set_48(unsigned int value) { has_bits[0] |= 0x800u; f_48 = value; }
    void set_4C(unsigned int value) { has_bits[0] |= 0x1000u; f_4C = value; }
    void set_50(unsigned int value) { has_bits[0] |= 0x2000u; f_50 = value; }
    void set_54(unsigned int value) { has_bits[0] |= 0x4000u; f_54 = value; }
    void set_58(unsigned int value) { has_bits[0] |= 0x8000u; f_58 = value; }
    void set_5C(unsigned int value) { has_bits[0] |= 0x10000u; f_5C = value; }
    void set_60(unsigned int value) { has_bits[0] |= 0x20000u; f_60 = value; }
    void set_64(unsigned int value) { has_bits[0] |= 0x40000u; f_64 = value; }
    void set_68(unsigned int value) { has_bits[0] |= 0x80000u; f_68 = value; }

    void MergeFrom(const Message_000000014074BC50& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x000000014074BC50
void Message_000000014074BC50::MergeFrom(const Message_000000014074BC50& from)
{
#line 1006 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\settings_game_audio.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits[0] & 0xFFu)
    {
        if (from.has_18())
        {
            set_18(from.f_18);
        }
        if (from.has_1C())
        {
            set_1C(from.f_1C);
        }
        if (from.has_28())
        {
            set_28(from.f_28);
        }
        if (from.has_20())
        {
            set_20(from.f_20);
        }
        if (from.has_2C())
        {
            set_2C(from.f_2C);
        }
        if (from.has_30())
        {
            set_30(from.f_30);
        }
        if (from.has_34())
        {
            set_34(from.f_34);
        }
        if (from.has_38())
        {
            set_38(from.f_38);
        }
    }
    if (from.has_bits[0] & 0xFF00u)
    {
        if (from.has_3C())
        {
            set_3C(from.f_3C);
        }
        if (from.has_40())
        {
            set_40(from.f_40);
        }
        if (from.has_44())
        {
            set_44(from.f_44);
        }
        if (from.has_48())
        {
            set_48(from.f_48);
        }
        if (from.has_4C())
        {
            set_4C(from.f_4C);
        }
        if (from.has_50())
        {
            set_50(from.f_50);
        }
        if (from.has_54())
        {
            set_54(from.f_54);
        }
        if (from.has_58())
        {
            set_58(from.f_58);
        }
    }
    if (from.has_bits[0] & 0xFF0000u)
    {
        if (from.has_5C())
        {
            set_5C(from.f_5C);
        }
        if (from.has_60())
        {
            set_60(from.f_60);
        }
        if (from.has_64())
        {
            set_64(from.f_64);
        }
        if (from.has_68())
        {
            set_68(from.f_68);
        }
    }
    sub_0000000140A7CDE0(&internal_metadata, &from.internal_metadata);
}
