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
    unsigned long long nCapacity : 63;
    unsigned long long bInline : 1;             // set: pData is the local buffer
    char aBuffer[16];

    ProtoString_ProtoMerge()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 15;
        bInline = 1;
        *pData = 0;
    }

    ~ProtoString_ProtoMerge()
    {
        if (!bInline)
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

struct ProtoString_Typed
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    void Append(const ProtoString_Typed& from)
    {
        sub_000000014005F130((String_140035890*)this, (const char*)from.pData, from.nSize);
    }
};

struct Array_140A692E0;
struct Message_00000001413D2FB0;
struct Message_140C2B580;
struct Message_140C32A00;
struct Message_140C74780;
struct Message_140C74830;
struct Message_140C748E0;
struct Message_1413DFED0;
struct ProtoString_1413B9650;
struct RepeatedPtrField_1413DFA30;
struct RepeatedPtrField_1413DFED0;
struct Array_140A692E0
{
    void Reserve(int nMinimum);   // 0x0000000140A692E0
};
struct Message_00000001413D2FB0
{
    void MergeFrom(const Message_00000001413D2FB0& from);   // 0x00000001413D2FB0
};
struct RepeatedPtrField_1413DFA30
{
    void MergeFrom(const RepeatedPtrField_1413DFA30& other);   // 0x00000001413DFA30
};
void sub_0000000140C2B580(Message_140C2B580* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C2B580
void sub_0000000140C32A00(Message_140C32A00* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C32A00
void sub_0000000140C74780(Message_140C74780* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C74780
void sub_0000000140C74830(Message_140C74830* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C74830
void sub_0000000140C748E0(Message_140C748E0* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C748E0
Message_1413DFED0* sub_00000001413DFED0(RepeatedPtrField_1413DFED0* pField);   // 0x00000001413DFED0

// google::protobuf::RepeatedPtrField<T> (2.6).
struct RepeatedField_1413D4DB0_48
{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    static Message_00000001413D2FB0* cast(void* element) { return reinterpret_cast<Message_00000001413D2FB0*>(element); }
    static void Merge(const Message_00000001413D2FB0& from, Message_00000001413D2FB0* to) { to->MergeFrom(from); }
    const Message_00000001413D2FB0& Get(int index) const { return *cast(elements_[index]); }
    Message_00000001413D2FB0* Add() { return reinterpret_cast<Message_00000001413D2FB0*>(sub_00000001413DFED0(reinterpret_cast<RepeatedPtrField_1413DFED0*>(this))); }
    void Reserve(int new_size) { reinterpret_cast<Array_140A692E0*>(this)->Reserve(new_size); }

    void MergeFrom(const RepeatedField_1413D4DB0_48& other) { MergeFromBase(other); }

    void MergeFromBase(const RepeatedField_1413D4DB0_48& other)
    {
#line 923 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\protobuf_blz\\2.6.0.31\\include\\google\\protobuf\\repeated_field.h"
        GOOGLE_CHECK_NE(&other, this);
        Reserve(current_size_ + other.current_size_);
        for (int i = 0; i < other.current_size_; i++)
        {
            Merge(other.Get(i), Add());
        }
    }
};

struct Message_00000001413D4DB0
{
    unsigned char head[8];                      // 0x00
    ProtoString_Typed field_8;                  // 0x08
    unsigned int has_bits[1];                      // 0x30
    unsigned char pad_34[0x4];
    void* f_38;                                 // 0x38
    void* f_40;                                 // 0x40
    RepeatedField_1413D4DB0_48 f_48;            // 0x48
    void* f_60;                                 // 0x60
    unsigned char f_68[0x18];                   // 0x68
    unsigned int f_80;                          // 0x80
    unsigned int f_84;                          // 0x84
    void* f_88;                                 // 0x88
    unsigned int f_90;                          // 0x90
    unsigned char f_94;                         // 0x94
    unsigned char pad_95[0x3];
    void* f_98;                                 // 0x98
    unsigned int f_A0;                          // 0xA0

    bool has_A0() const { return (has_bits[0] & 0x800u) != 0; }
    bool has_94() const { return (has_bits[0] & 0x400u) != 0; }
    bool has_98() const { return (has_bits[0] & 0x200u) != 0; }
    bool has_88() const { return (has_bits[0] & 0x100u) != 0; }
    bool has_90() const { return (has_bits[0] & 0x80u) != 0; }
    bool has_84() const { return (has_bits[0] & 0x40u) != 0; }
    bool has_80() const { return (has_bits[0] & 0x20u) != 0; }
    bool has_60() const { return (has_bits[0] & 0x8u) != 0; }
    bool has_40() const { return (has_bits[0] & 0x2u) != 0; }
    bool has_38() const { return (has_bits[0] & 0x1u) != 0; }
    void set_80(unsigned int value) { has_bits[0] |= 0x20u; f_80 = value; }
    void set_84(unsigned int value) { has_bits[0] |= 0x40u; f_84 = value; }
    void set_90(unsigned int value) { has_bits[0] |= 0x80u; f_90 = value; }
    void set_94(unsigned char value) { has_bits[0] |= 0x400u; f_94 = value; }
    void set_A0(unsigned int value) { has_bits[0] |= 0x800u; f_A0 = value; }

    void MergeFrom(const Message_00000001413D4DB0& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x00000001413D4DB0
void Message_00000001413D4DB0::MergeFrom(const Message_00000001413D4DB0& from)
{
#line 1092 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\game_management.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    f_48.MergeFrom(from.f_48);
    ((RepeatedPtrField_1413DFA30*)&f_68)->MergeFrom(*(const RepeatedPtrField_1413DFA30*)&from.f_68);
    if (from.has_bits[0] & 0xFFu)
    {
        if (from.has_38())
        {
            sub_0000000140C2B580((Message_140C2B580*)this, (const ProtoString_1413B9650*)from.f_38);
        }
        if (from.has_40())
        {
            sub_0000000140C32A00((Message_140C32A00*)this, (const ProtoString_1413B9650*)from.f_40);
        }
        if (from.has_60())
        {
            sub_0000000140C74780((Message_140C74780*)this, (const ProtoString_1413B9650*)from.f_60);
        }
        if (from.has_80())
        {
            set_80(from.f_80);
        }
        if (from.has_84())
        {
            set_84(from.f_84);
        }
        if (from.has_90())
        {
            set_90(from.f_90);
        }
    }
    if (from.has_bits[0] & 0xFF00u)
    {
        if (from.has_88())
        {
            sub_0000000140C74830((Message_140C74830*)this, (const ProtoString_1413B9650*)from.f_88);
        }
        if (from.has_98())
        {
            sub_0000000140C748E0((Message_140C748E0*)this, (const ProtoString_1413B9650*)from.f_98);
        }
        if (from.has_94())
        {
            set_94(from.f_94);
        }
        if (from.has_A0())
        {
            set_A0(from.f_A0);
        }
    }
    field_8.Append(from.field_8);
}
