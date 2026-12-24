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

struct Message_0000000141331BA0;
struct Default_141D21410
{
    unsigned char pad_0[0x60];
    Message_0000000141331BA0* f_60;
    static void* default_instance_;   // 0x0000000141D21410
};

struct Message_0000000141331BA0
{
    void MergeFrom(const Message_0000000141331BA0& from);   // 0x0000000141331BA0
};
struct RepeatedPtrField_1406C5E70
{
    void MergeFrom(const RepeatedPtrField_1406C5E70& other);   // 0x00000001406C5E70
};
struct RepeatedHead_1413328F0
{
    void** elements;
    int current_size;
    int total_size;
};
struct Message_141330270;
struct Owner_141330270;
Message_141330270* sub_0000000141330270(Owner_141330270* pThis);   // 0x0000000141330270

struct Message_1413328F0
{
    unsigned char head[8];                      // 0x00
    void* unknown_fields_data;                  // 0x08
    __int64 unknown_fields_size;                // 0x10
    unsigned char pad_18[0x18];
    unsigned int has_bits[1];                   // 0x30
    unsigned char pad_34[0x4];
    RepeatedHead_1413328F0 f_38;                // 0x38
    int f_48;                                   // 0x48
    bool f_4C;                                  // 0x4C
    unsigned char pad_4D[0x3];
    RepeatedHead_1413328F0 f_50;                // 0x50
    Message_0000000141331BA0* f_60;             // 0x60
    int f_68;                                   // 0x68

    bool has_48() const { return (has_bits[0] & 0x1u) != 0; }
    bool has_4C() const { return (has_bits[0] & 0x8u) != 0; }
    bool has_68() const { return (has_bits[0] & 0x10u) != 0; }
    bool has_60() const { return (has_bits[0] & 0x20u) != 0; }
    void set_48(int value) { has_bits[0] |= 0x1u; f_48 = value; }
    void set_4C(bool value) { has_bits[0] |= 0x8u; f_4C = value; }
    void set_68(int value) { has_bits[0] |= 0x10u; f_68 = value; }
    const Message_0000000141331BA0& get_60() const { return f_60 ? *f_60 : *((Default_141D21410*)Default_141D21410::default_instance_)->f_60; }

    void MergeFrom(const Message_1413328F0& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x00000001413328F0
void Message_1413328F0::MergeFrom(const Message_1413328F0& from)
{
#line 1107 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\terror_zones.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    ((RepeatedPtrField_1406C5E70*)&f_38)->MergeFrom(*(const RepeatedPtrField_1406C5E70*)&from.f_38);
    ((RepeatedPtrField_1406C5E70*)&f_50)->MergeFrom(*(const RepeatedPtrField_1406C5E70*)&from.f_50);
    if (from.has_bits[0] & 0xFFu)
    {
        if (from.has_48())
        {
            set_48(from.f_48);
        }
        if (from.has_4C())
        {
            set_4C(from.f_4C);
        }
        if (from.has_68())
        {
            set_68(from.f_68);
        }
        if (from.has_60())
        {
            ((Message_0000000141331BA0*)sub_0000000141330270((Owner_141330270*)this))->MergeFrom(from.get_60());
        }
    }
    ((String_1400357E0*)&unknown_fields_data)->append((const char*)from.unknown_fields_data, from.unknown_fields_size);
}
