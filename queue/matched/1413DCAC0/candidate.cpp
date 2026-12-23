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
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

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
struct Message_00000001413DBA20;
struct Message_1413E0060;
struct RepeatedPtrField_1413E0060;
struct Array_140A692E0
{
    void Reserve(int nMinimum);   // 0x0000000140A692E0
};
struct Message_00000001413DBA20
{
    void MergeFrom(const Message_00000001413DBA20& from);   // 0x00000001413DBA20
};
Message_1413E0060* sub_00000001413E0060(RepeatedPtrField_1413E0060* pField);   // 0x00000001413E0060

// google::protobuf::RepeatedPtrField<T> (2.6), its MergeFrom inlined here.
struct RepeatedField_1413DCAC0_60
{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    const Message_00000001413DBA20& Get(int nIndex) const { return *static_cast<Message_00000001413DBA20*>(elements_[nIndex]); }

    void MergeFrom(const RepeatedField_1413DCAC0_60& other)
    {
#line 923 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\protobuf_blz\\2.6.0.31\\include\\google\\protobuf\\repeated_field.h"
        GOOGLE_CHECK_NE(&other, this);
        ((Array_140A692E0*)this)->Reserve((int)current_size_ + other.current_size_);
        for (int i = 0; i < other.current_size_; i++)
        {
            ((Message_00000001413DBA20*)sub_00000001413E0060((RepeatedPtrField_1413E0060*)this))->MergeFrom(other.Get(i));
        }
    }
};

struct Message_00000001413DCAC0
{
    unsigned char head[8];                      // 0x00
    ProtoString_Typed field_8;                  // 0x08
    unsigned int has_bits[1];                      // 0x30
    unsigned char pad_34[0x4];
    ProtoString_1413B9650* f_38;                // 0x38
    ProtoString_1413B9650* f_40;                // 0x40
    unsigned int f_48;                          // 0x48
    unsigned int f_4C;                          // 0x4C
    ProtoString_1413B9650* f_50;                // 0x50
    unsigned int f_58;                          // 0x58
    unsigned int f_5C;                          // 0x5C
    RepeatedField_1413DCAC0_60 f_60;            // 0x60
    unsigned int f_78;                          // 0x78

    bool has_78() const { return (has_bits[0] & 0x80u) != 0; }
    bool has_5C() const { return (has_bits[0] & 0x40u) != 0; }
    bool has_58() const { return (has_bits[0] & 0x20u) != 0; }
    bool has_50() const { return (has_bits[0] & 0x10u) != 0; }
    bool has_4C() const { return (has_bits[0] & 0x8u) != 0; }
    bool has_48() const { return (has_bits[0] & 0x4u) != 0; }
    bool has_40() const { return (has_bits[0] & 0x2u) != 0; }
    bool has_38() const { return (has_bits[0] & 0x1u) != 0; }
    void set_38(ProtoString_1413B9650* pValue)
    {
        has_bits[0] |= 0x1u;
        if (f_38 == g_0000000141DEAF58)
        {
            f_38 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_38;
        if (pString != pValue)
        {
            sub_0000000140069E00(pString, pValue->pData, pValue->nSize);
        }
    }
    void set_40(ProtoString_1413B9650* pValue)
    {
        has_bits[0] |= 0x2u;
        if (f_40 == g_0000000141DEAF58)
        {
            f_40 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_40;
        if (pString != pValue)
        {
            sub_0000000140069E00(pString, pValue->pData, pValue->nSize);
        }
    }
    void set_48(unsigned int value) { has_bits[0] |= 0x4u; f_48 = value; }
    void set_4C(unsigned int value) { has_bits[0] |= 0x8u; f_4C = value; }
    void set_50(ProtoString_1413B9650* pValue)
    {
        has_bits[0] |= 0x10u;
        if (f_50 == g_0000000141DEAF58)
        {
            f_50 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_50;
        if (pString != pValue)
        {
            sub_0000000140069E00(pString, pValue->pData, pValue->nSize);
        }
    }
    void set_58(unsigned int value) { has_bits[0] |= 0x20u; f_58 = value; }
    void set_5C(unsigned int value) { has_bits[0] |= 0x40u; f_5C = value; }
    void set_78(unsigned int value) { has_bits[0] |= 0x80u; f_78 = value; }

    void MergeFrom(const Message_00000001413DCAC0& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x00000001413DCAC0
void Message_00000001413DCAC0::MergeFrom(const Message_00000001413DCAC0& from)
{
#line 4972 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\game_management.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    f_60.MergeFrom(from.f_60);
    if (from.has_bits[0] & 0xFFu)
    {
        if (from.has_38())
        {
            set_38(from.f_38);
        }
        if (from.has_40())
        {
            set_40(from.f_40);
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
        if (from.has_58())
        {
            set_58(from.f_58);
        }
        if (from.has_5C())
        {
            set_5C(from.f_5C);
        }
        if (from.has_78())
        {
            set_78(from.f_78);
        }
    }
    field_8.Append(from.field_8);
}
