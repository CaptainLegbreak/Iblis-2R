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

struct Default_141E113A8
{
    unsigned char pad_0[0x78];
    void* f_78;
    void* f_80;
    static void* default_instance_;   // 0x0000000141E113A8
};

struct Message_0000000141526AF0;
struct Message_141526260;
struct Owner_141526260;
struct Message_0000000141526AF0
{
    void MergeFrom(const Message_0000000141526AF0& from);   // 0x0000000141526AF0
};
struct Message_1415261A0;
struct Owner_1415261A0;
Message_1415261A0* sub_00000001415261A0(Owner_1415261A0* pThis);   // 0x00000001415261A0
Message_141526260* sub_0000000141526260(Owner_141526260* pThis);   // 0x0000000141526260

struct Message_0000000141527CA0
{
    unsigned char head[8];                      // 0x00
    ProtoString_Typed field_8;                  // 0x08
    unsigned int has_bits;                      // 0x30
    unsigned char pad_34[0x4];
    ProtoString_1413B9650* f_38;                // 0x38
    ProtoString_1413B9650* f_40;                // 0x40
    ProtoString_1413B9650* f_48;                // 0x48
    unsigned long long f_50;                    // 0x50
    unsigned int f_58;                          // 0x58
    float f_5C;                                 // 0x5C
    unsigned long long f_60;                    // 0x60
    unsigned long long f_68;                    // 0x68
    unsigned int f_70;                          // 0x70
    unsigned int f_74;                          // 0x74
    void* f_78;                                 // 0x78
    void* f_80;                                 // 0x80

    bool has_80() const { return (has_bits & 0x800u) != 0; }
    bool has_78() const { return (has_bits & 0x400u) != 0; }
    bool has_74() const { return (has_bits & 0x200u) != 0; }
    bool has_70() const { return (has_bits & 0x100u) != 0; }
    bool has_68() const { return (has_bits & 0x80u) != 0; }
    bool has_60() const { return (has_bits & 0x40u) != 0; }
    bool has_5C() const { return (has_bits & 0x20u) != 0; }
    bool has_50() const { return (has_bits & 0x10u) != 0; }
    bool has_58() const { return (has_bits & 0x8u) != 0; }
    bool has_48() const { return (has_bits & 0x4u) != 0; }
    bool has_40() const { return (has_bits & 0x2u) != 0; }
    bool has_38() const { return (has_bits & 0x1u) != 0; }
    void set_38(ProtoString_1413B9650* pValue)
    {
        has_bits |= 0x1u;
        if (f_38 == g_0000000141DEAF58)
        {
            f_38 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_38;
        if (pString != pValue)
        {
            sub_0000000140069E00(pString, pValue->pData, pValue->nSize);
        }
    }
    void set_40(ProtoString_1413B9650* pValue)
    {
        has_bits |= 0x2u;
        if (f_40 == g_0000000141DEAF58)
        {
            f_40 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_40;
        if (pString != pValue)
        {
            sub_0000000140069E00(pString, pValue->pData, pValue->nSize);
        }
    }
    void set_48(ProtoString_1413B9650* pValue)
    {
        has_bits |= 0x4u;
        if (f_48 == g_0000000141DEAF58)
        {
            f_48 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_48;
        if (pString != pValue)
        {
            sub_0000000140069E00(pString, pValue->pData, pValue->nSize);
        }
    }
    void set_58(unsigned int value) { has_bits |= 0x8u; f_58 = value; }
    void set_50(unsigned long long value) { has_bits |= 0x10u; f_50 = value; }
    void set_5C(float value) { has_bits |= 0x20u; f_5C = value; }
    void set_60(unsigned long long value) { has_bits |= 0x40u; f_60 = value; }
    void set_68(unsigned long long value) { has_bits |= 0x80u; f_68 = value; }
    void set_70(unsigned int value) { has_bits |= 0x100u; f_70 = value; }
    void set_74(unsigned int value) { has_bits |= 0x200u; f_74 = value; }
    const Message_0000000141526AF0& get_78() const { return f_78 ? *(const Message_0000000141526AF0*)f_78 : *(const Message_0000000141526AF0*)((Default_141E113A8*)Default_141E113A8::default_instance_)->f_78; }
    const Message_0000000141526AF0& get_80() const { return f_80 ? *(const Message_0000000141526AF0*)f_80 : *(const Message_0000000141526AF0*)((Default_141E113A8*)Default_141E113A8::default_instance_)->f_80; }

    void MergeFrom(const Message_0000000141527CA0& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x0000000141527CA0
void Message_0000000141527CA0::MergeFrom(const Message_0000000141527CA0& from)
{
#line 862 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\telemetry-standard-messages-blizzard\\1.0.1\\src\\standard\\network\\tcp_quality_sample.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits & 0xFFu)
    {
        if (from.has_38())
        {
            set_38(from.f_38);
        }
        if (from.has_40())
        {
            set_40(from.f_40);
        }
        if (from.has_48())
        {
            set_48(from.f_48);
        }
        if (from.has_58())
        {
            set_58(from.f_58);
        }
        if (from.has_50())
        {
            set_50(from.f_50);
        }
        if (from.has_5C())
        {
            set_5C(from.f_5C);
        }
        if (from.has_60())
        {
            set_60(from.f_60);
        }
        if (from.has_68())
        {
            set_68(from.f_68);
        }
    }
    if (from.has_bits & 0xFF00u)
    {
        if (from.has_70())
        {
            set_70(from.f_70);
        }
        if (from.has_74())
        {
            set_74(from.f_74);
        }
        if (from.has_78())
        {
            ((Message_0000000141526AF0*)((void*)sub_00000001415261A0((Owner_1415261A0*)this)))->MergeFrom(from.get_78());
        }
        if (from.has_80())
        {
            ((Message_0000000141526AF0*)sub_0000000141526260((Owner_141526260*)this))->MergeFrom(from.get_80());
        }
    }
    field_8.Append(from.field_8);
}
