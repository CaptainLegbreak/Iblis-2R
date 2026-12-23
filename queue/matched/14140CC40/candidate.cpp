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

IAllocator_415AEB00* sub_0000000140BB4BD0();                          // 0x0000000140BB4BD0
struct String_140035890;
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
void sub_0000000140A6BF50();                                          // 0x0000000140A6BF50

struct ProtobufMessage_ProtoMerge
{
};

void sub_0000000140A70290(const ProtobufMessage_ProtoMerge& from, ProtobufMessage_ProtoMerge* pTo); // 0x0000000140A70290

extern void* g_0000000141F25B98; // 0x0000000141F25B98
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
    unsigned long long bInline : 1; // set: pData is the local buffer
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
extern ProtobufLogHandler_ProtoMerge* g_0000000141D0CF58; // 0x0000000141D0CF58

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
struct Field_14140E610;
struct RepeatedPtrField_14140E490;
struct Message_0000000141408600;
struct Array_140A692E0
{
    void Reserve(int nMinimum); // 0x0000000140A692E0
};
struct RepeatedPtrField_14140E490
{
    void MergeFrom(const RepeatedPtrField_14140E490& other); // 0x000000014140E490
};
struct Message_0000000141408600
{
    void MergeFrom(const Message_0000000141408600& from); // 0x0000000141408600
};
void* sub_000000014140E610(Field_14140E610* p); // 0x000000014140E610

// google::protobuf::RepeatedPtrField<T> (2.6), its MergeFrom inlined here.
struct RepeatedField_14140CC40_40
{
    void** elements_;    // 0x00
    int current_size_;   // 0x08
    int allocated_size_; // 0x0C
    int total_size_;     // 0x10

    const void* Get(int nIndex) const
    {
        return elements_[nIndex];
    }

    void MergeFrom(const RepeatedField_14140CC40_40& other)
    {
#line 923 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\protobuf_blz\\2.6.0.31\\include\\google\\protobuf\\repeated_field.h"
        GOOGLE_CHECK_NE(&other, this);
        ((Array_140A692E0*)this)->Reserve((int)current_size_ + other.current_size_);
        for (int i = 0; i < other.current_size_; i++)
        {
            ((Message_0000000141408600*)sub_000000014140E610((Field_14140E610*)this))->MergeFrom(*(const Message_0000000141408600*)other.Get(i));
        }
    }
};

struct Message_000000014140CC40
{
    unsigned char head[8];     // 0x00
    ProtoString_Typed field_8; // 0x08
    unsigned int has_bits[1];  // 0x30
    unsigned char pad_34[0x4];
    unsigned long long f_38;         // 0x38
    RepeatedField_14140CC40_40 f_40; // 0x40
    unsigned char f_58[0x18];        // 0x58
    unsigned char f_70;              // 0x70
    unsigned char pad_71[0x3];
    unsigned int f_74; // 0x74

    bool has_74() const
    {
        return (has_bits[0] & 0x10u) != 0;
    }
    bool has_70() const
    {
        return (has_bits[0] & 0x8u) != 0;
    }
    bool has_38() const
    {
        return (has_bits[0] & 0x1u) != 0;
    }
    void set_38(unsigned long long value)
    {
        has_bits[0] |= 0x1u;
        f_38 = value;
    }
    void set_70(unsigned char value)
    {
        has_bits[0] |= 0x8u;
        f_70 = value;
    }
    void set_74(unsigned int value)
    {
        has_bits[0] |= 0x10u;
        f_74 = value;
    }

    void MergeFrom(const Message_000000014140CC40& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x000000014140CC40
void Message_000000014140CC40::MergeFrom(const Message_000000014140CC40& from)
{
    [&]
    {
#line 3690 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\lobby.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    }();
    f_40.MergeFrom(from.f_40);
    ((RepeatedPtrField_14140E490*)&f_58)->MergeFrom(*(const RepeatedPtrField_14140E490*)&from.f_58);
    if (from.has_bits[0] & 0xFFu)
    {
        if (from.has_38())
        {
            set_38(from.f_38);
        }
        if (from.has_70())
        {
            set_70(from.f_70);
        }
        if (from.has_74())
        {
            set_74(from.f_74);
        }
    }
    field_8.Append(from.field_8);
}
