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
void sub_000000014005EEE0(void* pOwner, void* pData, __int64 nCount);   // 0x000000014005EEE0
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
        sub_000000014005EEE0((void*)&message_, (void*)szText, (__int64)(N - 1));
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
// Off in this build, but the compiler still counts their log messages.
#define GOOGLE_DCHECK_GE(A, B) while (false) GOOGLE_CHECK((A) >= (B))
#define GOOGLE_DCHECK_LT(A, B) while (false) GOOGLE_CHECK((A) < (B))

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

struct Array_1409EF5D0;
struct Message_00000001411E6900;
struct Message_00000001411E7E10;
struct Message_00000001411E88E0;
struct Message_140131720;
struct Message_14110D310;
struct Message_1411EB960;
struct RepeatedPtrField_140131720;
struct RepeatedPtrField_1406D71E0;
struct RepeatedPtrField_14110D310;
struct RepeatedPtrField_1411EB960;
struct Array_1409EF5D0
{
    void Reserve(int nMinimum);   // 0x00000001409EF5D0
};
struct Message_00000001411E6900
{
    void MergeFrom(const Message_00000001411E6900& from);   // 0x00000001411E6900
};
struct Message_00000001411E7E10
{
    void MergeFrom(const Message_00000001411E7E10& from);   // 0x00000001411E7E10
};
struct Message_00000001411E88E0
{
    void MergeFrom(const Message_00000001411E88E0& from);   // 0x00000001411E88E0
};
struct RepeatedPtrField_1406D71E0
{
    void MergeFrom(const RepeatedPtrField_1406D71E0& other);   // 0x00000001406D71E0
};
void sub_0000000140A030D0(void* pTo, const void* pFrom);   // 0x0000000140A030D0
void sub_00000001410E0850(void* pTo, const void* pFrom);   // 0x00000001410E0850
Message_1411EB960* sub_00000001411EB960(RepeatedPtrField_1411EB960* pField);   // 0x00000001411EB960
Message_14110D310* sub_00000001411EBA10(RepeatedPtrField_14110D310* pField);   // 0x00000001411EBA10
Message_140131720* sub_00000001411EBAC0(RepeatedPtrField_140131720* pField);   // 0x00000001411EBAC0

// google::protobuf::RepeatedPtrField<T> (2.6), its MergeFrom inlined here.
struct RepeatedField_1411EAE30_30
{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    const Message_00000001411E7E10& Get(int nIndex) const
    {
        GOOGLE_DCHECK_GE(nIndex, 0);
        GOOGLE_DCHECK_LT(nIndex, current_size_);
        return *static_cast<Message_00000001411E7E10*>(elements_[nIndex]);
    }

    static void Merge(const Message_00000001411E7E10& from, Message_00000001411E7E10* to) { to->MergeFrom(from); }
    Message_00000001411E7E10* Add() { return (Message_00000001411E7E10*)sub_00000001411EB960((RepeatedPtrField_1411EB960*)this); }

    void MergeFrom(const RepeatedField_1411EAE30_30& other)
    {
#line 923 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\protobuf_blz\\2.6.0.31\\include\\google\\protobuf\\repeated_field.h"
        GOOGLE_CHECK_NE(&other, this);
        ((Array_1409EF5D0*)this)->Reserve((int)current_size_ + other.current_size_);
        for (int i = 0; i < other.current_size_; i++)
        {
            Merge(other.Get(i), Add());
        }
    }
};

// google::protobuf::RepeatedPtrField<T> (2.6), its MergeFrom inlined here.
struct RepeatedField_1411EAE30_58
{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    const Message_00000001411E6900& Get(int nIndex) const
    {
        GOOGLE_DCHECK_LT(nIndex, current_size_);
        GOOGLE_DCHECK_GE(nIndex, 0);
        return *static_cast<Message_00000001411E6900*>(elements_[nIndex]);
    }

    static void Merge(const Message_00000001411E6900& from, Message_00000001411E6900* to) { to->MergeFrom(from); }
    Message_00000001411E6900* Add() { return (Message_00000001411E6900*)sub_00000001411EBA10((RepeatedPtrField_14110D310*)this); }

    void MergeFrom(const RepeatedField_1411EAE30_58& other)
    {
#line 923 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\protobuf_blz\\2.6.0.31\\include\\google\\protobuf\\repeated_field.h"
        GOOGLE_CHECK_NE(&other, this);
        ((Array_1409EF5D0*)this)->Reserve((int)current_size_ + other.current_size_);
        for (int i = 0; i < other.current_size_; i++)
        {
            auto t609_17 = Add();
Merge(other.Get(i), t609_17);
        }
    }
};

// google::protobuf::RepeatedPtrField<T> (2.6), its MergeFrom inlined here.
struct RepeatedField_1411EAE30_78
{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    const Message_00000001411E88E0& Get(int nIndex) const
    {
        GOOGLE_DCHECK_GE(nIndex, 0);
        GOOGLE_DCHECK_LT(nIndex, current_size_);
        return *static_cast<Message_00000001411E88E0*>(elements_[nIndex]);
    }

    static void Merge(const Message_00000001411E88E0& from, Message_00000001411E88E0* to) { to->MergeFrom(from); }
    Message_00000001411E88E0* Add() { return (Message_00000001411E88E0*)sub_00000001411EBAC0((RepeatedPtrField_140131720*)this); }

    void MergeFrom(const RepeatedField_1411EAE30_78& other)
    {
#line 923 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\protobuf_blz\\2.6.0.31\\include\\google\\protobuf\\repeated_field.h"
        GOOGLE_CHECK_NE(&other, this);
        ((Array_1409EF5D0*)this)->Reserve((int)current_size_ + other.current_size_);
        for (int i = 0; i < other.current_size_; i++)
        {
            Merge(other.Get(i), Add());
        }
    }
};

struct Message_00000001411EAE30
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits[1];                      // 0x10
    unsigned char pad_14[0x4];
    unsigned int f_18;                          // 0x18
    unsigned int f_1C;                          // 0x1C
    unsigned long long f_20;                    // 0x20
    unsigned int f_28;                          // 0x28
    unsigned int f_2C;                          // 0x2C
    RepeatedField_1411EAE30_30 f_30;            // 0x30
    unsigned int f_48;                          // 0x48
    unsigned char f_4C;                         // 0x4C
    unsigned char pad_4D[0x3];
    unsigned long long f_50;                    // 0x50
    RepeatedField_1411EAE30_58 f_58;            // 0x58
    void* f_70;                                 // 0x70
    RepeatedField_1411EAE30_78 f_78;            // 0x78
    unsigned char f_90[0x18];                   // 0x90
    unsigned int f_A8;                          // 0xA8
    unsigned int f_AC;                          // 0xAC
    ProtoString_14132B2C0* f_B0;                // 0xB0
    ProtoString_14132B2C0* f_B8;                // 0xB8
    ProtoString_14132B2C0* f_C0;                // 0xC0
    unsigned int f_C8;                          // 0xC8

    bool has_C0() const { return (has_bits[0] & 0x40000u) != 0; }
    bool has_C8() const { return (has_bits[0] & 0x20000u) != 0; }
    bool has_AC() const { return (has_bits[0] & 0x10000u) != 0; }
    bool has_B8() const { return (has_bits[0] & 0x8000u) != 0; }
    bool has_B0() const { return (has_bits[0] & 0x4000u) != 0; }
    bool has_70() const { return (has_bits[0] & 0x800u) != 0; }
    bool has_A8() const { return (has_bits[0] & 0x400u) != 0; }
    bool has_4C() const { return (has_bits[0] & 0x100u) != 0; }
    bool has_50() const { return (has_bits[0] & 0x80u) != 0; }
    bool has_48() const { return (has_bits[0] & 0x20u) != 0; }
    bool has_2C() const { return (has_bits[0] & 0x10u) != 0; }
    bool has_20() const { return (has_bits[0] & 0x8u) != 0; }
    bool has_28() const { return (has_bits[0] & 0x4u) != 0; }
    bool has_1C() const { return (has_bits[0] & 0x2u) != 0; }
    bool has_18() const { return (has_bits[0] & 0x1u) != 0; }
    void set_18(unsigned int value) { has_bits[0] |= 0x1u; f_18 = value; }
    void set_1C(unsigned int value) { has_bits[0] |= 0x2u; f_1C = value; }
    void set_28(unsigned int value) { has_bits[0] |= 0x4u; f_28 = value; }
    void set_20(unsigned long long value) { has_bits[0] |= 0x8u; f_20 = value; }
    void set_2C(unsigned int value) { has_bits[0] |= 0x10u; f_2C = value; }
    void set_48(unsigned int value) { has_bits[0] |= 0x20u; f_48 = value; }
    void set_50(unsigned long long value) { has_bits[0] |= 0x80u; f_50 = value; }
    void set_4C(unsigned char value) { has_bits[0] |= 0x100u; f_4C = value; }
    void set_A8(unsigned int value) { has_bits[0] |= 0x400u; f_A8 = value; }
    void set_B0(ProtoString_14132B2C0* pValue)
    {
        has_bits[0] |= 0x4000u;
        if (f_B0 == g_0000000141CFBD30)
        {
            f_B0 = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
        }
        ProtoString_14132B2C0* pString = f_B0;
        if (pString != pValue)
        {
            sub_00000001400648B0(pString, pValue->pData, pValue->nSize);
        }
    }
    void set_B8(ProtoString_14132B2C0* pValue)
    {
        has_bits[0] |= 0x8000u;
        if (f_B8 == g_0000000141CFBD30)
        {
            f_B8 = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
        }
        ProtoString_14132B2C0* pString = f_B8;
        if (pString != pValue)
        {
            sub_00000001400648B0(pString, pValue->pData, pValue->nSize);
        }
    }
    void set_AC(unsigned int value) { has_bits[0] |= 0x10000u; f_AC = value; }
    void set_C8(unsigned int value) { has_bits[0] |= 0x20000u; f_C8 = value; }
    void set_C0(ProtoString_14132B2C0* pValue)
    {
        has_bits[0] |= 0x40000u;
        if (f_C0 == g_0000000141CFBD30)
        {
            f_C0 = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
        }
        ProtoString_14132B2C0* pString = f_C0;
        if (pString != pValue)
        {
            sub_00000001400648B0(pString, pValue->pData, pValue->nSize);
        }
    }

    void MergeFrom(const Message_00000001411EAE30& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x00000001411EAE30
void Message_00000001411EAE30::MergeFrom(const Message_00000001411EAE30& from)
{
#line 3056 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\rpc_types.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    f_30.MergeFrom(from.f_30);
    f_58.MergeFrom(from.f_58);
    f_78.MergeFrom(from.f_78);
    ((RepeatedPtrField_1406D71E0*)&f_90)->MergeFrom(*(const RepeatedPtrField_1406D71E0*)&from.f_90);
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
        if (from.has_28())
        {
            set_28(from.f_28);
        }
        if (from.has_20())
        {
            set_20(from.f_20);
        }
        if (from.has_2C())
        {
            set_2C(from.f_2C);
        }
        if (from.has_48())
        {
            set_48(from.f_48);
        }
        if (from.has_50())
        {
            set_50(from.f_50);
        }
    }
    if (from.has_bits[0] & 0xFF00u)
    {
        if (from.has_4C())
        {
            set_4C(from.f_4C);
        }
        if (from.has_A8())
        {
            set_A8(from.f_A8);
        }
        if (from.has_70())
        {
            sub_00000001410E0850(this, from.f_70);
        }
        if (from.has_B0())
        {
            set_B0(from.f_B0);
        }
        if (from.has_B8())
        {
            set_B8(from.f_B8);
        }
    }
    if (from.has_bits[0] & 0xFF0000u)
    {
        if (from.has_AC())
        {
            set_AC(from.f_AC);
        }
        if (from.has_C8())
        {
            set_C8(from.f_C8);
        }
        if (from.has_C0())
        {
            set_C0(from.f_C0);
        }
    }
    sub_0000000140A030D0(&internal_metadata, &from.internal_metadata);
}
