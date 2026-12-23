// iblis: std:c++17

// non-original: an argument that goes through a small class with a copy constructor of its own. The call's order of work follows from it.
template<class T> struct ArgClass_140737610
{
    T value;
    __forceinline ArgClass_140737610(const ArgClass_140737610& tOther) : value(tOther.value) {}
};
template<class T> __forceinline T CopyArg_140737610(const T& value) { return ArgClass_140737610<T>((const ArgClass_140737610<T>&)value).value; }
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

struct Msg_0000000140733420;
struct RepeatedPtrField_14015C740;
struct Message_140718AE0;
struct Owner_140718AE0;
struct sub_000000014073F6D0_Object;
struct Owner_140140D30;
struct Msg_0000000140733420;
struct Message_1407363E0;
struct Array_140A692E0
{
    void Reserve(int nMinimum);   // 0x0000000140A692E0
};
struct Message_00000001407356B0
{
    void MergeFrom(const Message_00000001407356B0& from);   // 0x00000001407356B0
};
Msg_0000000140733420* sub_0000000140228CC0(Array_140A692E0* pool);   // 0x0000000140228CC0
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
sub_000000014073F6D0_Object* sub_00000001407363E0(Message_1407363E0* pThis);   // 0x00000001407363E0
Msg_0000000140733420* sub_0000000140140D30(Owner_140140D30* pThis);   // 0x0000000140140D30
void sub_0000000140A7CDE0(void* pTo, const void* pFrom);   // 0x0000000140A7CDE0
struct Message_0000000140749830
{
    void MergeFrom(const Message_0000000140749830& from);   // 0x0000000140749830
};
struct Message_0000000140740E30
{
    void MergeFrom(const Message_0000000140740E30& from);   // 0x0000000140740E30
};

// google::protobuf::RepeatedPtrField<T> (2.6).
struct RepeatedPtrField_140737610
{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    static Message_00000001407356B0* cast(void* element) { return reinterpret_cast<Message_00000001407356B0*>(element); }
    static void Merge(const Message_00000001407356B0& from, Message_00000001407356B0* to) { to->MergeFrom(from); }
    const Message_00000001407356B0& Get(int index) const { return *cast(elements_[index]); }
    Message_00000001407356B0* Add() { return reinterpret_cast<Message_00000001407356B0*>(sub_0000000140228CC0((Array_140A692E0*)(reinterpret_cast<RepeatedPtrField_14015C740*>(this)))); }
    void Reserve(int new_size) { reinterpret_cast<Array_140A692E0*>(this)->Reserve(new_size); }

    void MergeFrom(const RepeatedPtrField_140737610& other) { MergeFromBase(other); }

    void MergeFromBase(const RepeatedPtrField_140737610& other)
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

struct Message_140737610
{
    const void* pVtbl;                          // 0x00
    void* _unknown_fields_[1];                  // 0x08
    unsigned int _has_bits_[1];                 // 0x10
    int _cached_size_;                          // 0x14
    Message_0000000140749830* field_18_;        // 0x18
    Message_0000000140740E30* field_20_;        // 0x20
    RepeatedPtrField_140737610 field_28_;       // 0x28
    Message_00000001407356B0* field_40_;        // 0x40

    static Message_140737610* default_instance_;   // 0x0000000141DDCDD8
    bool has_field_18() const { return (_has_bits_[0] & 0x1u) != 0; }
    const Message_0000000140749830& field_18() const { return field_18_ ? *field_18_ : *default_instance_->field_18_; }
    Message_0000000140749830* mutable_field_18() { return reinterpret_cast<Message_0000000140749830*>(sub_0000000140718AE0(reinterpret_cast<Owner_140718AE0*>(this))); }
    bool has_field_20() const { return (_has_bits_[0] & 0x2u) != 0; }
    const Message_0000000140740E30& field_20() const { return field_20_ ? *field_20_ : *default_instance_->field_20_; }
    Message_0000000140740E30* mutable_field_20() { return reinterpret_cast<Message_0000000140740E30*>(sub_00000001407363E0(reinterpret_cast<Message_1407363E0*>(this))); }
    bool has_field_40() const { return (_has_bits_[0] & 0x8u) != 0; }
    const Message_00000001407356B0& field_40() const { return field_40_ ? *field_40_ : *default_instance_->field_40_; }
    Message_00000001407356B0* mutable_field_40() { return reinterpret_cast<Message_00000001407356B0*>(sub_0000000140140D30(reinterpret_cast<Owner_140140D30*>(this))); }
    void MergeFrom(const Message_140737610& from);
};

// 0x0000000140737610
void Message_140737610::MergeFrom(const Message_140737610& from)
{
#line 431 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\item_transmogrified.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    field_28_.MergeFrom(from.field_28_);
    if (from._has_bits_[0 / 32] & (0xffu << (0 % 32)))
    {
        if (from.has_field_18())
        {
            mutable_field_18()->MergeFrom(from.field_18());
        }
        if (from.has_field_20())
        {
            mutable_field_20()->MergeFrom(from.field_20());
        }
        if (from.has_field_40())
        {
            mutable_field_40()->MergeFrom(from.field_40());
        }
    }
    sub_0000000140A7CDE0(CopyArg_140737610(&_unknown_fields_), &from._unknown_fields_);
}
