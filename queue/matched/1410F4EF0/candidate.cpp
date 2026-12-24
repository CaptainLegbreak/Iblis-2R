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

struct Array_1409EF5D0;
struct Message_00000001410F40C0;
struct Message_14110D3C0;
struct RepeatedPtrField_141109670;
struct RepeatedPtrField_14110D3C0;
struct Array_1409EF5D0
{
    void Reserve(int nMinimum);   // 0x00000001409EF5D0
};
struct Message_00000001410F40C0
{
    void MergeFrom(const Message_00000001410F40C0& from);   // 0x00000001410F40C0
};
struct RepeatedPtrField_141109670
{
    void MergeFrom(const RepeatedPtrField_141109670& other);   // 0x0000000141109670
};
void sub_0000000140A030D0(void* pTo, const void* pFrom);   // 0x0000000140A030D0
Message_14110D3C0* sub_000000014110D3C0(RepeatedPtrField_14110D3C0* pField);   // 0x000000014110D3C0

// google::protobuf::RepeatedPtrField<T> (2.6), its MergeFrom inlined here.
struct RepeatedField_1410F4EF0_58
{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    const Message_00000001410F40C0& Get(int nIndex) const { return *static_cast<Message_00000001410F40C0*>(elements_[nIndex]); }

    void MergeFrom(const RepeatedField_1410F4EF0_58& other)
    {
#line 923 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\protobuf_blz\\2.6.0.31\\include\\google\\protobuf\\repeated_field.h"
        GOOGLE_CHECK_NE(&other, this);
        ((Array_1409EF5D0*)this)->Reserve((int)current_size_ + other.current_size_);
        for (int i = 0; i < other.current_size_; i++)
        {
            ((Message_00000001410F40C0*)sub_000000014110D3C0((RepeatedPtrField_14110D3C0*)this))->MergeFrom(other.Get(i));
        }
    }
};

struct Message_00000001410F4EF0
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits[1];                      // 0x10
    unsigned char pad_14[0x4];
    unsigned int f_18;                          // 0x18
    unsigned int f_1C;                          // 0x1C
    unsigned char f_20[0x18];                   // 0x20
    unsigned char f_38[0x18];                   // 0x38
    unsigned int f_50;                          // 0x50
    unsigned int f_54;                          // 0x54
    RepeatedField_1410F4EF0_58 f_58;            // 0x58

    bool has_54() const { return (has_bits[0] & 0x40u) != 0; }
    bool has_50() const { return (has_bits[0] & 0x4u) != 0; }
    bool has_1C() const { return (has_bits[0] & 0x2u) != 0; }
    bool has_18() const { return (has_bits[0] & 0x1u) != 0; }
    void set_18(unsigned int value) { has_bits[0] |= 0x1u; f_18 = value; }
    void set_1C(unsigned int value) { has_bits[0] |= 0x2u; f_1C = value; }
    void set_50(unsigned int value) { has_bits[0] |= 0x4u; f_50 = value; }
    void set_54(unsigned int value) { has_bits[0] |= 0x40u; f_54 = value; }

    void MergeFrom(const Message_00000001410F4EF0& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x00000001410F4EF0
void Message_00000001410F4EF0::MergeFrom(const Message_00000001410F4EF0& from)
{
#line 3873 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\account_types.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    ((RepeatedPtrField_141109670*)&f_20)->MergeFrom(*(const RepeatedPtrField_141109670*)&from.f_20);
    ((RepeatedPtrField_141109670*)&f_38)->MergeFrom(*(const RepeatedPtrField_141109670*)&from.f_38);
    f_58.MergeFrom(from.f_58);
    // non-original: a lambda around the rest; its copies give the values the original's registers
    [&]() mutable
    {
            if (from.has_bits[0] & 0xFFu)
            {
                if (from.has_18())
                {
                    set_18(from.f_18);
                }
                if (from.has_1C())
                {
                    set_1C(from.f_1C);
                }
                if (from.has_50())
                {
                    set_50(from.f_50);
                }
                if (from.has_54())
                {
                    set_54(from.f_54);
                }
            }
            sub_0000000140A030D0(&internal_metadata, &from.internal_metadata);
    }();
}
