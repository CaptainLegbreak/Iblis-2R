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

struct Message_141382CA0;
struct RepeatedPtrField_14015C740;
struct Message_140C2B580;
struct ProtoString_1413B9650;
struct Message_140C32A00;
struct Array_140A692E0
{
    void Reserve(int nMinimum);   // 0x0000000140A692E0
};
struct Message_00000001414304F0
{
    void MergeFrom(const Message_00000001414304F0& from);   // 0x00000001414304F0
};
Message_141382CA0* sub_0000000141382CA0(RepeatedPtrField_14015C740* pool);   // 0x0000000141382CA0
void sub_0000000140C2B580(Message_140C2B580* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C2B580
void sub_0000000140C32A00(Message_140C32A00* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C32A00

// google::protobuf::RepeatedPtrField<T> (2.6).
struct RepeatedPtrField_141430FD0
{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    static Message_00000001414304F0* cast(void* element) { return reinterpret_cast<Message_00000001414304F0*>(element); }
    static void Merge(const Message_00000001414304F0& from, Message_00000001414304F0* to) { to->MergeFrom(from); }
    const Message_00000001414304F0& Get(int index) const { return *cast(elements_[index]); }
    Message_00000001414304F0* Add() { return reinterpret_cast<Message_00000001414304F0*>(sub_0000000141382CA0(reinterpret_cast<RepeatedPtrField_14015C740*>(this))); }
    void Reserve(int new_size) { reinterpret_cast<Array_140A692E0*>(this)->Reserve(new_size); }

    void MergeFrom(const RepeatedPtrField_141430FD0& other)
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

struct Message_141430FD0
{
    const void* pVtbl;                          // 0x00
    void* _unknown_fields_[5];                  // 0x08
    unsigned int _has_bits_[1];                 // 0x30
    int _cached_size_;                          // 0x34
    ProtoString_1413B9650* f38_;                // 0x38
    ProtoString_1413B9650* f40_;                // 0x40
    RepeatedPtrField_141430FD0 f48_;            // 0x48

    bool has_f38() const { return (_has_bits_[0] & 0x1u) != 0; }
    void set_f38(const ProtoString_1413B9650* value) { sub_0000000140C2B580(reinterpret_cast<Message_140C2B580*>(this), value); }
    bool has_f40() const { return (_has_bits_[0] & 0x2u) != 0; }
    void set_f40(const ProtoString_1413B9650* value) { sub_0000000140C32A00(reinterpret_cast<Message_140C32A00*>(this), value); }
    void MergeFrom(const Message_141430FD0& from);
};

// 0x0000000141430FD0
void Message_141430FD0::MergeFrom(const Message_141430FD0& from)
{
#line 514 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\pb_telemetry\\telemetry\\network_latency.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    f48_.MergeFrom(from.f48_);
    if (from._has_bits_[0 / 32] & (0xffu << (0 % 32)))
    {
        if (from.has_f38())
        {
            set_f38(from.f38_);
        }
        if (from.has_f40())
        {
            set_f40(from.f40_);
        }
    }
    sub_000000014005F130((String_140035890*)&_unknown_fields_, (const char*)from._unknown_fields_[0], (__int64)from._unknown_fields_[1]);
}
