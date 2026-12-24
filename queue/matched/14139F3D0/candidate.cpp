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

struct ProtoString_Typed
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    void Append(const ProtoString_Typed& from)
    {
        ((String_1400357E0*)this)->append((const char*)from.pData, from.nSize);
    }
};

struct Array_1409EF5D0;
struct Message_000000014139E5A0;
struct Message_1412D3D70;
struct RepeatedPtrField_1412D3D70;
struct Array_1409EF5D0
{
    void Reserve(int nMinimum);   // 0x00000001409EF5D0
};
struct Message_000000014139E5A0
{
    void MergeFrom(const Message_000000014139E5A0& from);   // 0x000000014139E5A0
};
Message_1412D3D70* sub_00000001412D3D70(RepeatedPtrField_1412D3D70* pField);   // 0x00000001412D3D70

// google::protobuf::RepeatedPtrField<T> (2.6).
struct RepeatedField_14139F3D0_58
{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    static Message_000000014139E5A0* cast(void* element) { return reinterpret_cast<Message_000000014139E5A0*>(element); }
    static void Merge(const Message_000000014139E5A0& from, Message_000000014139E5A0* to) { to->MergeFrom(from); }
    const Message_000000014139E5A0& Get(int index) const { return *cast(elements_[index]); }
    Message_000000014139E5A0* Add() { return reinterpret_cast<Message_000000014139E5A0*>(sub_00000001412D3D70(reinterpret_cast<RepeatedPtrField_1412D3D70*>(this))); }
    void Reserve(int new_size) { reinterpret_cast<Array_1409EF5D0*>(this)->Reserve(new_size); }

    void MergeFrom(const RepeatedField_14139F3D0_58& other) { MergeFromBase(other); }

    void MergeFromBase(const RepeatedField_14139F3D0_58& other)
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

struct Message_000000014139F3D0
{
    unsigned char head[8];                      // 0x00
    ProtoString_Typed field_8;                  // 0x08
    unsigned int has_bits[1];                      // 0x30
    unsigned char pad_34[0x4];
    unsigned int f_38;                          // 0x38
    unsigned int f_3C;                          // 0x3C
    unsigned char f_40;                         // 0x40
    unsigned char pad_41[0x3];
    unsigned int f_44;                          // 0x44
    unsigned int f_48;                          // 0x48
    unsigned int f_4C;                          // 0x4C
    ProtoString_14132B2C0* f_50;                // 0x50
    RepeatedField_14139F3D0_58 f_58;            // 0x58

    bool has_50() const { return (has_bits[0] & 0x40u) != 0; }
    bool has_4C() const { return (has_bits[0] & 0x20u) != 0; }
    bool has_48() const { return (has_bits[0] & 0x10u) != 0; }
    bool has_44() const { return (has_bits[0] & 0x8u) != 0; }
    bool has_40() const { return (has_bits[0] & 0x4u) != 0; }
    bool has_3C() const { return (has_bits[0] & 0x2u) != 0; }
    bool has_38() const { return (has_bits[0] & 0x1u) != 0; }
    void set_38(unsigned int value) { has_bits[0] |= 0x1u; f_38 = value; }
    void set_3C(unsigned int value) { has_bits[0] |= 0x2u; f_3C = value; }
    void set_40(unsigned char value) { has_bits[0] |= 0x4u; f_40 = value; }
    void set_44(unsigned int value) { has_bits[0] |= 0x8u; f_44 = value; }
    void set_48(unsigned int value) { has_bits[0] |= 0x10u; f_48 = value; }
    void set_4C(unsigned int value) { has_bits[0] |= 0x20u; f_4C = value; }
    void set_50(ProtoString_14132B2C0* pValue)
    {
        has_bits[0] |= 0x40u;
        if (f_50 == g_0000000141CFBD30)
        {
            f_50 = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
        }
        ProtoString_14132B2C0* pString = f_50;
        if (pString != pValue)
        {
            sub_00000001400648B0(pString, pValue->pData, pValue->nSize);
        }
    }

    void MergeFrom(const Message_000000014139F3D0& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x000000014139F3D0
void Message_000000014139F3D0::MergeFrom(const Message_000000014139F3D0& from)
{
#line 804 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\pb_telemetry\\telemetry\\network_turnrate.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    f_58.MergeFrom(from.f_58);
    if (from.has_bits[0] & 0xFFu)
    {
        if (from.has_38())
        {
            set_38(from.f_38);
        }
        if (from.has_3C())
        {
            set_3C(from.f_3C);
        }
        if (from.has_40())
        {
            set_40(from.f_40);
        }
        if (from.has_44())
        {
            set_44(from.f_44);
        }
        if (from.has_48())
        {
            set_48(from.f_48);
        }
        if (from.has_4C())
        {
            set_4C(from.f_4C);
        }
        if (from.has_50())
        {
            set_50(from.f_50);
        }
    }
    field_8.Append(from.field_8);
}
