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
    unsigned long long nCapacity : 63;
    unsigned long long bInline : 1;             // set: pData is the local buffer
    char aInline[0x10];
    ProtoString_1413B9650()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 15;
        bInline = 1;
        aInline[0] = 0;
    }
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Default_141DEB8E0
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
    static void* default_instance_;   // 0x0000000141DEB8E0
};

struct Child_140C82870;
struct Helper_0000000140C82CE0;
struct Message_000000014073E200;
struct Message_0000000140740E30;
struct Message_0000000140749830;
struct Message_000000014074BC50;
struct Message_000000014074F2A0;
struct Message_0000000140751AC0;
struct Message_0000000140752A70;
struct Message_0000000140754B00;
struct Message_0000000140755AE0;
struct Message_0000000140756C60;
struct Message_0000000140757BE0;
struct Message_140747070;
struct Message_140747130;
struct Message_140C826A0;
struct Message_140C82710;
struct Message_140C827B0;
struct Message_140C82870;
struct Message_140C82930;
struct Message_140C82A50;
struct Msg_140C829C0;
struct Node_140C82AD0;
struct Object_140C82AD0;
struct Object_140C82B70;
struct Object_140C82C10;
struct Owner_0000000140C82CE0;
struct Owner_140747070;
struct Owner_140747130;
struct Owner_140C827B0;
struct Owner_140C829C0;
struct Owner_140C82B70;
struct Owner_140C82C10;
struct RepeatedPtrField_140724610;
struct SubMerge_140750790;
struct SubMerge_14075A760;
struct SubMessage_140C82710;
struct Sub_140C82930;
struct sub_000000014073F6D0_Object;
struct sub_000000014074A1C0_Msg;
struct Message_000000014073E200
{
    void MergeFrom(const Message_000000014073E200& from);   // 0x000000014073E200
};
struct Message_0000000140740E30
{
    void MergeFrom(const Message_0000000140740E30& from);   // 0x0000000140740E30
};
struct Message_0000000140749830
{
    void MergeFrom(const Message_0000000140749830& from);   // 0x0000000140749830
};
struct Message_000000014074BC50
{
    void MergeFrom(const Message_000000014074BC50& from);   // 0x000000014074BC50
};
struct Message_000000014074F2A0
{
    void MergeFrom(const Message_000000014074F2A0& from);   // 0x000000014074F2A0
};
struct Message_0000000140751AC0
{
    void MergeFrom(const Message_0000000140751AC0& from);   // 0x0000000140751AC0
};
struct Message_0000000140752A70
{
    void MergeFrom(const Message_0000000140752A70& from);   // 0x0000000140752A70
};
struct Message_0000000140754B00
{
    void MergeFrom(const Message_0000000140754B00& from);   // 0x0000000140754B00
};
struct Message_0000000140755AE0
{
    void MergeFrom(const Message_0000000140755AE0& from);   // 0x0000000140755AE0
};
struct Message_0000000140756C60
{
    void MergeFrom(const Message_0000000140756C60& from);   // 0x0000000140756C60
};
struct Message_0000000140757BE0
{
    void MergeFrom(const Message_0000000140757BE0& from);   // 0x0000000140757BE0
};
struct Message_140C82870
{
    Child_140C82870* MutableChild();   // 0x0000000140C82870
};
struct RepeatedPtrField_140724610
{
    void MergeFrom(const RepeatedPtrField_140724610& other);   // 0x0000000140724610
};
struct SubMerge_140750790
{
    void MergeFrom(const void* pFrom);   // 0x0000000140750790
    // iblis: differs called here on the sub-message; the established declaration only takes its address
};
struct SubMerge_14075A760
{
    void MergeFrom(const void* pFrom);   // 0x000000014075A760
    // iblis: differs called here on the sub-message; the established declaration only takes its address
};
Message_140747070* sub_0000000140747070(Owner_140747070* pThis);   // 0x0000000140747070
Message_140747130* sub_0000000140747130(Owner_140747130* pThis);   // 0x0000000140747130
void sub_0000000140A7CDE0(void* pTo, const void* pFrom);   // 0x0000000140A7CDE0
sub_000000014073F6D0_Object* sub_0000000140C826A0(Message_140C826A0* pThis);   // 0x0000000140C826A0
SubMessage_140C82710* sub_0000000140C82710(Message_140C82710* pThis);   // 0x0000000140C82710
Message_140C827B0* sub_0000000140C827B0(Owner_140C827B0* pThis);   // 0x0000000140C827B0
Sub_140C82930* sub_0000000140C82930(Message_140C82930* pThis);   // 0x0000000140C82930
Msg_140C829C0* sub_0000000140C829C0(Owner_140C829C0* pOwner);   // 0x0000000140C829C0
sub_000000014074A1C0_Msg* sub_0000000140C82A50(Message_140C82A50* pThis);   // 0x0000000140C82A50
Node_140C82AD0* sub_0000000140C82AD0(Object_140C82AD0* pThis);   // 0x0000000140C82AD0
Object_140C82B70* sub_0000000140C82B70(Owner_140C82B70* pOwner);   // 0x0000000140C82B70
Object_140C82C10* sub_0000000140C82C10(Owner_140C82C10* pOwner);   // 0x0000000140C82C10
Helper_0000000140C82CE0* sub_0000000140C82CE0(Owner_0000000140C82CE0* pThis);   // 0x0000000140C82CE0

struct Message_0000000140D77D30
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits[1];                      // 0x10
    unsigned char pad_14[0x4];
    ProtoString_1413B9650* f_18;                // 0x18
    ProtoString_1413B9650* f_20;                // 0x20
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
    void set_18(ProtoString_1413B9650* pValue)
    {
        has_bits[0] |= 0x1u;
        if (f_18 == g_0000000141DEAF58)
        {
            f_18 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_18;
        if (pString != pValue)
        {
            sub_0000000140069E00(pString, pValue->pData, pValue->nSize);
        }
    }
    void set_20(ProtoString_1413B9650* pValue)
    {
        has_bits[0] |= 0x2u;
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
    const Message_0000000140749830& get_28() const { return f_28 ? *(const Message_0000000140749830*)f_28 : *(const Message_0000000140749830*)((Default_141DEB8E0*)Default_141DEB8E0::default_instance_)->f_28; }
    const Message_000000014073E200& get_30() const { return f_30 ? *(const Message_000000014073E200*)f_30 : *(const Message_000000014073E200*)((Default_141DEB8E0*)Default_141DEB8E0::default_instance_)->f_30; }
    const Message_0000000140740E30& get_38() const { return f_38 ? *(const Message_0000000140740E30*)f_38 : *(const Message_0000000140740E30*)((Default_141DEB8E0*)Default_141DEB8E0::default_instance_)->f_38; }
    const void* get_40() const { return f_40 ? f_40 : ((Default_141DEB8E0*)Default_141DEB8E0::default_instance_)->f_40; }
    const void* get_60() const { return f_60 ? f_60 : ((Default_141DEB8E0*)Default_141DEB8E0::default_instance_)->f_60; }
    const Message_0000000140756C60& get_68() const { return f_68 ? *(const Message_0000000140756C60*)f_68 : *(const Message_0000000140756C60*)((Default_141DEB8E0*)Default_141DEB8E0::default_instance_)->f_68; }
    const Message_0000000140754B00& get_70() const { return f_70 ? *(const Message_0000000140754B00*)f_70 : *(const Message_0000000140754B00*)((Default_141DEB8E0*)Default_141DEB8E0::default_instance_)->f_70; }
    const Message_0000000140755AE0& get_78() const { return f_78 ? *(const Message_0000000140755AE0*)f_78 : *(const Message_0000000140755AE0*)((Default_141DEB8E0*)Default_141DEB8E0::default_instance_)->f_78; }
    const Message_000000014074BC50& get_80() const { return f_80 ? *(const Message_000000014074BC50*)f_80 : *(const Message_000000014074BC50*)((Default_141DEB8E0*)Default_141DEB8E0::default_instance_)->f_80; }
    const Message_0000000140751AC0& get_88() const { return f_88 ? *(const Message_0000000140751AC0*)f_88 : *(const Message_0000000140751AC0*)((Default_141DEB8E0*)Default_141DEB8E0::default_instance_)->f_88; }
    const Message_0000000140757BE0& get_90() const { return f_90 ? *(const Message_0000000140757BE0*)f_90 : *(const Message_0000000140757BE0*)((Default_141DEB8E0*)Default_141DEB8E0::default_instance_)->f_90; }
    const Message_000000014074F2A0& get_98() const { return f_98 ? *(const Message_000000014074F2A0*)f_98 : *(const Message_000000014074F2A0*)((Default_141DEB8E0*)Default_141DEB8E0::default_instance_)->f_98; }
    const Message_0000000140752A70& get_A0() const { return f_A0 ? *(const Message_0000000140752A70*)f_A0 : *(const Message_0000000140752A70*)((Default_141DEB8E0*)Default_141DEB8E0::default_instance_)->f_A0; }

    void MergeFrom(const Message_0000000140D77D30& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x0000000140D77D30
void Message_0000000140D77D30::MergeFrom(const Message_0000000140D77D30& from)
{
#line 976 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\user_report_V4.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    ((RepeatedPtrField_140724610*)&f_48)->MergeFrom(*(const RepeatedPtrField_140724610*)&from.f_48);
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
            ((Message_0000000140749830*)sub_0000000140747070((Owner_140747070*)this))->MergeFrom(from.get_28());
        }
        if (from.has_30())
        {
            ((Message_000000014073E200*)sub_0000000140747130((Owner_140747130*)this))->MergeFrom(from.get_30());
        }
        if (from.has_38())
        {
            ((Message_0000000140740E30*)sub_0000000140C826A0((Message_140C826A0*)this))->MergeFrom(from.get_38());
        }
        if (from.has_40())
        {
            ((SubMerge_14075A760*)sub_0000000140C82710((Message_140C82710*)this))->MergeFrom(from.get_40());
        }
        if (from.has_60())
        {
            ((SubMerge_140750790*)sub_0000000140C827B0((Owner_140C827B0*)this))->MergeFrom(from.get_60());
        }
    }
    if (from.has_bits[0] & 0xFF00u)
    {
        if (from.has_68())
        {
            ((Message_0000000140756C60*)((Message_140C82870*)this)->MutableChild())->MergeFrom(from.get_68());
        }
        if (from.has_70())
        {
            ((Message_0000000140754B00*)sub_0000000140C82930((Message_140C82930*)this))->MergeFrom(from.get_70());
        }
        if (from.has_78())
        {
            ((Message_0000000140755AE0*)sub_0000000140C829C0((Owner_140C829C0*)this))->MergeFrom(from.get_78());
        }
        if (from.has_80())
        {
            ((Message_000000014074BC50*)sub_0000000140C82A50((Message_140C82A50*)this))->MergeFrom(from.get_80());
        }
        if (from.has_88())
        {
            ((Message_0000000140751AC0*)sub_0000000140C82AD0((Object_140C82AD0*)this))->MergeFrom(from.get_88());
        }
        if (from.has_90())
        {
            ((Message_0000000140757BE0*)sub_0000000140C82B70((Owner_140C82B70*)this))->MergeFrom(from.get_90());
        }
        if (from.has_98())
        {
            ((Message_000000014074F2A0*)sub_0000000140C82C10((Owner_140C82C10*)this))->MergeFrom(from.get_98());
        }
        if (from.has_A0())
        {
            ((Message_0000000140752A70*)sub_0000000140C82CE0((Owner_0000000140C82CE0*)this))->MergeFrom(from.get_A0());
        }
    }
    sub_0000000140A7CDE0(&internal_metadata, &from.internal_metadata);
}
