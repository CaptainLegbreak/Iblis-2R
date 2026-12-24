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

struct Default_141D214B0
{
    unsigned char pad_0[0x40];
    void* f_40;
    static void* default_instance_;   // 0x0000000141D214B0
};

struct Message_1412CD4B0;
struct Message_1412D59C0;
struct Message_1412D5A90;
struct Message_1412D5B40;
struct Owner_1412D59C0;
struct SubMerge_141339FC0;
struct SubMerge_141339FC0
{
    void sub_0000000141339FC0(const void* pFrom);   // 0x0000000141339FC0
    // iblis: differs called here on the sub-message; the established declaration only takes its address
};
void sub_00000001406D71E0(void* pTo, const void* pFrom);   // 0x00000001406D71E0
// iblis: differs called here with its arguments; the established declaration only takes its address
void sub_00000001412CD4B0(Message_1412CD4B0* pThis, const ProtoString_14132B2C0* pValue);   // 0x00000001412CD4B0
Message_1412D59C0* sub_00000001412D59C0(Owner_1412D59C0* pThis);   // 0x00000001412D59C0
void sub_00000001412D5A90(Message_1412D5A90* pThis, const ProtoString_14132B2C0* pValue);   // 0x00000001412D5A90
void sub_00000001412D5B40(Message_1412D5B40* pThis, const ProtoString_14132B2C0* pValue);   // 0x00000001412D5B40

struct Message_000000014133B970
{
    unsigned char head[8];                      // 0x00
    ProtoString_Typed field_8;                  // 0x08
    unsigned int has_bits;                      // 0x30
    unsigned char pad_34[0x4];
    ProtoString_14132B2C0* f_38;                // 0x38
    void* f_40;                                 // 0x40
    void* f_48;                                 // 0x48
    unsigned int f_50;                          // 0x50
    unsigned int f_54;                          // 0x54
    void* f_58;                                 // 0x58
    unsigned int f_60;                          // 0x60
    unsigned char f_64;                         // 0x64
    unsigned char pad_65[0x3];
    unsigned char f_68[0x18];                   // 0x68
    ProtoString_14132B2C0* f_80;                // 0x80
    ProtoString_14132B2C0* f_88;                // 0x88
    ProtoString_14132B2C0* f_90;                // 0x90
    void* f_98;                                 // 0x98

    bool has_98() const { return (has_bits & 0x1000u) != 0; }
    bool has_90() const { return (has_bits & 0x800u) != 0; }
    bool has_88() const { return (has_bits & 0x400u) != 0; }
    bool has_80() const { return (has_bits & 0x200u) != 0; }
    bool has_64() const { return (has_bits & 0x80u) != 0; }
    bool has_60() const { return (has_bits & 0x40u) != 0; }
    bool has_54() const { return (has_bits & 0x20u) != 0; }
    bool has_58() const { return (has_bits & 0x10u) != 0; }
    bool has_48() const { return (has_bits & 0x8u) != 0; }
    bool has_50() const { return (has_bits & 0x4u) != 0; }
    bool has_40() const { return (has_bits & 0x2u) != 0; }
    bool has_38() const { return (has_bits & 0x1u) != 0; }
    void set_38(ProtoString_14132B2C0* pValue)
    {
        has_bits |= 0x1u;
        if (f_38 == g_0000000141CFBD30)
        {
            f_38 = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
        }
        ProtoString_14132B2C0* pString = f_38;
        if (pString != pValue)
        {
            ((String_1400357E0*)pString)->assign(pValue->pData, pValue->nSize);
        }
    }
    const void* get_40() const { return f_40 ? f_40 : ((Default_141D214B0*)Default_141D214B0::default_instance_)->f_40; }
    void set_50(unsigned int value) { has_bits |= 0x4u; f_50 = value; }
    void set_54(unsigned int value) { has_bits |= 0x20u; f_54 = value; }
    void set_60(unsigned int value) { has_bits |= 0x40u; f_60 = value; }
    void set_64(unsigned char value) { has_bits |= 0x80u; f_64 = value; }
    void set_80(ProtoString_14132B2C0* pValue)
    {
        has_bits |= 0x200u;
        if (f_80 == g_0000000141CFBD30)
        {
            f_80 = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
        }
        ProtoString_14132B2C0* pString = f_80;
        if (pString != pValue)
        {
            ((String_1400357E0*)pString)->assign(pValue->pData, pValue->nSize);
        }
    }
    void set_88(ProtoString_14132B2C0* pValue)
    {
        has_bits |= 0x400u;
        if (f_88 == g_0000000141CFBD30)
        {
            f_88 = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
        }
        ProtoString_14132B2C0* pString = f_88;
        if (pString != pValue)
        {
            ((String_1400357E0*)pString)->assign(pValue->pData, pValue->nSize);
        }
    }
    void set_90(ProtoString_14132B2C0* pValue)
    {
        has_bits |= 0x800u;
        if (f_90 == g_0000000141CFBD30)
        {
            f_90 = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
        }
        ProtoString_14132B2C0* pString = f_90;
        if (pString != pValue)
        {
            ((String_1400357E0*)pString)->assign(pValue->pData, pValue->nSize);
        }
    }

    void MergeFrom(const Message_000000014133B970& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x000000014133B970
void Message_000000014133B970::MergeFrom(const Message_000000014133B970& from)
{
#line 1911 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\d2r_connection.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    sub_00000001406D71E0(&f_68, &from.f_68);
    if (from.has_bits & 0xFFu)
    {
        if (from.has_38())
        {
            set_38(from.f_38);
        }
        if (from.has_40())
        {
            ((SubMerge_141339FC0*)sub_00000001412D59C0((Owner_1412D59C0*)this))->sub_0000000141339FC0(from.get_40());
        }
        if (from.has_50())
        {
            set_50(from.f_50);
        }
        if (from.has_48())
        {
            sub_00000001412D5A90((Message_1412D5A90*)this, (const ProtoString_14132B2C0*)from.f_48);
        }
        if (from.has_58())
        {
            sub_00000001412CD4B0((Message_1412CD4B0*)this, (const ProtoString_14132B2C0*)from.f_58);
        }
        if (from.has_54())
        {
            set_54(from.f_54);
        }
        if (from.has_60())
        {
            set_60(from.f_60);
        }
        if (from.has_64())
        {
            set_64(from.f_64);
        }
    }
    if (from.has_bits & 0x1FE00u)
    {
        if (from.has_80())
        {
            set_80(from.f_80);
        }
        if (from.has_88())
        {
            set_88(from.f_88);
        }
        if (from.has_90())
        {
            set_90(from.f_90);
        }
        if (from.has_98())
        {
            sub_00000001412D5B40((Message_1412D5B40*)this, (const ProtoString_14132B2C0*)from.f_98);
        }
    }
    field_8.Append(from.field_8);
}
