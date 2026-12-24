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

struct Message_1413914A0;
struct RepeatedPtrField_1413914A0;
struct Array_1409EF5D0
{
    void Reserve(int nMinimum);   // 0x00000001409EF5D0
};
struct Message_00000001413904E0
{
    void MergeFrom(const Message_00000001413904E0& from);   // 0x00000001413904E0
};
struct RepeatedPtrField_1406D71E0
{
    void MergeFrom(const RepeatedPtrField_1406D71E0& other);   // 0x00000001406D71E0
};
Message_1413914A0* sub_00000001413914A0(RepeatedPtrField_1413914A0* pField);   // 0x00000001413914A0

// google::protobuf::RepeatedPtrField<T> (2.6).
struct RepeatedPtrField_1413911B0
{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    static Message_00000001413904E0* cast(void* element) { return reinterpret_cast<Message_00000001413904E0*>(element); }
    static void Merge(const Message_00000001413904E0& from, Message_00000001413904E0* to) { to->MergeFrom(from); }
    const Message_00000001413904E0& Get(int index) const { return *cast(elements_[index]); }
    Message_00000001413904E0* Add() { return reinterpret_cast<Message_00000001413904E0*>(sub_00000001413914A0(reinterpret_cast<RepeatedPtrField_1413914A0*>(this))); }
    void Reserve(int new_size) { reinterpret_cast<Array_1409EF5D0*>(this)->Reserve(new_size); }

    void MergeFrom(const RepeatedPtrField_1413911B0& other)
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

struct Message_1413911B0
{
    const void* pVtbl;                          // 0x00
    void* _unknown_fields_[5];                  // 0x08
    unsigned int _has_bits_[1];                 // 0x30
    int _cached_size_;                          // 0x34
    char f38_[0x18];                            // 0x38
    char f50_[0x18];                            // 0x50
    char f68_[0x18];                            // 0x68
    RepeatedPtrField_1413911B0 f80_;            // 0x80


    void MergeFrom(const Message_1413911B0& from);
};

// 0x00000001413911B0
void Message_1413911B0::MergeFrom(const Message_1413911B0& from)
{
#line 714 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\charlist.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    reinterpret_cast<RepeatedPtrField_1406D71E0*>(&f38_)->MergeFrom(*reinterpret_cast<const RepeatedPtrField_1406D71E0*>(&from.f38_));
    reinterpret_cast<RepeatedPtrField_1406D71E0*>(&f50_)->MergeFrom(*reinterpret_cast<const RepeatedPtrField_1406D71E0*>(&from.f50_));
    reinterpret_cast<RepeatedPtrField_1406D71E0*>(&f68_)->MergeFrom(*reinterpret_cast<const RepeatedPtrField_1406D71E0*>(&from.f68_));
    f80_.MergeFrom(from.f80_);
    ((String_1400357E0*)&_unknown_fields_)->append((const char*)from._unknown_fields_[0], (__int64)from._unknown_fields_[1]);
}
