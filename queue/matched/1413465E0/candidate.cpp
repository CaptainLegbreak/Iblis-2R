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

struct Array_1409EF5D0;
struct Message_00000001413447E0;
struct Message_140BB0690;
struct Message_140BB7A90;
struct Message_140BF91F0;
struct Message_140BF92A0;
struct Message_140BF9350;
struct Message_141351550;
struct ProtoString_14132B2C0;
struct RepeatedPtrField_1413510B0;
struct RepeatedPtrField_141351550;
struct Array_1409EF5D0
{
    void Reserve(int nMinimum);   // 0x00000001409EF5D0
};
struct Message_00000001413447E0
{
    void MergeFrom(const Message_00000001413447E0& from);   // 0x00000001413447E0
};
struct RepeatedPtrField_1413510B0
{
    void MergeFrom(const RepeatedPtrField_1413510B0& other);   // 0x00000001413510B0
};
void sub_0000000140BB0690(Message_140BB0690* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB0690
void sub_0000000140BB7A90(Message_140BB7A90* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB7A90
void sub_0000000140BF91F0(Message_140BF91F0* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BF91F0
void sub_0000000140BF92A0(Message_140BF92A0* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BF92A0
void sub_0000000140BF9350(Message_140BF9350* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BF9350
Message_141351550* sub_0000000141351550(RepeatedPtrField_141351550* pField);   // 0x0000000141351550

// google::protobuf::RepeatedPtrField<T> (2.6).
struct RepeatedField_1413465E0_48
{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    static Message_00000001413447E0* cast(void* element) { return reinterpret_cast<Message_00000001413447E0*>(element); }
    static void Merge(const Message_00000001413447E0& from, Message_00000001413447E0* to) { to->MergeFrom(from); }
    const Message_00000001413447E0& Get(int index) const { return *cast(elements_[index]); }
    Message_00000001413447E0* Add() { return reinterpret_cast<Message_00000001413447E0*>(sub_0000000141351550(reinterpret_cast<RepeatedPtrField_141351550*>(this))); }
    void Reserve(int new_size) { reinterpret_cast<Array_1409EF5D0*>(this)->Reserve(new_size); }

    void MergeFrom(const RepeatedField_1413465E0_48& other) { MergeFromBase(other); }

    void MergeFromBase(const RepeatedField_1413465E0_48& other)
    {
#line 923 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\protobuf_blz\\2.6.0.31\\include\\google\\protobuf\\repeated_field.h"
        GOOGLE_CHECK_NE(&other, this);
        Reserve(current_size_ + other.current_size_);
        for (int i = 0; i < other.current_size_; i++)
        {
            Merge(other.Get(i), Add());
        }
    }
};

struct Message_00000001413465E0
{
    unsigned char head[8];                      // 0x00
    ProtoString_Typed field_8;                  // 0x08
    unsigned int has_bits[1];                      // 0x30
    unsigned char pad_34[0x4];
    void* f_38;                                 // 0x38
    void* f_40;                                 // 0x40
    RepeatedField_1413465E0_48 f_48;            // 0x48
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

    void MergeFrom(const Message_00000001413465E0& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x00000001413465E0
void Message_00000001413465E0::MergeFrom(const Message_00000001413465E0& from)
{
#line 1092 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\game_management.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    f_48.MergeFrom(from.f_48);
    ((RepeatedPtrField_1413510B0*)&f_68)->MergeFrom(*(const RepeatedPtrField_1413510B0*)&from.f_68);
    if (from.has_bits[0] & 0xFFu)
    {
        if (from.has_38())
        {
            sub_0000000140BB0690((Message_140BB0690*)this, (const ProtoString_14132B2C0*)from.f_38);
        }
        if (from.has_40())
        {
            sub_0000000140BB7A90((Message_140BB7A90*)this, (const ProtoString_14132B2C0*)from.f_40);
        }
        if (from.has_60())
        {
            sub_0000000140BF91F0((Message_140BF91F0*)this, (const ProtoString_14132B2C0*)from.f_60);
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
            sub_0000000140BF92A0((Message_140BF92A0*)this, (const ProtoString_14132B2C0*)from.f_88);
        }
        if (from.has_98())
        {
            sub_0000000140BF9350((Message_140BF9350*)this, (const ProtoString_14132B2C0*)from.f_98);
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
