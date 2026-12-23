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

struct Array_140A692E0;
struct Message_00000001412684B0;
struct Msg_141267130;
struct Field_141269640;
struct Array_140A692E0
{
    void Reserve(int nMinimum);   // 0x0000000140A692E0
};
struct Message_00000001412684B0
{
    void MergeFrom(const Message_00000001412684B0& from);   // 0x00000001412684B0
};
void sub_0000000140A7CDE0(void* pTo, const void* pFrom);   // 0x0000000140A7CDE0
Msg_141267130* sub_0000000141269640(Field_141269640* pField);   // 0x0000000141269640

// google::protobuf::RepeatedPtrField<T> (2.6), its MergeFrom inlined here.
struct RepeatedField_141269330_18
{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    const Message_00000001412684B0& Get(int nIndex) const { return *static_cast<Message_00000001412684B0*>(elements_[nIndex]); }

    void MergeFrom(const RepeatedField_141269330_18& other)
    {
#line 923 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\protobuf_blz\\2.6.0.31\\include\\google\\protobuf\\repeated_field.h"
        GOOGLE_CHECK_NE(&other, this);
        ((Array_140A692E0*)this)->Reserve((int)current_size_ + other.current_size_);
        for (int i = 0; i < other.current_size_; i++)
        {
            ((Message_00000001412684B0*)sub_0000000141269640((Field_141269640*)this))->MergeFrom(other.Get(i));
        }
    }
};

struct Message_0000000141269330
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits[1];                   // 0x10
    int nCachedSize;                            // 0x14
    RepeatedField_141269330_18 f_18;            // 0x18
    unsigned int f_30;                          // 0x30
    unsigned int f_34;                          // 0x34
    unsigned int f_38;                          // 0x38
    float f_3C;                                 // 0x3C

    bool has_30() const { return (has_bits[0] & 0x2u) != 0; }
    bool has_34() const { return (has_bits[0] & 0x4u) != 0; }
    bool has_38() const { return (has_bits[0] & 0x8u) != 0; }
    bool has_3C() const { return (has_bits[0] & 0x10u) != 0; }
    void set_30(unsigned int value) { has_bits[0] |= 0x2u; f_30 = value; }
    void set_34(unsigned int value) { has_bits[0] |= 0x4u; f_34 = value; }
    void set_38(unsigned int value) { has_bits[0] |= 0x8u; f_38 = value; }
    void set_3C(float value) { has_bits[0] |= 0x10u; f_3C = value; }

    void MergeFrom(const Message_0000000141269330& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x0000000141269330
void Message_0000000141269330::MergeFrom(const Message_0000000141269330& from)
{
#line 1294 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\rpc_config.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    f_18.MergeFrom(from.f_18);
    // non-original: a lambda around the rest; its copies give the values the original's registers
    [&]() mutable
    {
            if (from.has_bits[0] & (0xFFu << (1 % 32)))
            {
                if (from.has_30())
                {
                    set_30(from.f_30);
                }
                if (from.has_34())
                {
                    set_34(from.f_34);
                }
                if (from.has_38())
                {
                    set_38(from.f_38);
                }
                if (from.has_3C())
                {
                    set_3C(from.f_3C);
                }
            }
            sub_0000000140A7CDE0(&internal_metadata, &from.internal_metadata);
    }();
}
