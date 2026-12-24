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

struct Default_141D22130
{
    unsigned char pad_0[0x38];
    void* f_38;
    unsigned char pad_40[0x10];
    void* f_50;
    void* f_58;
    unsigned char pad_60[0x20];
    void* f_80;
    void* f_88;
    void* f_90;
    void* f_98;
    static void* default_instance_;   // 0x0000000141D22130
};

struct Message_0000000141487030;
struct Message_0000000141487D80;
struct Message_1412B43E0;
struct Message_1412B4450;
struct Message_14145F9B0;
struct Message_141482DC0;
struct Object_1414875C0;
struct Object_141489FE0;
struct Object_14148B400;
struct Owner_14145FA60;
struct Owner_141482E30;
struct Owner_141482EB0;
struct Owner_141482F30;
struct SubMerge_141484950;
struct SubMerge_141486B80;
struct SubMerge_14148AB50;
struct SubMerge_14148B470;
struct SubMessage_141482DC0;
struct Message_0000000141487030
{
    void MergeFrom(const Message_0000000141487030& from);   // 0x0000000141487030
};
struct Message_0000000141487D80
{
    void MergeFrom(const Message_0000000141487D80& from);   // 0x0000000141487D80
};
struct SubMerge_141484950
{
    void MergeFrom(const void* pFrom);   // 0x0000000141484950
    // iblis: differs called here on the sub-message; the established declaration only takes its address
};
struct SubMerge_141486B80
{
    void MergeFrom(const void* pFrom);   // 0x0000000141486B80
    // iblis: differs called here on the sub-message; the established declaration only takes its address
};
struct SubMerge_14148AB50
{
    void MergeFrom(const void* pFrom);   // 0x000000014148AB50
    // iblis: differs called here on the sub-message; the established declaration only takes its address
};
struct SubMerge_14148B470
{
    void MergeFrom(const void* pFrom);   // 0x000000014148B470
    // iblis: differs called here on the sub-message; the established declaration only takes its address
};
void* sub_00000001412B43E0(Message_1412B43E0* pThis);   // 0x00000001412B43E0
void* sub_00000001412B4450(Message_1412B4450* pThis);   // 0x00000001412B4450
void sub_000000014145F9B0(Message_14145F9B0* pThis, const ProtoString_14132B2C0* pValue);   // 0x000000014145F9B0
Object_141489FE0* sub_000000014145FA60(Owner_14145FA60* pOwner);   // 0x000000014145FA60
SubMessage_141482DC0* sub_0000000141482DC0(Message_141482DC0* pThis);   // 0x0000000141482DC0
Object_1414875C0* sub_0000000141482E30(Owner_141482E30* pOwner);   // 0x0000000141482E30
Object_1414875C0* sub_0000000141482EB0(Owner_141482EB0* pOwner);   // 0x0000000141482EB0
Object_14148B400* sub_0000000141482F30(Owner_141482F30* pOwner);   // 0x0000000141482F30

struct Message_0000000141489AA0
{
    unsigned char head[8];                      // 0x00
    ProtoString_Typed field_8;                  // 0x08
    unsigned int has_bits;                      // 0x30
    unsigned char pad_34[0x4];
    void* f_38;                                 // 0x38
    unsigned long long f_40;                    // 0x40
    unsigned long long f_48;                    // 0x48
    void* f_50;                                 // 0x50
    void* f_58;                                 // 0x58
    ProtoString_14132B2C0* f_60;                // 0x60
    unsigned long long f_68;                    // 0x68
    unsigned long long f_70;                    // 0x70
    void* f_78;                                 // 0x78
    void* f_80;                                 // 0x80
    void* f_88;                                 // 0x88
    void* f_90;                                 // 0x90
    void* f_98;                                 // 0x98
    unsigned int f_A0;                          // 0xA0

    bool has_98() const { return (has_bits & 0x2000u) != 0; }
    bool has_90() const { return (has_bits & 0x1000u) != 0; }
    bool has_88() const { return (has_bits & 0x800u) != 0; }
    bool has_80() const { return (has_bits & 0x400u) != 0; }
    bool has_78() const { return (has_bits & 0x200u) != 0; }
    bool has_70() const { return (has_bits & 0x100u) != 0; }
    bool has_68() const { return (has_bits & 0x80u) != 0; }
    bool has_A0() const { return (has_bits & 0x40u) != 0; }
    bool has_60() const { return (has_bits & 0x20u) != 0; }
    bool has_58() const { return (has_bits & 0x10u) != 0; }
    bool has_50() const { return (has_bits & 0x8u) != 0; }
    bool has_48() const { return (has_bits & 0x4u) != 0; }
    bool has_40() const { return (has_bits & 0x2u) != 0; }
    bool has_38() const { return (has_bits & 0x1u) != 0; }
    const void* get_38() const { return f_38 ? f_38 : ((Default_141D22130*)Default_141D22130::default_instance_)->f_38; }
    void set_40(unsigned long long value) { has_bits |= 0x2u; f_40 = value; }
    void set_48(unsigned long long value) { has_bits |= 0x4u; f_48 = value; }
    const void* get_50() const { return f_50 ? f_50 : ((Default_141D22130*)Default_141D22130::default_instance_)->f_50; }
    const Message_0000000141487030& get_58() const { return f_58 ? *(const Message_0000000141487030*)f_58 : *(const Message_0000000141487030*)((Default_141D22130*)Default_141D22130::default_instance_)->f_58; }
    void set_60(ProtoString_14132B2C0* pValue)
    {
        has_bits |= 0x20u;
        if (f_60 == g_0000000141CFBD30)
        {
            f_60 = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
        }
        ProtoString_14132B2C0* pString = f_60;
        if (pString != pValue)
        {
            ((String_1400357E0*)pString)->assign(pValue->pData, pValue->nSize);
        }
    }
    void set_A0(unsigned int value) { has_bits |= 0x40u; f_A0 = value; }
    void set_68(unsigned long long value) { has_bits |= 0x80u; f_68 = value; }
    void set_70(unsigned long long value) { has_bits |= 0x100u; f_70 = value; }
    const Message_0000000141487D80& get_80() const { return f_80 ? *(const Message_0000000141487D80*)f_80 : *(const Message_0000000141487D80*)((Default_141D22130*)Default_141D22130::default_instance_)->f_80; }
    const Message_0000000141487D80& get_88() const { return f_88 ? *(const Message_0000000141487D80*)f_88 : *(const Message_0000000141487D80*)((Default_141D22130*)Default_141D22130::default_instance_)->f_88; }
    const void* get_90() const { return f_90 ? f_90 : ((Default_141D22130*)Default_141D22130::default_instance_)->f_90; }
    const void* get_98() const { return f_98 ? f_98 : ((Default_141D22130*)Default_141D22130::default_instance_)->f_98; }

    void MergeFrom(const Message_0000000141489AA0& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x0000000141489AA0
void Message_0000000141489AA0::MergeFrom(const Message_0000000141489AA0& from)
{
#line 2717 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\telemetry-standard-messages-blizzard\\1.0.1\\src\\telemetry_context.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits & 0xFFu)
    {
        if (from.has_38())
        {
            ((SubMerge_141486B80*)sub_00000001412B43E0((Message_1412B43E0*)this))->MergeFrom(from.get_38());
        }
        if (from.has_40())
        {
            set_40(from.f_40);
        }
        if (from.has_48())
        {
            set_48(from.f_48);
        }
        if (from.has_50())
        {
            ((SubMerge_141484950*)sub_00000001412B4450((Message_1412B4450*)this))->MergeFrom(from.get_50());
        }
        if (from.has_58())
        {
            ((Message_0000000141487030*)sub_0000000141482DC0((Message_141482DC0*)this))->MergeFrom(from.get_58());
        }
        if (from.has_60())
        {
            set_60(from.f_60);
        }
        if (from.has_A0())
        {
            set_A0(from.f_A0);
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
        if (from.has_78())
        {
            sub_000000014145F9B0((Message_14145F9B0*)this, (const ProtoString_14132B2C0*)from.f_78);
        }
        if (from.has_80())
        {
            ((Message_0000000141487D80*)sub_0000000141482E30((Owner_141482E30*)this))->MergeFrom(from.get_80());
        }
        if (from.has_88())
        {
            ((Message_0000000141487D80*)sub_0000000141482EB0((Owner_141482EB0*)this))->MergeFrom(from.get_88());
        }
        if (from.has_90())
        {
            ((SubMerge_14148AB50*)sub_000000014145FA60((Owner_14145FA60*)this))->MergeFrom(from.get_90());
        }
        if (from.has_98())
        {
            ((SubMerge_14148B470*)sub_0000000141482F30((Owner_141482F30*)this))->MergeFrom(from.get_98());
        }
    }
    field_8.Append(from.field_8);
}
