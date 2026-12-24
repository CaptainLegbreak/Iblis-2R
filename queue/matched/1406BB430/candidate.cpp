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

struct Default_141CEDB80
{
    unsigned char pad_0[0x18];
    void* f_18;
    unsigned char pad_20[0x18];
    void* f_38;
    void* f_40;
    void* f_48;
    void* f_50;
    void* f_58;
    static void* default_instance_;   // 0x0000000141CEDB80
};

struct Child_1406B96E0;
struct Message_00000001406BA320;
struct Message_00000001406ED0D0;
struct Message_1406B7DC0;
struct Message_1406B7E60;
struct Message_1406B7FC0;
struct Message_1406B96E0;
struct Message_1406B9770;
struct Message_141157C40;
struct Owner_1406B7F00;
struct Owner_1406B9770;
struct RepeatedPtrField_1406B4910;
struct Message_00000001406CE500;
struct SubMerge_1406D1130;
struct Message_00000001406D9B30;
struct SubMerge_1406EAA60;
struct SubMessage_1406B7DC0;
struct SubMessage_1406B7E60;
struct sub_00000001406CF9D0_Msg;
struct Message_00000001406BA320
{
    void MergeFrom(const Message_00000001406BA320& from);   // 0x00000001406BA320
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
SubMessage_1406B7DC0* sub_00000001406B7DC0(Message_1406B7DC0* pThis);   // 0x00000001406B7DC0
SubMessage_1406B7E60* sub_00000001406B7E60(Message_1406B7E60* pThis);   // 0x00000001406B7E60
Message_141157C40* sub_00000001406B7F00(Owner_1406B7F00* pThis);   // 0x00000001406B7F00
sub_00000001406CF9D0_Msg* sub_00000001406B7FC0(Message_1406B7FC0* pThis);   // 0x00000001406B7FC0
Child_1406B96E0* sub_00000001406B96E0(Message_1406B96E0* pThis);   // 0x00000001406B96E0
Message_1406B9770* sub_00000001406B9770(Owner_1406B9770* pThis);   // 0x00000001406B9770
void sub_0000000140A030D0(void* pTo, const void* pFrom);   // 0x0000000140A030D0

struct Message_00000001406BB430
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits;                      // 0x10
    unsigned char pad_14[0x4];
    void* f_18;                                 // 0x18
    unsigned char f_20[0x18];                   // 0x20
    void* f_38;                                 // 0x38
    void* f_40;                                 // 0x40
    void* f_48;                                 // 0x48
    void* f_50;                                 // 0x50
    void* f_58;                                 // 0x58

    bool has_58() const { return (has_bits & 0x40u) != 0; }
    bool has_50() const { return (has_bits & 0x20u) != 0; }
    bool has_48() const { return (has_bits & 0x10u) != 0; }
    bool has_40() const { return (has_bits & 0x8u) != 0; }
    bool has_38() const { return (has_bits & 0x4u) != 0; }
    bool has_18() const { return (has_bits & 0x1u) != 0; }
    const Message_00000001406BA320& get_18() const { return f_18 ? *(const Message_00000001406BA320*)f_18 : *(const Message_00000001406BA320*)((Default_141CEDB80*)Default_141CEDB80::default_instance_)->f_18; }
    const Message_00000001406ED0D0& get_38() const { return f_38 ? *(const Message_00000001406ED0D0*)f_38 : *(const Message_00000001406ED0D0*)((Default_141CEDB80*)Default_141CEDB80::default_instance_)->f_38; }
    const void* get_40() const { return f_40 ? f_40 : ((Default_141CEDB80*)Default_141CEDB80::default_instance_)->f_40; }
    const void* get_48() const { return f_48 ? f_48 : ((Default_141CEDB80*)Default_141CEDB80::default_instance_)->f_48; }
    const void* get_50() const { return f_50 ? f_50 : ((Default_141CEDB80*)Default_141CEDB80::default_instance_)->f_50; }
    const void* get_58() const { return f_58 ? f_58 : ((Default_141CEDB80*)Default_141CEDB80::default_instance_)->f_58; }

    void MergeFrom(const Message_00000001406BB430& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x00000001406BB430
void Message_00000001406BB430::MergeFrom(const Message_00000001406BB430& from)
{
#line 812 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\protobuf\\D2Proto\\game_ended.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    ((RepeatedPtrField_1406B4910*)&f_20)->MergeFrom(*(const RepeatedPtrField_1406B4910*)&from.f_20);
    if (from.has_bits & 0xFFu)
    {
        if (from.has_18())
        {
            ((Message_00000001406BA320*)sub_00000001406B96E0((Message_1406B96E0*)this))->MergeFrom(from.get_18());
        }
        if (from.has_38())
        {
            ((Message_00000001406ED0D0*)sub_00000001406B7DC0((Message_1406B7DC0*)this))->MergeFrom(from.get_38());
        }
        if (from.has_40())
        {
            ((SubMerge_1406EAA60*)sub_00000001406B7E60((Message_1406B7E60*)this))->MergeFrom(from.get_40());
        }
        if (from.has_48())
        {
            ((Message_00000001406CE500*)sub_00000001406B7F00((Owner_1406B7F00*)this))->MergeFrom(*(const Message_00000001406CE500*)from.get_48());
        }
        if (from.has_50())
        {
            ((SubMerge_1406D1130*)sub_00000001406B7FC0((Message_1406B7FC0*)this))->MergeFrom(from.get_50());
        }
        if (from.has_58())
        {
            ((Message_00000001406D9B30*)sub_00000001406B9770((Owner_1406B9770*)this))->MergeFrom(*(const Message_00000001406D9B30*)from.get_58());
        }
    }
    sub_0000000140A030D0(&internal_metadata, &from.internal_metadata);
}
