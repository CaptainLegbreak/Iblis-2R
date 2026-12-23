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

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bInline : 1;             // set: pData is the local buffer
    char aInline[0x10];
    ProtoString_1413B9650()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 15;
        bInline = 1;
        aInline[0] = 0;
    }
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs the same code serves as a (text, length) assign here, named operator= in the verified tree
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Default_141E0FE40
{
    unsigned char pad_0[0x18];
    void* f_18;
    void* f_20;
    unsigned char pad_28[0x28];
    void* f_50;
    static void* default_instance_;   // 0x0000000141E0FE40
};

struct Array_140A692E0;
struct Child_140C356E0;
struct Message_0000000141175800;
struct Message_00000001412A68A0;
struct Message_00000001412AB3C0;
struct Message_141205A90;
struct Msg_00000001411200A0;
struct Owner_140C356E0;
struct Owner_141202460;
struct RepeatedPtrField_141205A90;
struct Sub_00000001411200A0;
struct Value_141202460;
struct Array_140A692E0
{
    void Reserve(int nMinimum);   // 0x0000000140A692E0
};
struct Message_0000000141175800
{
    void MergeFrom(const Message_0000000141175800& from);   // 0x0000000141175800
};
struct Message_00000001412A68A0
{
    void MergeFrom(const Message_00000001412A68A0& from);   // 0x00000001412A68A0
};
struct Message_00000001412AB3C0
{
    void MergeFrom(const Message_00000001412AB3C0& from);   // 0x00000001412AB3C0
};
struct Owner_140C356E0
{
    Child_140C356E0* GetChild();   // 0x0000000140C356E0
};
void sub_0000000140A7CDE0(void* pTo, const void* pFrom);   // 0x0000000140A7CDE0
Sub_00000001411200A0* sub_00000001411200A0(Msg_00000001411200A0* pThis);   // 0x00000001411200A0
Value_141202460* sub_0000000141202460(Owner_141202460* pThis);   // 0x0000000141202460
Message_141205A90* sub_0000000141205A90(RepeatedPtrField_141205A90* pField);   // 0x0000000141205A90

// google::protobuf::RepeatedPtrField<T> (2.6).
struct RepeatedField_141204150_30
{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    static Message_00000001412AB3C0* cast(void* element) { return reinterpret_cast<Message_00000001412AB3C0*>(element); }
    static void Merge(const Message_00000001412AB3C0& from, Message_00000001412AB3C0* to) { to->MergeFrom(from); }
    const Message_00000001412AB3C0& Get(int index) const { return *cast(elements_[index]); }
    Message_00000001412AB3C0* Add() { return reinterpret_cast<Message_00000001412AB3C0*>(sub_0000000141205A90(reinterpret_cast<RepeatedPtrField_141205A90*>(this))); }
    void Reserve(int new_size) { reinterpret_cast<Array_140A692E0*>(this)->Reserve(new_size); }

    void MergeFrom(const RepeatedField_141204150_30& other) { MergeFromBase(other); }

    void MergeFromBase(const RepeatedField_141204150_30& other)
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

struct Message_0000000141204150
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits[1];                      // 0x10
    unsigned char pad_14[0x4];
    void* f_18;                                 // 0x18
    void* f_20;                                 // 0x20
    ProtoString_1413B9650* f_28;                // 0x28
    RepeatedField_141204150_30 f_30;            // 0x30
    unsigned long long f_48;                    // 0x48
    void* f_50;                                 // 0x50
    unsigned int f_58;                          // 0x58

    bool has_50() const { return (has_bits[0] & 0x40u) != 0; }
    bool has_58() const { return (has_bits[0] & 0x20u) != 0; }
    bool has_48() const { return (has_bits[0] & 0x10u) != 0; }
    bool has_28() const { return (has_bits[0] & 0x4u) != 0; }
    bool has_20() const { return (has_bits[0] & 0x2u) != 0; }
    bool has_18() const { return (has_bits[0] & 0x1u) != 0; }
    const Message_0000000141175800& get_18() const { return f_18 ? *(const Message_0000000141175800*)f_18 : *(const Message_0000000141175800*)((Default_141E0FE40*)Default_141E0FE40::default_instance_)->f_18; }
    const Message_0000000141175800& get_20() const { return f_20 ? *(const Message_0000000141175800*)f_20 : *(const Message_0000000141175800*)((Default_141E0FE40*)Default_141E0FE40::default_instance_)->f_20; }
    void set_28(ProtoString_1413B9650* pValue)
    {
        has_bits[0] |= 0x4u;
        if (f_28 == g_0000000141DEAF58)
        {
            f_28 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_28;
        if (pString != pValue)
        {
            sub_0000000140069E00(pString, pValue->pData, pValue->nSize);
        }
    }
    void set_48(unsigned long long value) { has_bits[0] |= 0x10u; f_48 = value; }
    void set_58(unsigned int value) { has_bits[0] |= 0x20u; f_58 = value; }
    const Message_00000001412A68A0& get_50() const { return f_50 ? *(const Message_00000001412A68A0*)f_50 : *(const Message_00000001412A68A0*)((Default_141E0FE40*)Default_141E0FE40::default_instance_)->f_50; }

    void MergeFrom(const Message_0000000141204150& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x0000000141204150
void Message_0000000141204150::MergeFrom(const Message_0000000141204150& from)
{
#line 607 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\whisper_types.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    f_30.MergeFrom(from.f_30);
    if (from.has_bits[0] & 0xFFu)
    {
        if (from.has_18())
        {
            ((Message_0000000141175800*)((Owner_140C356E0*)this)->GetChild())->MergeFrom(from.get_18());
        }
        if (from.has_20())
        {
            ((Message_0000000141175800*)sub_00000001411200A0((Msg_00000001411200A0*)this))->MergeFrom(from.get_20());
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
            ((Message_00000001412A68A0*)sub_0000000141202460((Owner_141202460*)this))->MergeFrom(from.get_50());
        }
    }
    sub_0000000140A7CDE0(&internal_metadata, &from.internal_metadata);
}
