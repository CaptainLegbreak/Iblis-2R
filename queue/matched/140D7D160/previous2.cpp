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

struct Default_141DEB8F8
{
    unsigned char pad_0[0x18];
    void* f_18;
    void* f_20;
    void* f_28;
    void* f_30;
    void* f_38;
    static void* default_instance_;   // 0x0000000141DEB8F8
};

struct Child_140C82D80;
struct Message_0000000140740E30;
struct Message_000000014074F2A0;
struct Message_0000000140750790;
struct Message_0000000140754B00;
struct Message_0000000140756C60;
struct Message_14072B3E0;
struct Message_14072B450;
struct Message_14072B500;
struct Message_14072B5C0;
struct Message_140C82D80;
struct Owner_14072B450;
struct Owner_14072B500;
struct Sub_14072B5C0;
struct sub_000000014073F6D0_Msg;
struct Message_0000000140740E30
{
    void MergeFrom(const Message_0000000140740E30& from);   // 0x0000000140740E30
};
struct Message_000000014074F2A0
{
    void MergeFrom(const Message_000000014074F2A0& from);   // 0x000000014074F2A0
};
struct Message_0000000140750790
{
    void MergeFrom(const Message_0000000140750790& from);   // 0x0000000140750790
};
struct Message_0000000140754B00
{
    void MergeFrom(const Message_0000000140754B00& from);   // 0x0000000140754B00
};
struct Message_0000000140756C60
{
    void MergeFrom(const Message_0000000140756C60& from);   // 0x0000000140756C60
};
struct Message_140C82D80
{
    Child_140C82D80* MutableChild();   // 0x0000000140C82D80
};
sub_000000014073F6D0_Msg* sub_000000014072B3E0(Message_14072B3E0* pThis);   // 0x000000014072B3E0
Message_14072B450* sub_000000014072B450(Owner_14072B450* pThis);   // 0x000000014072B450
Message_14072B500* sub_000000014072B500(Owner_14072B500* pThis);   // 0x000000014072B500
Sub_14072B5C0* sub_000000014072B5C0(Message_14072B5C0* pThis);   // 0x000000014072B5C0
void sub_0000000140A7CDE0(void* pTo, const void* pFrom);   // 0x0000000140A7CDE0

struct Message_0000000140D7D160
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits[1];                      // 0x10
    unsigned char pad_14[0x4];
    void* f_18;                                 // 0x18
    void* f_20;                                 // 0x20
    void* f_28;                                 // 0x28
    void* f_30;                                 // 0x30
    void* f_38;                                 // 0x38
    unsigned char f_40;                         // 0x40
    unsigned char f_41;                         // 0x41
    unsigned char f_42;                         // 0x42
    unsigned char pad_43[0x1];
    float f_44;                                 // 0x44
    unsigned long long f_48;                    // 0x48
    float f_50;                                 // 0x50
    float f_54;                                 // 0x54
    float f_58;                                 // 0x58
    float f_5C;                                 // 0x5C
    float f_60;                                 // 0x60
    float f_64;                                 // 0x64
    float f_68;                                 // 0x68
    float f_6C;                                 // 0x6C
    unsigned long long f_70;                    // 0x70
    unsigned long long f_78;                    // 0x78
    unsigned long long f_80;                    // 0x80
    unsigned long long f_88;                    // 0x88
    unsigned long long f_90;                    // 0x90
    unsigned int f_98;                          // 0x98
    unsigned int f_9C;                          // 0x9C
    float f_A0;                                 // 0xA0

    bool has_A0() const { return (has_bits[0] & 0x2000000u) != 0; }
    bool has_9C() const { return (has_bits[0] & 0x1000000u) != 0; }
    bool has_98() const { return (has_bits[0] & 0x800000u) != 0; }
    bool has_90() const { return (has_bits[0] & 0x400000u) != 0; }
    bool has_88() const { return (has_bits[0] & 0x200000u) != 0; }
    bool has_80() const { return (has_bits[0] & 0x100000u) != 0; }
    bool has_78() const { return (has_bits[0] & 0x80000u) != 0; }
    bool has_70() const { return (has_bits[0] & 0x40000u) != 0; }
    bool has_6C() const { return (has_bits[0] & 0x20000u) != 0; }
    bool has_68() const { return (has_bits[0] & 0x10000u) != 0; }
    bool has_64() const { return (has_bits[0] & 0x8000u) != 0; }
    bool has_60() const { return (has_bits[0] & 0x4000u) != 0; }
    bool has_5C() const { return (has_bits[0] & 0x2000u) != 0; }
    bool has_58() const { return (has_bits[0] & 0x1000u) != 0; }
    bool has_54() const { return (has_bits[0] & 0x800u) != 0; }
    bool has_50() const { return (has_bits[0] & 0x400u) != 0; }
    bool has_44() const { return (has_bits[0] & 0x200u) != 0; }
    bool has_48() const { return (has_bits[0] & 0x100u) != 0; }
    bool has_42() const { return (has_bits[0] & 0x80u) != 0; }
    bool has_41() const { return (has_bits[0] & 0x40u) != 0; }
    bool has_40() const { return (has_bits[0] & 0x20u) != 0; }
    bool has_38() const { return (has_bits[0] & 0x10u) != 0; }
    bool has_30() const { return (has_bits[0] & 0x8u) != 0; }
    bool has_28() const { return (has_bits[0] & 0x4u) != 0; }
    bool has_20() const { return (has_bits[0] & 0x2u) != 0; }
    bool has_18() const { return (has_bits[0] & 0x1u) != 0; }
    const Message_0000000140740E30& get_18() const { return f_18 ? *(const Message_0000000140740E30*)f_18 : *(const Message_0000000140740E30*)((Default_141DEB8F8*)Default_141DEB8F8::default_instance_)->f_18; }
    const Message_0000000140750790& get_20() const { return f_20 ? *(const Message_0000000140750790*)f_20 : *(const Message_0000000140750790*)((Default_141DEB8F8*)Default_141DEB8F8::default_instance_)->f_20; }
    const Message_0000000140756C60& get_28() const { return f_28 ? *(const Message_0000000140756C60*)f_28 : *(const Message_0000000140756C60*)((Default_141DEB8F8*)Default_141DEB8F8::default_instance_)->f_28; }
    const Message_0000000140754B00& get_30() const { return f_30 ? *(const Message_0000000140754B00*)f_30 : *(const Message_0000000140754B00*)((Default_141DEB8F8*)Default_141DEB8F8::default_instance_)->f_30; }
    const Message_000000014074F2A0& get_38() const { return f_38 ? *(const Message_000000014074F2A0*)f_38 : *(const Message_000000014074F2A0*)((Default_141DEB8F8*)Default_141DEB8F8::default_instance_)->f_38; }
    void set_40(unsigned char value) { has_bits[0] |= 0x20u; f_40 = value; }
    void set_41(unsigned char value) { has_bits[0] |= 0x40u; f_41 = value; }
    void set_42(unsigned char value) { has_bits[0] |= 0x80u; f_42 = value; }
    void set_48(unsigned long long value) { has_bits[0] |= 0x100u; f_48 = value; }
    void set_44(float value) { has_bits[0] |= 0x200u; f_44 = value; }
    void set_50(float value) { has_bits[0] |= 0x400u; f_50 = value; }
    void set_54(float value) { has_bits[0] |= 0x800u; f_54 = value; }
    void set_58(float value) { has_bits[0] |= 0x1000u; f_58 = value; }
    void set_5C(float value) { has_bits[0] |= 0x2000u; f_5C = value; }
    void set_60(float value) { has_bits[0] |= 0x4000u; f_60 = value; }
    void set_64(float value) { has_bits[0] |= 0x8000u; f_64 = value; }
    void set_68(float value) { has_bits[0] |= 0x10000u; f_68 = value; }
    void set_6C(float value) { has_bits[0] |= 0x20000u; f_6C = value; }
    void set_70(unsigned long long value) { has_bits[0] |= 0x40000u; f_70 = value; }
    void set_78(unsigned long long value) { has_bits[0] |= 0x80000u; f_78 = value; }
    void set_80(unsigned long long value) { has_bits[0] |= 0x100000u; f_80 = value; }
    void set_88(unsigned long long value) { has_bits[0] |= 0x200000u; f_88 = value; }
    void set_90(unsigned long long value) { has_bits[0] |= 0x400000u; f_90 = value; }
    void set_98(unsigned int value) { has_bits[0] |= 0x800000u; f_98 = value; }
    void set_9C(unsigned int value) { has_bits[0] |= 0x1000000u; f_9C = value; }
    void set_A0(float value) { has_bits[0] |= 0x2000000u; f_A0 = value; }

    void MergeFrom(const Message_0000000140D7D160& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x0000000140D7D160
void Message_0000000140D7D160::MergeFrom(const Message_0000000140D7D160& from)
{
#line 1231 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\performance_decrease_update.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits[0] & 0xFFu)
    {
        if (from.has_18())
        {
            ((Message_0000000140740E30*)sub_000000014072B3E0((Message_14072B3E0*)this))->MergeFrom(from.get_18());
        }
        if (from.has_20())
        {
            ((Message_0000000140750790*)sub_000000014072B450((Owner_14072B450*)this))->MergeFrom(from.get_20());
        }
        if (from.has_28())
        {
            ((Message_0000000140756C60*)sub_000000014072B500((Owner_14072B500*)this))->MergeFrom(from.get_28());
        }
        if (from.has_30())
        {
            ((Message_0000000140754B00*)sub_000000014072B5C0((Message_14072B5C0*)this))->MergeFrom(from.get_30());
        }
        if (from.has_38())
        {
            ((Message_000000014074F2A0*)((Message_140C82D80*)this)->MutableChild())->MergeFrom(from.get_38());
        }
        if (from.has_40())
        {
            set_40(from.f_40);
        }
        if (from.has_41())
        {
            set_41(from.f_41);
        }
        if (from.has_42())
        {
            set_42(from.f_42);
        }
    }
    if (from.has_bits[0] & 0xFF00u)
    {
        if (from.has_48())
        {
            set_48(from.f_48);
        }
        if (from.has_44())
        {
            set_44(from.f_44);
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
    }
    if (from.has_bits[0] & 0xFF0000u)
    {
        if (from.has_68())
        {
            set_68(from.f_68);
        }
        if (from.has_6C())
        {
            set_6C(from.f_6C);
        }
        if (from.has_70())
        {
            set_70(from.f_70);
        }
        if (from.has_78())
        {
            set_78(from.f_78);
        }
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
            set_98(from.f_98);
        }
    }
    if (from.has_bits[0] & 0xFF000000u)
    {
        if (from.has_9C())
        {
            set_9C(from.f_9C);
        }
        if (from.has_A0())
        {
            set_A0(from.f_A0);
        }
    }
    sub_0000000140A7CDE0(&internal_metadata, &from.internal_metadata);
}
