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

struct Default_141CFC6B0
{
    unsigned char pad_0[0x28];
    void* f_28;
    void* f_30;
    void* f_38;
    void* f_40;
    unsigned char pad_48[0x18];
    void* f_60;
    void* f_68;
    void* f_70;
    void* f_78;
    void* f_80;
    void* f_88;
    void* f_90;
    void* f_98;
    void* f_A0;
    static void* default_instance_;   // 0x0000000141CFC6B0
};

struct Child_140C06F40;
struct Helper_0000000140C073B0;
struct Message_00000001406CE500;
struct Message_00000001406D1130;
struct Message_00000001406D9B30;
struct Message_00000001406DBF50;
struct Message_00000001406DF5A0;
struct Message_00000001406E1DC0;
struct Message_00000001406E2D70;
struct Message_00000001406E4E00;
struct Message_00000001406E5DE0;
struct Message_00000001406E6F60;
struct Message_00000001406E7EE0;
struct Message_1406D7370;
struct Message_1406D7430;
struct Message_140C06D70;
struct Message_140C06DE0;
struct Message_140C06E80;
struct Message_140C06F40;
struct Message_140C07000;
struct Message_140C07120;
struct Msg_140C07090;
struct Node_140C071A0;
struct Object_140C071A0;
struct Object_140C07240;
struct Object_140C072E0;
struct Owner_0000000140C073B0;
struct Owner_1406D7370;
struct Owner_1406D7430;
struct Owner_140C06E80;
struct Owner_140C07090;
struct Owner_140C07240;
struct Owner_140C072E0;
struct RepeatedPtrField_1406B4910;
struct SubMerge_1406E0A90;
struct SubMerge_1406EAA60;
struct SubMessage_140C06DE0;
struct Sub_140C07000;
struct sub_00000001406CF9D0_Msg;
struct sub_00000001406DA4C0_Msg;
struct Message_00000001406CE500
{
    void MergeFrom(const Message_00000001406CE500& from);   // 0x00000001406CE500
};
struct Message_00000001406D1130
{
    void MergeFrom(const Message_00000001406D1130& from);   // 0x00000001406D1130
};
struct Message_00000001406D9B30
{
    void MergeFrom(const Message_00000001406D9B30& from);   // 0x00000001406D9B30
};
struct Message_00000001406DBF50
{
    void MergeFrom(const Message_00000001406DBF50& from);   // 0x00000001406DBF50
};
struct Message_00000001406DF5A0
{
    void MergeFrom(const Message_00000001406DF5A0& from);   // 0x00000001406DF5A0
};
struct Message_00000001406E1DC0
{
    void MergeFrom(const Message_00000001406E1DC0& from);   // 0x00000001406E1DC0
};
struct Message_00000001406E2D70
{
    void MergeFrom(const Message_00000001406E2D70& from);   // 0x00000001406E2D70
};
struct Message_00000001406E4E00
{
    void MergeFrom(const Message_00000001406E4E00& from);   // 0x00000001406E4E00
};
struct Message_00000001406E5DE0
{
    void MergeFrom(const Message_00000001406E5DE0& from);   // 0x00000001406E5DE0
};
struct Message_00000001406E6F60
{
    void MergeFrom(const Message_00000001406E6F60& from);   // 0x00000001406E6F60
};
struct Message_00000001406E7EE0
{
    void MergeFrom(const Message_00000001406E7EE0& from);   // 0x00000001406E7EE0
};
struct Message_140C06F40
{
    Child_140C06F40* MutableChild();   // 0x0000000140C06F40
};
struct RepeatedPtrField_1406B4910
{
    void MergeFrom(const RepeatedPtrField_1406B4910& other);   // 0x00000001406B4910
};
struct SubMerge_1406E0A90
{
    void MergeFrom(const void* pFrom);   // 0x00000001406E0A90
    // iblis: differs called here on the sub-message; the established declaration only takes its address
};
struct SubMerge_1406EAA60
{
    void MergeFrom(const void* pFrom);   // 0x00000001406EAA60
    // iblis: differs called here on the sub-message; the established declaration only takes its address
};
Message_1406D7370* sub_00000001406D7370(Owner_1406D7370* pThis);   // 0x00000001406D7370
Message_1406D7430* sub_00000001406D7430(Owner_1406D7430* pThis);   // 0x00000001406D7430
void sub_0000000140A030D0(void* pTo, const void* pFrom);   // 0x0000000140A030D0
sub_00000001406CF9D0_Msg* sub_0000000140C06D70(Message_140C06D70* pThis);   // 0x0000000140C06D70
SubMessage_140C06DE0* sub_0000000140C06DE0(Message_140C06DE0* pThis);   // 0x0000000140C06DE0
Message_140C06E80* sub_0000000140C06E80(Owner_140C06E80* pThis);   // 0x0000000140C06E80
Sub_140C07000* sub_0000000140C07000(Message_140C07000* pThis);   // 0x0000000140C07000
Msg_140C07090* sub_0000000140C07090(Owner_140C07090* pOwner);   // 0x0000000140C07090
sub_00000001406DA4C0_Msg* sub_0000000140C07120(Message_140C07120* pThis);   // 0x0000000140C07120
Node_140C071A0* sub_0000000140C071A0(Object_140C071A0* pThis);   // 0x0000000140C071A0
Object_140C07240* sub_0000000140C07240(Owner_140C07240* pOwner);   // 0x0000000140C07240
Object_140C072E0* sub_0000000140C072E0(Owner_140C072E0* pOwner);   // 0x0000000140C072E0
Helper_0000000140C073B0* sub_0000000140C073B0(Owner_0000000140C073B0* pThis);   // 0x0000000140C073B0

struct Message_0000000140CF3A60
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits[1];                      // 0x10
    unsigned char pad_14[0x4];
    ProtoString_14132B2C0* f_18;                // 0x18
    ProtoString_14132B2C0* f_20;                // 0x20
    void* f_28;                                 // 0x28
    void* f_30;                                 // 0x30
    void* f_38;                                 // 0x38
    void* f_40;                                 // 0x40
    unsigned char f_48[0x18];                   // 0x48
    void* f_60;                                 // 0x60
    void* f_68;                                 // 0x68
    void* f_70;                                 // 0x70
    void* f_78;                                 // 0x78
    void* f_80;                                 // 0x80
    void* f_88;                                 // 0x88
    void* f_90;                                 // 0x90
    void* f_98;                                 // 0x98
    void* f_A0;                                 // 0xA0

    bool has_A0() const { return (has_bits[0] & 0x8000u) != 0; }
    bool has_98() const { return (has_bits[0] & 0x4000u) != 0; }
    bool has_90() const { return (has_bits[0] & 0x2000u) != 0; }
    bool has_88() const { return (has_bits[0] & 0x1000u) != 0; }
    bool has_80() const { return (has_bits[0] & 0x800u) != 0; }
    bool has_78() const { return (has_bits[0] & 0x400u) != 0; }
    bool has_70() const { return (has_bits[0] & 0x200u) != 0; }
    bool has_68() const { return (has_bits[0] & 0x100u) != 0; }
    bool has_60() const { return (has_bits[0] & 0x80u) != 0; }
    bool has_40() const { return (has_bits[0] & 0x20u) != 0; }
    bool has_38() const { return (has_bits[0] & 0x10u) != 0; }
    bool has_30() const { return (has_bits[0] & 0x8u) != 0; }
    bool has_28() const { return (has_bits[0] & 0x4u) != 0; }
    bool has_20() const { return (has_bits[0] & 0x2u) != 0; }
    bool has_18() const { return (has_bits[0] & 0x1u) != 0; }
    void set_18(ProtoString_14132B2C0* pValue)
    {
        has_bits[0] |= 0x1u;
        if (f_18 == g_0000000141CFBD30)
        {
            f_18 = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
        }
        ProtoString_14132B2C0* pString = f_18;
        if (pString != pValue)
        {
            ((String_1400357E0*)pString)->assign(pValue->pData, pValue->nSize);
        }
    }
    void set_20(ProtoString_14132B2C0* pValue)
    {
        has_bits[0] |= 0x2u;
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
    const Message_00000001406D9B30& get_28() const { return f_28 ? *(const Message_00000001406D9B30*)f_28 : *(const Message_00000001406D9B30*)((Default_141CFC6B0*)Default_141CFC6B0::default_instance_)->f_28; }
    const Message_00000001406CE500& get_30() const { return f_30 ? *(const Message_00000001406CE500*)f_30 : *(const Message_00000001406CE500*)((Default_141CFC6B0*)Default_141CFC6B0::default_instance_)->f_30; }
    const Message_00000001406D1130& get_38() const { return f_38 ? *(const Message_00000001406D1130*)f_38 : *(const Message_00000001406D1130*)((Default_141CFC6B0*)Default_141CFC6B0::default_instance_)->f_38; }
    const void* get_40() const { return f_40 ? f_40 : ((Default_141CFC6B0*)Default_141CFC6B0::default_instance_)->f_40; }
    const void* get_60() const { return f_60 ? f_60 : ((Default_141CFC6B0*)Default_141CFC6B0::default_instance_)->f_60; }
    const Message_00000001406E6F60& get_68() const { return f_68 ? *(const Message_00000001406E6F60*)f_68 : *(const Message_00000001406E6F60*)((Default_141CFC6B0*)Default_141CFC6B0::default_instance_)->f_68; }
    const Message_00000001406E4E00& get_70() const { return f_70 ? *(const Message_00000001406E4E00*)f_70 : *(const Message_00000001406E4E00*)((Default_141CFC6B0*)Default_141CFC6B0::default_instance_)->f_70; }
    const Message_00000001406E5DE0& get_78() const { return f_78 ? *(const Message_00000001406E5DE0*)f_78 : *(const Message_00000001406E5DE0*)((Default_141CFC6B0*)Default_141CFC6B0::default_instance_)->f_78; }
    const Message_00000001406DBF50& get_80() const { return f_80 ? *(const Message_00000001406DBF50*)f_80 : *(const Message_00000001406DBF50*)((Default_141CFC6B0*)Default_141CFC6B0::default_instance_)->f_80; }
    const Message_00000001406E1DC0& get_88() const { return f_88 ? *(const Message_00000001406E1DC0*)f_88 : *(const Message_00000001406E1DC0*)((Default_141CFC6B0*)Default_141CFC6B0::default_instance_)->f_88; }
    const Message_00000001406E7EE0& get_90() const { return f_90 ? *(const Message_00000001406E7EE0*)f_90 : *(const Message_00000001406E7EE0*)((Default_141CFC6B0*)Default_141CFC6B0::default_instance_)->f_90; }
    const Message_00000001406DF5A0& get_98() const { return f_98 ? *(const Message_00000001406DF5A0*)f_98 : *(const Message_00000001406DF5A0*)((Default_141CFC6B0*)Default_141CFC6B0::default_instance_)->f_98; }
    const Message_00000001406E2D70& get_A0() const { return f_A0 ? *(const Message_00000001406E2D70*)f_A0 : *(const Message_00000001406E2D70*)((Default_141CFC6B0*)Default_141CFC6B0::default_instance_)->f_A0; }

    void MergeFrom(const Message_0000000140CF3A60& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x0000000140CF3A60
void Message_0000000140CF3A60::MergeFrom(const Message_0000000140CF3A60& from)
{
#line 976 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\protobuf\\D2Proto\\user_report_V4.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    ((RepeatedPtrField_1406B4910*)&f_48)->MergeFrom(*(const RepeatedPtrField_1406B4910*)&from.f_48);
    if (from.has_bits[0] & 0xFFu)
    {
        if (from.has_18())
        {
            set_18(from.f_18);
        }
        if (from.has_20())
        {
            set_20(from.f_20);
        }
        if (from.has_28())
        {
            ((Message_00000001406D9B30*)sub_00000001406D7370((Owner_1406D7370*)this))->MergeFrom(from.get_28());
        }
        if (from.has_30())
        {
            ((Message_00000001406CE500*)sub_00000001406D7430((Owner_1406D7430*)this))->MergeFrom(from.get_30());
        }
        if (from.has_38())
        {
            ((Message_00000001406D1130*)sub_0000000140C06D70((Message_140C06D70*)this))->MergeFrom(from.get_38());
        }
        if (from.has_40())
        {
            ((SubMerge_1406EAA60*)sub_0000000140C06DE0((Message_140C06DE0*)this))->MergeFrom(from.get_40());
        }
        if (from.has_60())
        {
            ((SubMerge_1406E0A90*)sub_0000000140C06E80((Owner_140C06E80*)this))->MergeFrom(from.get_60());
        }
    }
    if (from.has_bits[0] & 0xFF00u)
    {
        if (from.has_68())
        {
            ((Message_00000001406E6F60*)((Message_140C06F40*)this)->MutableChild())->MergeFrom(from.get_68());
        }
        if (from.has_70())
        {
            ((Message_00000001406E4E00*)sub_0000000140C07000((Message_140C07000*)this))->MergeFrom(from.get_70());
        }
        if (from.has_78())
        {
            ((Message_00000001406E5DE0*)sub_0000000140C07090((Owner_140C07090*)this))->MergeFrom(from.get_78());
        }
        if (from.has_80())
        {
            ((Message_00000001406DBF50*)sub_0000000140C07120((Message_140C07120*)this))->MergeFrom(from.get_80());
        }
        if (from.has_88())
        {
            ((Message_00000001406E1DC0*)sub_0000000140C071A0((Object_140C071A0*)this))->MergeFrom(from.get_88());
        }
        if (from.has_90())
        {
            ((Message_00000001406E7EE0*)sub_0000000140C07240((Owner_140C07240*)this))->MergeFrom(from.get_90());
        }
        if (from.has_98())
        {
            ((Message_00000001406DF5A0*)sub_0000000140C072E0((Owner_140C072E0*)this))->MergeFrom(from.get_98());
        }
        if (from.has_A0())
        {
            ((Message_00000001406E2D70*)sub_0000000140C073B0((Owner_0000000140C073B0*)this))->MergeFrom(from.get_A0());
        }
    }
    sub_0000000140A030D0(&internal_metadata, &from.internal_metadata);
}
