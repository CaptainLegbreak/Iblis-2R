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
void sub_000000014005F130(void* pOwner, void* pData, __int64 nCount);   // 0x000000014005F130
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
        sub_000000014005F130((void*)&message_, (void*)szText, (__int64)(N - 1));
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
    char suppress = false;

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

struct ProtoString_Typed
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    void Append(const ProtoString_Typed& from)
    {
        sub_000000014005F130(this, from.pData, from.nSize);
    }
};

struct Default_141E106B0
{
    unsigned char pad_0[0x70];
    void* f_70;
    static void* default_instance_;   // 0x0000000141E106B0
};

struct Array_140A692E0;
struct Message_00000001413CA720;
struct Message_00000001413CAE50;
struct Message_00000001413CB5A0;
struct Message_1413C4F50;
struct Message_1413D1D50;
struct Message_1413D1E40;
struct Owner_1413C4F50;
struct RepeatedPtrField_140746EE0;
struct RepeatedPtrField_1413D1D50;
struct RepeatedPtrField_1413D1E40;
struct Array_140A692E0
{
    void Reserve(int nMinimum);   // 0x0000000140A692E0
};
struct Message_00000001413CA720
{
    void MergeFrom(const Message_00000001413CA720& from);   // 0x00000001413CA720
};
struct Message_00000001413CAE50
{
    void MergeFrom(const Message_00000001413CAE50& from);   // 0x00000001413CAE50
};
struct Message_00000001413CB5A0
{
    void MergeFrom(const Message_00000001413CB5A0& from);   // 0x00000001413CB5A0
};
struct RepeatedPtrField_140746EE0
{
    void MergeFrom(const RepeatedPtrField_140746EE0& other);   // 0x0000000140746EE0
};
Message_1413C4F50* sub_00000001413C4F50(Owner_1413C4F50* pThis);   // 0x00000001413C4F50
Message_1413D1D50* sub_00000001413D1D50(RepeatedPtrField_1413D1D50* pField);   // 0x00000001413D1D50
Message_1413D1E40* sub_00000001413D1E40(RepeatedPtrField_1413D1E40* pField);   // 0x00000001413D1E40

// google::protobuf::RepeatedPtrField<T> (2.6), its MergeFrom inlined here.
struct RepeatedField_1413CD0A0_88
{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    const void* Get(int nIndex) const
    {
        GOOGLE_DCHECK_GE(nIndex, 0);
        GOOGLE_DCHECK_LT(nIndex, current_size_);
        return elements_[nIndex];
    }

    static void Merge(const void* from, Message_00000001413CAE50* to) { to->MergeFrom(*static_cast<const Message_00000001413CAE50*>(from)); }
    Message_00000001413CAE50* Add() { return (Message_00000001413CAE50*)sub_00000001413D1D50((RepeatedPtrField_1413D1D50*)this); }

    void MergeFrom(const RepeatedField_1413CD0A0_88& other)
    {
#line 923 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\protobuf_blz\\2.6.0.31\\include\\google\\protobuf\\repeated_field.h"
        GOOGLE_CHECK_NE(&other, this);
        ((Array_140A692E0*)this)->Reserve((int)current_size_ + other.current_size_);
        for (int i = 0; i < other.current_size_; i++)
        {
            Merge(other.Get(i), Add());
        }
    }
};

// google::protobuf::RepeatedPtrField<T> (2.6), its MergeFrom inlined here.
struct RepeatedField_1413CD0A0_A0
{
    void** elements_;               // 0x00
    int current_size_;              // 0x08
    int allocated_size_;            // 0x0C
    int total_size_;                // 0x10

    const void* Get(int nIndex) const
    {
        GOOGLE_DCHECK_GE(nIndex, 0);
        GOOGLE_DCHECK_LT(nIndex, current_size_);
        return elements_[nIndex];
    }

    static void Merge(const void* from, Message_00000001413CB5A0* to) { to->MergeFrom(*static_cast<const Message_00000001413CB5A0*>(from)); }
    Message_00000001413CB5A0* Add() { return (Message_00000001413CB5A0*)sub_00000001413D1E40((RepeatedPtrField_1413D1E40*)this); }

    void MergeFrom(const RepeatedField_1413CD0A0_A0& other)
    {
#line 923 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\protobuf_blz\\2.6.0.31\\include\\google\\protobuf\\repeated_field.h"
        GOOGLE_CHECK_NE(&other, this);
        ((Array_140A692E0*)this)->Reserve((int)current_size_ + other.current_size_);
        for (int i = 0; i < other.current_size_; i++)
        {
            Merge(other.Get(i), Add());
        }
    }
};

struct Message_00000001413CD0A0
{
    unsigned char head[8];                      // 0x00
    ProtoString_Typed field_8;                  // 0x08
    unsigned int has_bits[1];                      // 0x30
    unsigned char pad_34[0x4];
    unsigned char f_38[0x18];                   // 0x38
    ProtoString_1413B9650* f_50;                // 0x50
    unsigned long long f_58;                    // 0x58
    unsigned long long f_60;                    // 0x60
    unsigned int f_68;                          // 0x68
    unsigned int f_6C;                          // 0x6C
    void* f_70;                                 // 0x70
    ProtoString_1413B9650* f_78;                // 0x78
    unsigned int f_80;                          // 0x80
    unsigned int f_84;                          // 0x84
    RepeatedField_1413CD0A0_88 f_88;            // 0x88
    RepeatedField_1413CD0A0_A0 f_A0;            // 0xA0
    ProtoString_1413B9650* f_B8;                // 0xB8
    unsigned int f_C0;                          // 0xC0

    bool has_C0() const { return (has_bits[0] & 0x2000u) != 0; }
    bool has_B8() const { return (has_bits[0] & 0x1000u) != 0; }
    bool has_84() const { return (has_bits[0] & 0x200u) != 0; }
    bool has_80() const { return (has_bits[0] & 0x100u) != 0; }
    bool has_78() const { return (has_bits[0] & 0x80u) != 0; }
    bool has_6C() const { return (has_bits[0] & 0x40u) != 0; }
    bool has_70() const { return (has_bits[0] & 0x20u) != 0; }
    bool has_60() const { return (has_bits[0] & 0x10u) != 0; }
    bool has_58() const { return (has_bits[0] & 0x8u) != 0; }
    bool has_68() const { return (has_bits[0] & 0x4u) != 0; }
    bool has_50() const { return (has_bits[0] & 0x2u) != 0; }
    void set_50(ProtoString_1413B9650* pValue)
    {
        has_bits[0] |= 0x2u;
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
    void set_68(unsigned int value) { has_bits[0] |= 0x4u; f_68 = value; }
    void set_58(unsigned long long value) { has_bits[0] |= 0x8u; f_58 = value; }
    void set_60(unsigned long long value) { has_bits[0] |= 0x10u; f_60 = value; }
    const Message_00000001413CA720& get_70() const { return f_70 ? *(const Message_00000001413CA720*)f_70 : *(const Message_00000001413CA720*)((Default_141E106B0*)Default_141E106B0::default_instance_)->f_70; }
    void set_6C(unsigned int value) { has_bits[0] |= 0x40u; f_6C = value; }
    void set_78(ProtoString_1413B9650* pValue)
    {
        has_bits[0] |= 0x80u;
        if (f_78 == g_0000000141DEAF58)
        {
            f_78 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_78;
        if (pString != pValue)
        {
            sub_0000000140069E00(pString, pValue->pData, pValue->nSize);
        }
    }
    void set_80(unsigned int value) { has_bits[0] |= 0x100u; f_80 = value; }
    void set_84(unsigned int value) { has_bits[0] |= 0x200u; f_84 = value; }
    void set_B8(ProtoString_1413B9650* pValue)
    {
        has_bits[0] |= 0x1000u;
        if (f_B8 == g_0000000141DEAF58)
        {
            f_B8 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_B8;
        if (pString != pValue)
        {
            sub_0000000140069E00(pString, pValue->pData, pValue->nSize);
        }
    }
    void set_C0(unsigned int value) { has_bits[0] |= 0x2000u; f_C0 = value; }

    void MergeFrom(const Message_00000001413CD0A0& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x00000001413CD0A0
void Message_00000001413CD0A0::MergeFrom(const Message_00000001413CD0A0& from)
{
#line 3285 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\d2r_connection.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    ((RepeatedPtrField_140746EE0*)&f_38)->MergeFrom(*(const RepeatedPtrField_140746EE0*)&from.f_38);
    f_88.MergeFrom(from.f_88);
    f_A0.MergeFrom(from.f_A0);
    if (from.has_bits[0] & 0x1FEu)
    {
        if (from.has_50())
        {
            set_50(from.f_50);
        }
        if (from.has_68())
        {
            set_68(from.f_68);
        }
        if (from.has_58())
        {
            set_58(from.f_58);
        }
        if (from.has_60())
        {
            set_60(from.f_60);
        }
        if (from.has_70())
        {
            ((Message_00000001413CA720*)sub_00000001413C4F50((Owner_1413C4F50*)this))->MergeFrom(from.get_70());
        }
        if (from.has_6C())
        {
            set_6C(from.f_6C);
        }
        if (from.has_78())
        {
            set_78(from.f_78);
        }
    }
    if (from.has_bits[0] & 0xFF00u)
    {
        if (from.has_80())
        {
            set_80(from.f_80);
        }
        if (from.has_84())
        {
            set_84(from.f_84);
        }
        if (from.has_B8())
        {
            set_B8(from.f_B8);
        }
        if (from.has_C0())
        {
            set_C0(from.f_C0);
        }
    }
    field_8.Append(from.field_8);
}
