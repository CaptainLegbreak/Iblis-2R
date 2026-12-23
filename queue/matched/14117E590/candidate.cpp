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
    unsigned long long nCapacity;
    char aInline[0x10];
    ProtoString_1413B9650()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Default_141E0F908
{
    unsigned char pad_0[0x78];
    void* f_78;
    static void* default_instance_;   // 0x0000000141E0F908
};

struct Message_1411708A0;
struct RepeatedPtrField_14118DD10;
struct SubMerge_14117C4D0;
struct SubMessage_1411708A0;
struct RepeatedPtrField_14118DD10
{
    void MergeFrom(const RepeatedPtrField_14118DD10& other);   // 0x000000014118DD10
};
struct SubMerge_14117C4D0
{
    void MergeFrom(const void* pFrom);   // 0x000000014117C4D0
};
void sub_0000000140A7CDE0(void* pTo, const void* pFrom);   // 0x0000000140A7CDE0
SubMessage_1411708A0* sub_00000001411708A0(Message_1411708A0* pThis);   // 0x00000001411708A0

struct Message_000000014117E590
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits;                      // 0x10
    unsigned char pad_14[0x4];
    unsigned char f_18[0x18];                   // 0x18
    ProtoString_1413B9650* f_30;                // 0x30
    unsigned int f_38;                          // 0x38
    unsigned int f_3C;                          // 0x3C
    ProtoString_1413B9650* f_40;                // 0x40
    ProtoString_1413B9650* f_48;                // 0x48
    unsigned char f_50;                         // 0x50
    unsigned char f_51;                         // 0x51
    unsigned char f_52;                         // 0x52
    unsigned char f_53;                         // 0x53
    unsigned int f_54;                          // 0x54
    ProtoString_1413B9650* f_58;                // 0x58
    unsigned int f_60;                          // 0x60
    unsigned char f_64;                         // 0x64
    unsigned char f_65;                         // 0x65
    unsigned char f_66;                         // 0x66
    unsigned char pad_67[0x1];
    ProtoString_1413B9650* f_68;                // 0x68
    ProtoString_1413B9650* f_70;                // 0x70
    void* f_78;                                 // 0x78

    bool has_78() const { return (has_bits & 0x40000u) != 0; }
    bool has_66() const { return (has_bits & 0x20000u) != 0; }
    bool has_70() const { return (has_bits & 0x10000u) != 0; }
    bool has_68() const { return (has_bits & 0x8000u) != 0; }
    bool has_60() const { return (has_bits & 0x4000u) != 0; }
    bool has_65() const { return (has_bits & 0x2000u) != 0; }
    bool has_64() const { return (has_bits & 0x1000u) != 0; }
    bool has_53() const { return (has_bits & 0x800u) != 0; }
    bool has_58() const { return (has_bits & 0x400u) != 0; }
    bool has_54() const { return (has_bits & 0x200u) != 0; }
    bool has_52() const { return (has_bits & 0x100u) != 0; }
    bool has_51() const { return (has_bits & 0x80u) != 0; }
    bool has_50() const { return (has_bits & 0x40u) != 0; }
    bool has_48() const { return (has_bits & 0x20u) != 0; }
    bool has_40() const { return (has_bits & 0x10u) != 0; }
    bool has_3C() const { return (has_bits & 0x8u) != 0; }
    bool has_30() const { return (has_bits & 0x4u) != 0; }
    bool has_38() const { return (has_bits & 0x2u) != 0; }
    void set_38(unsigned int value) { has_bits |= 0x2u; f_38 = value; }
    void set_30(ProtoString_1413B9650* pValue)
    {
        has_bits |= 0x4u;
        if (f_30 == g_0000000141DEAF58)
        {
            f_30 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_30;
        if (pString != pValue)
        {
            ((String_140035890*)pString)->assign(pValue->pData, pValue->nSize);
        }
    }
    void set_3C(unsigned int value) { has_bits |= 0x8u; f_3C = value; }
    void set_40(ProtoString_1413B9650* pValue)
    {
        has_bits |= 0x10u;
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
    void set_48(ProtoString_1413B9650* pValue)
    {
        has_bits |= 0x20u;
        if (f_48 == g_0000000141DEAF58)
        {
            f_48 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_48;
        if (pString != pValue)
        {
            ((String_140035890*)pString)->assign(pValue->pData, pValue->nSize);
        }
    }
    void set_50(unsigned char value) { has_bits |= 0x40u; f_50 = value; }
    void set_51(unsigned char value) { has_bits |= 0x80u; f_51 = value; }
    void set_52(unsigned char value) { has_bits |= 0x100u; f_52 = value; }
    void set_54(unsigned int value) { has_bits |= 0x200u; f_54 = value; }
    void set_58(ProtoString_1413B9650* pValue)
    {
        has_bits |= 0x400u;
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
    void set_53(unsigned char value) { has_bits |= 0x800u; f_53 = value; }
    void set_64(unsigned char value) { has_bits |= 0x1000u; f_64 = value; }
    void set_65(unsigned char value) { has_bits |= 0x2000u; f_65 = value; }
    void set_60(unsigned int value) { has_bits |= 0x4000u; f_60 = value; }
    void set_68(ProtoString_1413B9650* pValue)
    {
        has_bits |= 0x8000u;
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
    void set_70(ProtoString_1413B9650* pValue)
    {
        has_bits |= 0x10000u;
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
    void set_66(unsigned char value) { has_bits |= 0x20000u; f_66 = value; }
    const void* get_78() const { return f_78 ? f_78 : ((Default_141E0F908*)Default_141E0F908::default_instance_)->f_78; }

    void MergeFrom(const Message_000000014117E590& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x000000014117E590
void Message_000000014117E590::MergeFrom(const Message_000000014117E590& from)
{
#line 6758 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\account_types.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    ((RepeatedPtrField_14118DD10*)&f_18)->MergeFrom(*(const RepeatedPtrField_14118DD10*)&from.f_18);
    if (from.has_bits & 0x1FEu)
    {
        if (from.has_38())
        {
            set_38(from.f_38);
        }
        if (from.has_30())
        {
            set_30(from.f_30);
        }
        if (from.has_3C())
        {
            set_3C(from.f_3C);
        }
        if (from.has_40())
        {
            set_40(from.f_40);
        }
        if (from.has_48())
        {
            set_48(from.f_48);
        }
        if (from.has_50())
        {
            set_50(from.f_50);
        }
        if (from.has_51())
        {
            set_51(from.f_51);
        }
    }
    if (from.has_bits & 0xFF00u)
    {
        if (from.has_52())
        {
            set_52(from.f_52);
        }
        if (from.has_54())
        {
            set_54(from.f_54);
        }
        if (from.has_58())
        {
            set_58(from.f_58);
        }
        if (from.has_53())
        {
            set_53(from.f_53);
        }
        if (from.has_64())
        {
            set_64(from.f_64);
        }
        if (from.has_65())
        {
            set_65(from.f_65);
        }
        if (from.has_60())
        {
            set_60(from.f_60);
        }
        if (from.has_68())
        {
            set_68(from.f_68);
        }
    }
    if (from.has_bits & 0xFF0000u)
    {
        if (from.has_70())
        {
            set_70(from.f_70);
        }
        if (from.has_66())
        {
            set_66(from.f_66);
        }
        if (from.has_78())
        {
            ((SubMerge_14117C4D0*)sub_00000001411708A0((Message_1411708A0*)this))->MergeFrom(from.get_78());
        }
    }
    sub_0000000140A7CDE0(&internal_metadata, &from.internal_metadata);
}
