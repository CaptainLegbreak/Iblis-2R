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

struct Default_141CEDBA8
{
    unsigned char pad_0[0x18];
    void* f_18;
    void* f_20;
    unsigned char pad_28[0x18];
    void* f_40;
    void* f_48;
    void* f_50;
    void* f_58;
    void* f_60;
    static void* default_instance_;   // 0x0000000141CEDBA8
};

struct Message_00000001406C03C0;
struct Message_00000001406ED0D0;
struct Message_1406A8DE0;
struct Message_1406B1F60;
struct Message_1406B2000;
struct Message_1406B20A0;
struct Message_1406B2160;
struct Message_1406BF380;
struct Message_1406BF410;
struct Owner_1406A8DE0;
struct Owner_1406B20A0;
struct RepeatedPtrField_1406B4910;
struct Message_00000001406CE500;
struct SubMerge_1406D1130;
struct Message_00000001406D9B30;
struct SubMerge_1406EAA60;
struct Message_00000001406F0330;
struct SubMessage_1406B1F60;
struct SubMessage_1406B2000;
struct SubMessage_1406BF380;
struct sub_00000001406CF9D0_Msg;
struct sub_00000001406EF100_Object;
struct Message_00000001406C03C0
{
    void MergeFrom(const Message_00000001406C03C0& from);   // 0x00000001406C03C0
};
struct Message_00000001406ED0D0
{
    void MergeFrom(const Message_00000001406ED0D0& from);   // 0x00000001406ED0D0
};
struct RepeatedPtrField_1406B4910
{
    void MergeFrom(const RepeatedPtrField_1406B4910& other);   // 0x00000001406B4910
};
struct Message_00000001406CE500
{
    void MergeFrom(const Message_00000001406CE500& from);   // 0x00000001406CE500
};
struct SubMerge_1406D1130
{
    void MergeFrom(const void* pFrom);   // 0x00000001406D1130
    // iblis: differs called here on the sub-message; the established declaration only takes its address
};
struct Message_00000001406D9B30
{
    void MergeFrom(const Message_00000001406D9B30& from);   // 0x00000001406D9B30
};
struct SubMerge_1406EAA60
{
    void MergeFrom(const void* pFrom);   // 0x00000001406EAA60
};
struct Message_00000001406F0330
{
    void MergeFrom(const Message_00000001406F0330& from);   // 0x00000001406F0330
};
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
SubMessage_1406B1F60* sub_00000001406B1F60(Message_1406B1F60* pThis);   // 0x00000001406B1F60
SubMessage_1406B2000* sub_00000001406B2000(Message_1406B2000* pThis);   // 0x00000001406B2000
Message_1406B20A0* sub_00000001406B20A0(Owner_1406B20A0* pOwner);   // 0x00000001406B20A0
sub_00000001406CF9D0_Msg* sub_00000001406B2160(Message_1406B2160* pThis);   // 0x00000001406B2160
SubMessage_1406BF380* sub_00000001406BF380(Message_1406BF380* pThis);   // 0x00000001406BF380
sub_00000001406EF100_Object* sub_00000001406BF410(Message_1406BF410* pThis);   // 0x00000001406BF410
void sub_0000000140A030D0(void* pTo, const void* pFrom);   // 0x0000000140A030D0

struct Message_00000001406C18B0
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits;                      // 0x10
    unsigned char pad_14[0x4];
    void* f_18;                                 // 0x18
    void* f_20;                                 // 0x20
    unsigned char f_28[0x18];                   // 0x28
    void* f_40;                                 // 0x40
    void* f_48;                                 // 0x48
    void* f_50;                                 // 0x50
    void* f_58;                                 // 0x58
    void* f_60;                                 // 0x60

    bool has_60() const { return (has_bits & 0x80u) != 0; }
    bool has_58() const { return (has_bits & 0x40u) != 0; }
    bool has_50() const { return (has_bits & 0x20u) != 0; }
    bool has_48() const { return (has_bits & 0x10u) != 0; }
    bool has_40() const { return (has_bits & 0x8u) != 0; }
    bool has_20() const { return (has_bits & 0x2u) != 0; }
    bool has_18() const { return (has_bits & 0x1u) != 0; }
    const void* get_18() const { return f_18 ? f_18 : ((Default_141CEDBA8*)Default_141CEDBA8::default_instance_)->f_18; }
    const Message_00000001406C03C0& get_20() const { return f_20 ? *(const Message_00000001406C03C0*)f_20 : *(const Message_00000001406C03C0*)((Default_141CEDBA8*)Default_141CEDBA8::default_instance_)->f_20; }
    const Message_00000001406ED0D0& get_40() const { return f_40 ? *(const Message_00000001406ED0D0*)f_40 : *(const Message_00000001406ED0D0*)((Default_141CEDBA8*)Default_141CEDBA8::default_instance_)->f_40; }
    const void* get_48() const { return f_48 ? f_48 : ((Default_141CEDBA8*)Default_141CEDBA8::default_instance_)->f_48; }
    const void* get_50() const { return f_50 ? f_50 : ((Default_141CEDBA8*)Default_141CEDBA8::default_instance_)->f_50; }
    const void* get_58() const { return f_58 ? f_58 : ((Default_141CEDBA8*)Default_141CEDBA8::default_instance_)->f_58; }
    const void* get_60() const { return f_60 ? f_60 : ((Default_141CEDBA8*)Default_141CEDBA8::default_instance_)->f_60; }

    void MergeFrom(const Message_00000001406C18B0& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x00000001406C18B0
void Message_00000001406C18B0::MergeFrom(const Message_00000001406C18B0& from)
{
#line 947 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\protobuf\\D2Proto\\game_player_died.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    ((RepeatedPtrField_1406B4910*)&f_28)->MergeFrom(*(const RepeatedPtrField_1406B4910*)&from.f_28);
    if (from.has_bits & 0xFFu)
    {
        if (from.has_18())
        {
            ((Message_00000001406D9B30*)sub_00000001406A8DE0((Owner_1406A8DE0*)this))->MergeFrom(*(const Message_00000001406D9B30*)from.get_18());
        }
        if (from.has_20())
        {
            ((Message_00000001406C03C0*)sub_00000001406BF380((Message_1406BF380*)this))->MergeFrom(from.get_20());
        }
        if (from.has_40())
        {
            ((Message_00000001406ED0D0*)sub_00000001406B1F60((Message_1406B1F60*)this))->MergeFrom(from.get_40());
        }
        if (from.has_48())
        {
            ((SubMerge_1406EAA60*)sub_00000001406B2000((Message_1406B2000*)this))->MergeFrom(from.get_48());
        }
        if (from.has_50())
        {
            ((Message_00000001406CE500*)sub_00000001406B20A0((Owner_1406B20A0*)this))->MergeFrom(*(const Message_00000001406CE500*)from.get_50());
        }
        if (from.has_58())
        {
            ((SubMerge_1406D1130*)sub_00000001406B2160((Message_1406B2160*)this))->MergeFrom(from.get_58());
        }
        if (from.has_60())
        {
            ((Message_00000001406F0330*)sub_00000001406BF410((Message_1406BF410*)this))->MergeFrom(*(const Message_00000001406F0330*)from.get_60());
        }
    }
    sub_0000000140A030D0(&internal_metadata, &from.internal_metadata);
}
