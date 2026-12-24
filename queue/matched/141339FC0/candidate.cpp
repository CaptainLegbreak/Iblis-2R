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
    unsigned long long nCapacity : 63;
    unsigned long long bInline : 1;             // set: pData is the local buffer
    char aInline[0x10];
    ProtoString_14132B2C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 15;
        bInline = 1;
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

struct Default_141D214A8
{
    unsigned char pad_0[0x58];
    void* f_58;
    static void* default_instance_;   // 0x0000000141D214A8
};

struct Message_00000001413390D0;
struct Message_1412D5840;
struct Owner_1412D5840;
struct Message_00000001413390D0
{
    void MergeFrom(const Message_00000001413390D0& from);   // 0x00000001413390D0
};
Message_1412D5840* sub_00000001412D5840(Owner_1412D5840* pThis);   // 0x00000001412D5840

struct Message_0000000141339FC0
{
    unsigned char head[8];                      // 0x00
    ProtoString_Typed field_8;                  // 0x08
    unsigned int has_bits[1];                      // 0x30
    unsigned char pad_34[0x4];
    ProtoString_14132B2C0* f_38;                // 0x38
    unsigned int f_40;                          // 0x40
    unsigned int f_44;                          // 0x44
    ProtoString_14132B2C0* f_48;                // 0x48
    unsigned int f_50;                          // 0x50
    unsigned int f_54;                          // 0x54
    void* f_58;                                 // 0x58
    unsigned int f_60;                          // 0x60

    bool has_60() const { return (has_bits[0] & 0x80u) != 0; }
    bool has_54() const { return (has_bits[0] & 0x40u) != 0; }
    bool has_58() const { return (has_bits[0] & 0x20u) != 0; }
    bool has_48() const { return (has_bits[0] & 0x10u) != 0; }
    bool has_50() const { return (has_bits[0] & 0x8u) != 0; }
    bool has_44() const { return (has_bits[0] & 0x4u) != 0; }
    bool has_40() const { return (has_bits[0] & 0x2u) != 0; }
    bool has_38() const { return (has_bits[0] & 0x1u) != 0; }
    void set_38(ProtoString_14132B2C0* pValue)
    {
        has_bits[0] |= 0x1u;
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
    void set_40(unsigned int value) { has_bits[0] |= 0x2u; f_40 = value; }
    void set_44(unsigned int value) { has_bits[0] |= 0x4u; f_44 = value; }
    void set_50(unsigned int value) { has_bits[0] |= 0x8u; f_50 = value; }
    void set_48(ProtoString_14132B2C0* pValue)
    {
        has_bits[0] |= 0x10u;
        if (f_48 == g_0000000141CFBD30)
        {
            f_48 = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
        }
        ProtoString_14132B2C0* pString = f_48;
        if (pString != pValue)
        {
            ((String_1400357E0*)pString)->assign(pValue->pData, pValue->nSize);
        }
    }
    const Message_00000001413390D0& get_58() const { return f_58 ? *(const Message_00000001413390D0*)f_58 : *(const Message_00000001413390D0*)((Default_141D214A8*)Default_141D214A8::default_instance_)->f_58; }
    void set_54(unsigned int value) { has_bits[0] |= 0x40u; f_54 = value; }
    void set_60(unsigned int value) { has_bits[0] |= 0x80u; f_60 = value; }

    void MergeFrom(const Message_0000000141339FC0& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x0000000141339FC0
void Message_0000000141339FC0::MergeFrom(const Message_0000000141339FC0& from)
{
#line 1279 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\d2r_connection.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits[0] & 0xFFu)
    {
        if (from.has_38())
        {
            set_38(from.f_38);
        }
        if (from.has_40())
        {
            set_40(from.f_40);
        }
        if (from.has_44())
        {
            set_44(from.f_44);
        }
        if (from.has_50())
        {
            set_50(from.f_50);
        }
        if (from.has_48())
        {
            set_48(from.f_48);
        }
        if (from.has_58())
        {
            ((Message_00000001413390D0*)sub_00000001412D5840((Owner_1412D5840*)this))->MergeFrom(from.get_58());
        }
        if (from.has_54())
        {
            set_54(from.f_54);
        }
        if (from.has_60())
        {
            set_60(from.f_60);
        }
    }
    field_8.Append(from.field_8);
}
