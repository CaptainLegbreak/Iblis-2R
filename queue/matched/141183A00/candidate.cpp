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
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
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

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct ProtoString_14132B2C0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    ProtoString_14132B2C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Default_141D20C20
{
    unsigned char pad_0[0x18];
    void* f_18;
    unsigned char pad_20[0x28];
    void* f_48;
    static void* default_instance_;   // 0x0000000141D20C20
};

struct Message_0000000141227A50;
struct Message_1411813D0;
struct Owner_141181340;
struct Owner_1411813D0;
struct SubMerge_141182320;
struct Value_141181340;
struct Message_0000000141227A50
{
    void MergeFrom(const Message_0000000141227A50& from);   // 0x0000000141227A50
};
struct SubMerge_141182320
{
    void MergeFrom(const void* pFrom);   // 0x0000000141182320
};
void sub_0000000140A030D0(void* pTo, const void* pFrom);   // 0x0000000140A030D0
Value_141181340* sub_0000000141181340(Owner_141181340* pThis);   // 0x0000000141181340
Message_1411813D0* sub_00000001411813D0(Owner_1411813D0* pThis);   // 0x00000001411813D0

struct Message_0000000141183A00
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits;                      // 0x10
    unsigned char pad_14[0x4];
    void* f_18;                                 // 0x18
    ProtoString_14132B2C0* f_20;                // 0x20
    ProtoString_14132B2C0* f_28;                // 0x28
    ProtoString_14132B2C0* f_30;                // 0x30
    unsigned long long f_38;                    // 0x38
    unsigned long long f_40;                    // 0x40
    void* f_48;                                 // 0x48
    ProtoString_14132B2C0* f_50;                // 0x50
    unsigned long long f_58;                    // 0x58

    bool has_58() const { return (has_bits & 0x100u) != 0; }
    bool has_50() const { return (has_bits & 0x80u) != 0; }
    bool has_48() const { return (has_bits & 0x40u) != 0; }
    bool has_40() const { return (has_bits & 0x20u) != 0; }
    bool has_38() const { return (has_bits & 0x10u) != 0; }
    bool has_30() const { return (has_bits & 0x8u) != 0; }
    bool has_28() const { return (has_bits & 0x4u) != 0; }
    bool has_20() const { return (has_bits & 0x2u) != 0; }
    bool has_18() const { return (has_bits & 0x1u) != 0; }
    const Message_0000000141227A50& get_18() const { return f_18 ? *(const Message_0000000141227A50*)f_18 : *(const Message_0000000141227A50*)((Default_141D20C20*)Default_141D20C20::default_instance_)->f_18; }
    void set_20(ProtoString_14132B2C0* pValue)
    {
        has_bits |= 0x2u;
        if (f_20 == g_0000000141CFBD30)
        {
            f_20 = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
        }
        ProtoString_14132B2C0* pString = f_20;
        if (pString != pValue)
        {
            ((String_1400357E0*)pString)->assign(pValue->pData, pValue->nSize);
        }
    }
    void set_28(ProtoString_14132B2C0* pValue)
    {
        has_bits |= 0x4u;
        if (f_28 == g_0000000141CFBD30)
        {
            f_28 = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
        }
        ProtoString_14132B2C0* pString = f_28;
        if (pString != pValue)
        {
            ((String_1400357E0*)pString)->assign(pValue->pData, pValue->nSize);
        }
    }
    void set_30(ProtoString_14132B2C0* pValue)
    {
        has_bits |= 0x8u;
        if (f_30 == g_0000000141CFBD30)
        {
            f_30 = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
        }
        ProtoString_14132B2C0* pString = f_30;
        if (pString != pValue)
        {
            ((String_1400357E0*)pString)->assign(pValue->pData, pValue->nSize);
        }
    }
    void set_38(unsigned long long value) { has_bits |= 0x10u; f_38 = value; }
    void set_40(unsigned long long value) { has_bits |= 0x20u; f_40 = value; }
    const void* get_48() const { return f_48 ? f_48 : ((Default_141D20C20*)Default_141D20C20::default_instance_)->f_48; }
    void set_50(ProtoString_14132B2C0* pValue)
    {
        has_bits |= 0x80u;
        if (f_50 == g_0000000141CFBD30)
        {
            f_50 = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
        }
        ProtoString_14132B2C0* pString = f_50;
        if (pString != pValue)
        {
            ((String_1400357E0*)pString)->assign(pValue->pData, pValue->nSize);
        }
    }
    void set_58(unsigned long long value) { has_bits |= 0x100u; f_58 = value; }

    void MergeFrom(const Message_0000000141183A00& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x0000000141183A00
void Message_0000000141183A00::MergeFrom(const Message_0000000141183A00& from)
{
#line 954 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v1\\leaderboard_types.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits & 0xFFu)
    {
        if (from.has_18())
        {
            ((Message_0000000141227A50*)sub_0000000141181340((Owner_141181340*)this))->MergeFrom(from.get_18());
        }
        if (from.has_20())
        {
            set_20(from.f_20);
        }
        if (from.has_28())
        {
            set_28(from.f_28);
        }
        if (from.has_30())
        {
            set_30(from.f_30);
        }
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
            ((SubMerge_141182320*)sub_00000001411813D0((Owner_1411813D0*)this))->MergeFrom(from.get_48());
        }
        if (from.has_50())
        {
            set_50(from.f_50);
        }
    }
    if (from.has_bits & 0xFF00u)
    {
        if (from.has_58())
        {
            set_58(from.f_58);
        }
    }
    sub_0000000140A030D0(&internal_metadata, &from.internal_metadata);
}
