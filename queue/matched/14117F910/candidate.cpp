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

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct ProtoString_14132B2C0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bInline : 1;             // set: pData is the local buffer
    char aInline[0x10];
    ProtoString_14132B2C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 15;
        bInline = 1;
        aInline[0] = 0;
    }
};
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs the same code serves as a (text, length) assign here, named operator= in the verified tree
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Default_141D20C18
{
    unsigned char pad_0[0x18];
    void* f_18;
    void* f_20;
    unsigned char pad_28[0x28];
    void* f_50;
    static void* default_instance_;   // 0x0000000141D20C18
};

struct Array_1409EF5D0;
struct Child_140BBA6D0;
struct Message_00000001410F1350;
struct Message_0000000141221D50;
struct Message_0000000141226870;
struct Message_141181250;
struct Msg_000000014109B970;
struct Owner_140BBA6D0;
struct Owner_14117DC20;
struct RepeatedPtrField_141181250;
struct Sub_000000014109B970;
struct Value_14117DC20;
struct Array_1409EF5D0
{
    void Reserve(int nMinimum);   // 0x00000001409EF5D0
};
struct Message_00000001410F1350
{
    void MergeFrom(const Message_00000001410F1350& from);   // 0x00000001410F1350
};
struct Message_0000000141221D50
{
    void MergeFrom(const Message_0000000141221D50& from);   // 0x0000000141221D50
};
struct Message_0000000141226870
{
    void MergeFrom(const Message_0000000141226870& from);   // 0x0000000141226870
};
struct Owner_140BBA6D0
{
    Child_140BBA6D0* GetChild();   // 0x0000000140BBA6D0
};
void sub_0000000140A030D0(void* pTo, const void* pFrom);   // 0x0000000140A030D0
Sub_000000014109B970* sub_000000014109B970(Msg_000000014109B970* pThis);   // 0x000000014109B970
Value_14117DC20* sub_000000014117DC20(Owner_14117DC20* pThis);   // 0x000000014117DC20
Message_141181250* sub_0000000141181250(RepeatedPtrField_141181250* pField);   // 0x0000000141181250

// google::protobuf::RepeatedPtrField<T> (2.6).
struct RepeatedField_14117F910_30
{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    static Message_0000000141226870* cast(void* element) { return reinterpret_cast<Message_0000000141226870*>(element); }
    static void Merge(const Message_0000000141226870& from, Message_0000000141226870* to) { to->MergeFrom(from); }
    const Message_0000000141226870& Get(int index) const { return *cast(elements_[index]); }
    Message_0000000141226870* Add() { return reinterpret_cast<Message_0000000141226870*>(sub_0000000141181250(reinterpret_cast<RepeatedPtrField_141181250*>(this))); }
    void Reserve(int new_size) { reinterpret_cast<Array_1409EF5D0*>(this)->Reserve(new_size); }

    void MergeFrom(const RepeatedField_14117F910_30& other) { MergeFromBase(other); }

    void MergeFromBase(const RepeatedField_14117F910_30& other)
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

struct Message_000000014117F910
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits[1];                      // 0x10
    unsigned char pad_14[0x4];
    void* f_18;                                 // 0x18
    void* f_20;                                 // 0x20
    ProtoString_14132B2C0* f_28;                // 0x28
    RepeatedField_14117F910_30 f_30;            // 0x30
    unsigned long long f_48;                    // 0x48
    void* f_50;                                 // 0x50
    unsigned int f_58;                          // 0x58

    bool has_50() const { return (has_bits[0] & 0x40u) != 0; }
    bool has_58() const { return (has_bits[0] & 0x20u) != 0; }
    bool has_48() const { return (has_bits[0] & 0x10u) != 0; }
    bool has_28() const { return (has_bits[0] & 0x4u) != 0; }
    bool has_20() const { return (has_bits[0] & 0x2u) != 0; }
    bool has_18() const { return (has_bits[0] & 0x1u) != 0; }
    const Message_00000001410F1350& get_18() const { return f_18 ? *(const Message_00000001410F1350*)f_18 : *(const Message_00000001410F1350*)((Default_141D20C18*)Default_141D20C18::default_instance_)->f_18; }
    const Message_00000001410F1350& get_20() const { return f_20 ? *(const Message_00000001410F1350*)f_20 : *(const Message_00000001410F1350*)((Default_141D20C18*)Default_141D20C18::default_instance_)->f_20; }
    void set_28(ProtoString_14132B2C0* pValue)
    {
        has_bits[0] |= 0x4u;
        if (f_28 == g_0000000141CFBD30)
        {
            f_28 = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
        }
        ProtoString_14132B2C0* pString = f_28;
        if (pString != pValue)
        {
            sub_00000001400648B0(pString, pValue->pData, pValue->nSize);
        }
    }
    void set_48(unsigned long long value) { has_bits[0] |= 0x10u; f_48 = value; }
    void set_58(unsigned int value) { has_bits[0] |= 0x20u; f_58 = value; }
    const Message_0000000141221D50& get_50() const { return f_50 ? *(const Message_0000000141221D50*)f_50 : *(const Message_0000000141221D50*)((Default_141D20C18*)Default_141D20C18::default_instance_)->f_50; }

    void MergeFrom(const Message_000000014117F910& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x000000014117F910
void Message_000000014117F910::MergeFrom(const Message_000000014117F910& from)
{
#line 607 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\whisper_types.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    f_30.MergeFrom(from.f_30);
    if (from.has_bits[0] & 0xFFu)
    {
        if (from.has_18())
        {
            ((Message_00000001410F1350*)((Owner_140BBA6D0*)this)->GetChild())->MergeFrom(from.get_18());
        }
        if (from.has_20())
        {
            ((Message_00000001410F1350*)sub_000000014109B970((Msg_000000014109B970*)this))->MergeFrom(from.get_20());
        }
        if (from.has_28())
        {
            set_28(from.f_28);
        }
        if (from.has_48())
        {
            set_48(from.f_48);
        }
        if (from.has_58())
        {
            set_58(from.f_58);
        }
        if (from.has_50())
        {
            ((Message_0000000141221D50*)sub_000000014117DC20((Owner_14117DC20*)this))->MergeFrom(from.get_50());
        }
    }
    sub_0000000140A030D0(&internal_metadata, &from.internal_metadata);
}
