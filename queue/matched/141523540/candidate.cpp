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
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
};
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
        ((String_140035890*)((void*)&message_))->append((const char*)((void*)szText), (__int64)(N - 1));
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
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct ProtoString_Typed
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    void Append(const ProtoString_Typed& from)
    {
        ((String_140035890*)this)->append((const char*)from.pData, from.nSize);
    }
};

struct Array_140A692E0;
struct Message_0000000141521D40;
struct Message_141523C30;
struct RepeatedPtrField_141523C30;
struct Array_140A692E0
{
    void Reserve(int nMinimum);   // 0x0000000140A692E0
};
struct Message_0000000141521D40
{
    void MergeFrom(const Message_0000000141521D40& from);   // 0x0000000141521D40
};
Message_141523C30* sub_0000000141523C30(RepeatedPtrField_141523C30* pField);   // 0x0000000141523C30

// google::protobuf::RepeatedPtrField<T> (2.6), its MergeFrom inlined here.
struct RepeatedField_141523540_78
{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    const Message_0000000141521D40& Get(int nIndex) const { return *static_cast<Message_0000000141521D40*>(elements_[nIndex]); }

    void MergeFrom(const RepeatedField_141523540_78& other)
    {
#line 923 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\protobuf_blz\\2.6.0.31\\include\\google\\protobuf\\repeated_field.h"
        GOOGLE_CHECK_NE(&other, this);
        ((Array_140A692E0*)this)->Reserve((int)current_size_ + other.current_size_);
        for (int i = 0; i < other.current_size_; i++)
        {
            ((Message_0000000141521D40*)sub_0000000141523C30((RepeatedPtrField_141523C30*)this))->MergeFrom(other.Get(i));
        }
    }
};

struct Message_0000000141523540
{
    unsigned char head[8];                      // 0x00
    ProtoString_Typed field_8;                  // 0x08
    unsigned int has_bits[1];                      // 0x30
    unsigned char pad_34[0x4];
    ProtoString_1413B9650* f_38;                // 0x38
    ProtoString_1413B9650* f_40;                // 0x40
    unsigned long long f_48;                    // 0x48
    ProtoString_1413B9650* f_50;                // 0x50
    ProtoString_1413B9650* f_58;                // 0x58
    unsigned int f_60;                          // 0x60
    unsigned int f_64;                          // 0x64
    ProtoString_1413B9650* f_68;                // 0x68
    ProtoString_1413B9650* f_70;                // 0x70
    RepeatedField_141523540_78 f_78;            // 0x78
    ProtoString_1413B9650* f_90;                // 0x90

    bool has_90() const { return (has_bits[0] & 0x400u) != 0; }
    bool has_70() const { return (has_bits[0] & 0x100u) != 0; }
    bool has_64() const { return (has_bits[0] & 0x80u) != 0; }
    bool has_68() const { return (has_bits[0] & 0x40u) != 0; }
    bool has_58() const { return (has_bits[0] & 0x20u) != 0; }
    bool has_50() const { return (has_bits[0] & 0x10u) != 0; }
    bool has_60() const { return (has_bits[0] & 0x8u) != 0; }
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
            ((String_140035890*)pString)->assign(pValue->pData, pValue->nSize);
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
            ((String_140035890*)pString)->assign(pValue->pData, pValue->nSize);
        }
    }
    void set_48(unsigned long long value) { has_bits[0] |= 0x4u; f_48 = value; }
    void set_60(unsigned int value) { has_bits[0] |= 0x8u; f_60 = value; }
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
            ((String_140035890*)pString)->assign(pValue->pData, pValue->nSize);
        }
    }
    void set_58(ProtoString_1413B9650* pValue)
    {
        has_bits[0] |= 0x20u;
        if (f_58 == g_0000000141DEAF58)
        {
            f_58 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_58;
        if (pString != pValue)
        {
            ((String_140035890*)pString)->assign(pValue->pData, pValue->nSize);
        }
    }
    void set_68(ProtoString_1413B9650* pValue)
    {
        has_bits[0] |= 0x40u;
        if (f_68 == g_0000000141DEAF58)
        {
            f_68 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_68;
        if (pString != pValue)
        {
            ((String_140035890*)pString)->assign(pValue->pData, pValue->nSize);
        }
    }
    void set_64(unsigned int value) { has_bits[0] |= 0x80u; f_64 = value; }
    void set_70(ProtoString_1413B9650* pValue)
    {
        has_bits[0] |= 0x100u;
        if (f_70 == g_0000000141DEAF58)
        {
            f_70 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_70;
        if (pString != pValue)
        {
            ((String_140035890*)pString)->assign(pValue->pData, pValue->nSize);
        }
    }
    void set_90(ProtoString_1413B9650* pValue)
    {
        has_bits[0] |= 0x400u;
        if (f_90 == g_0000000141DEAF58)
        {
            f_90 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_90;
        if (pString != pValue)
        {
            ((String_140035890*)pString)->assign(pValue->pData, pValue->nSize);
        }
    }

    void MergeFrom(const Message_0000000141523540& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x0000000141523540
void Message_0000000141523540::MergeFrom(const Message_0000000141523540& from)
{
#line 837 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\telemetry-standard-messages-blizzard\\1.0.1\\src\\standard\\attribution\\purchase.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    f_78.MergeFrom(from.f_78);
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
        if (from.has_60())
        {
            set_60(from.f_60);
        }
        if (from.has_50())
        {
            set_50(from.f_50);
        }
        if (from.has_58())
        {
            set_58(from.f_58);
        }
        if (from.has_68())
        {
            set_68(from.f_68);
        }
        if (from.has_64())
        {
            set_64(from.f_64);
        }
    }
    if (from.has_bits[0] & 0xFF00u)
    {
        if (from.has_70())
        {
            set_70(from.f_70);
        }
        if (from.has_90())
        {
            set_90(from.f_90);
        }
    }
    field_8.Append(from.field_8);
}
