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
String_1400357E0* sub_000000014005EEE0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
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
        sub_000000014005EEE0((String_1400357E0*)((void*)&message_), (const char*)((void*)szText), (__int64)(N - 1));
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

struct Array_1409EF5D0;
struct Message_00000001411F67B0;
struct Message_1410B7200;
struct Message_1410B72B0;
struct Message_1410B7360;
struct Message_1410B90A0;
struct ProtoString_14132B2C0;
struct RepeatedPtrField_1410B90A0;
struct Array_1409EF5D0
{
    void Reserve(int nMinimum);   // 0x00000001409EF5D0
};
struct Message_00000001411F67B0
{
    void MergeFrom(const Message_00000001411F67B0& from);   // 0x00000001411F67B0
};
void sub_0000000140A030D0(void* pTo, const void* pFrom);   // 0x0000000140A030D0
void sub_00000001410B7200(Message_1410B7200* pThis, const ProtoString_14132B2C0* pValue);   // 0x00000001410B7200
void sub_00000001410B72B0(Message_1410B72B0* pThis, const ProtoString_14132B2C0* pValue);   // 0x00000001410B72B0
void sub_00000001410B7360(Message_1410B7360* pThis, const ProtoString_14132B2C0* pValue);   // 0x00000001410B7360
Message_1410B90A0* sub_00000001410B90A0(RepeatedPtrField_1410B90A0* pField);   // 0x00000001410B90A0

// google::protobuf::RepeatedPtrField<T> (2.6).
struct RepeatedField_141205B10_20
{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    static Message_00000001411F67B0* cast(void* element) { return reinterpret_cast<Message_00000001411F67B0*>(element); }
    static void Merge(const Message_00000001411F67B0& from, Message_00000001411F67B0* to) { to->MergeFrom(from); }
    const Message_00000001411F67B0& Get(int index) const { return *cast(elements_[index]); }
    Message_00000001411F67B0* Add() { return reinterpret_cast<Message_00000001411F67B0*>(sub_00000001410B90A0(reinterpret_cast<RepeatedPtrField_1410B90A0*>(this))); }
    void Reserve(int new_size) { reinterpret_cast<Array_1409EF5D0*>(this)->Reserve(new_size); }

    void MergeFrom(const RepeatedField_141205B10_20& other) { MergeFromBase(other); }

    void MergeFromBase(const RepeatedField_141205B10_20& other)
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

struct Message_0000000141205B10
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits[1];                      // 0x10
    unsigned char pad_14[0x4];
    unsigned long long f_18;                    // 0x18
    RepeatedField_141205B10_20 f_20;            // 0x20
    void* f_38;                                 // 0x38
    void* f_40;                                 // 0x40
    void* f_48;                                 // 0x48
    unsigned char f_50;                         // 0x50

    bool has_50() const { return (has_bits[0] & 0x20u) != 0; }
    bool has_48() const { return (has_bits[0] & 0x10u) != 0; }
    bool has_40() const { return (has_bits[0] & 0x8u) != 0; }
    bool has_38() const { return (has_bits[0] & 0x4u) != 0; }
    bool has_18() const { return (has_bits[0] & 0x1u) != 0; }
    void set_18(unsigned long long value) { has_bits[0] |= 0x1u; f_18 = value; }
    void set_50(unsigned char value) { has_bits[0] |= 0x20u; f_50 = value; }

    void MergeFrom(const Message_0000000141205B10& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x0000000141205B10
void Message_0000000141205B10::MergeFrom(const Message_0000000141205B10& from)
{
#line 1080 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\authentication_types.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    f_20.MergeFrom(from.f_20);
    if (from.has_bits[0] & 0xFFu)
    {
        if (from.has_18())
        {
            set_18(from.f_18);
        }
        if (from.has_38())
        {
            sub_00000001410B7200((Message_1410B7200*)this, (const ProtoString_14132B2C0*)from.f_38);
        }
        if (from.has_40())
        {
            auto pValue = (const ProtoString_14132B2C0*)from.f_40;
            sub_00000001410B72B0((Message_1410B72B0*)this, pValue);
        }
        if (from.has_48())
        {
            auto pValue = (const ProtoString_14132B2C0*)from.f_48;
            sub_00000001410B7360((Message_1410B7360*)this, pValue);
        }
        if (from.has_50())
        {
            set_50(from.f_50);
        }
    }
    sub_0000000140A030D0(&internal_metadata, &from.internal_metadata);
}
