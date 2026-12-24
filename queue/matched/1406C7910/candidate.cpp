// iblis: std:c++17

// non-original: an argument that goes through a small class with a copy constructor of its own. The call's order of work follows from it.
template<class T> struct ArgClass_1406C7910
{
    T value;
    __forceinline ArgClass_1406C7910(const ArgClass_1406C7910& tOther) : value(tOther.value) {}
};
template<class T> __forceinline T CopyArg_1406C7910(const T& value) { return ArgClass_1406C7910<T>((const ArgClass_1406C7910<T>&)value).value; }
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

struct Msg_00000001406C3720;
struct RepeatedPtrField_140131720;
struct Message_1406A8DE0;
struct Owner_1406A8DE0;
struct sub_00000001406CF9D0_Msg;
struct Owner_14011B910;
struct Msg_00000001406C3720;
struct Message_1406C66E0;
struct Array_1409EF5D0
{
    void Reserve(int nMinimum);   // 0x00000001409EF5D0
};
struct Message_00000001406C59B0
{
    void MergeFrom(const Message_00000001406C59B0& from);   // 0x00000001406C59B0
};
Msg_00000001406C3720* sub_00000001401E4CB0(Array_1409EF5D0* pool);   // 0x00000001401E4CB0
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
sub_00000001406CF9D0_Msg* sub_00000001406C66E0(Message_1406C66E0* pThis);   // 0x00000001406C66E0
Msg_00000001406C3720* sub_000000014011B910(Owner_14011B910* pThis);   // 0x000000014011B910
void sub_0000000140A030D0(void* pTo, const void* pFrom);   // 0x0000000140A030D0
struct Message_00000001406D9B30
{
    void MergeFrom(const Message_00000001406D9B30& from);   // 0x00000001406D9B30
};
struct Message_00000001406D1130
{
    void MergeFrom(const Message_00000001406D1130& from);   // 0x00000001406D1130
};

// google::protobuf::RepeatedPtrField<T> (2.6).
struct RepeatedPtrField_1406C7910
{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    static Message_00000001406C59B0* cast(void* element) { return reinterpret_cast<Message_00000001406C59B0*>(element); }
    static void Merge(const Message_00000001406C59B0& from, Message_00000001406C59B0* to) { to->MergeFrom(from); }
    const Message_00000001406C59B0& Get(int index) const { return *cast(elements_[index]); }
    Message_00000001406C59B0* Add() { return reinterpret_cast<Message_00000001406C59B0*>(sub_00000001401E4CB0((Array_1409EF5D0*)(reinterpret_cast<RepeatedPtrField_140131720*>(this)))); }
    void Reserve(int new_size) { reinterpret_cast<Array_1409EF5D0*>(this)->Reserve(new_size); }

    void MergeFrom(const RepeatedPtrField_1406C7910& other) { MergeFromBase(other); }

    void MergeFromBase(const RepeatedPtrField_1406C7910& other)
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

struct Message_1406C7910
{
    const void* pVtbl;                          // 0x00
    void* _unknown_fields_[1];                  // 0x08
    unsigned int _has_bits_[1];                 // 0x10
    int _cached_size_;                          // 0x14
    Message_00000001406D9B30* field_18_;        // 0x18
    Message_00000001406D1130* field_20_;        // 0x20
    RepeatedPtrField_1406C7910 field_28_;       // 0x28
    Message_00000001406C59B0* field_40_;        // 0x40

    static Message_1406C7910* default_instance_;   // 0x0000000141CEDBC8
    bool has_field_18() const { return (_has_bits_[0] & 0x1u) != 0; }
    const Message_00000001406D9B30& field_18() const { return field_18_ ? *field_18_ : *default_instance_->field_18_; }
    Message_00000001406D9B30* mutable_field_18() { return reinterpret_cast<Message_00000001406D9B30*>(sub_00000001406A8DE0(reinterpret_cast<Owner_1406A8DE0*>(this))); }
    bool has_field_20() const { return (_has_bits_[0] & 0x2u) != 0; }
    const Message_00000001406D1130& field_20() const { return field_20_ ? *field_20_ : *default_instance_->field_20_; }
    Message_00000001406D1130* mutable_field_20() { return reinterpret_cast<Message_00000001406D1130*>(sub_00000001406C66E0(reinterpret_cast<Message_1406C66E0*>(this))); }
    bool has_field_40() const { return (_has_bits_[0] & 0x8u) != 0; }
    const Message_00000001406C59B0& field_40() const { return field_40_ ? *field_40_ : *default_instance_->field_40_; }
    Message_00000001406C59B0* mutable_field_40() { return reinterpret_cast<Message_00000001406C59B0*>(sub_000000014011B910(reinterpret_cast<Owner_14011B910*>(this))); }
    void MergeFrom(const Message_1406C7910& from);
};

// 0x00000001406C7910
void Message_1406C7910::MergeFrom(const Message_1406C7910& from)
{
#line 431 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\protobuf\\D2Proto\\item_transmogrified.pb.cc"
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
    sub_0000000140A030D0(CopyArg_1406C7910(&_unknown_fields_), &from._unknown_fields_);
}
