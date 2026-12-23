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
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Default_141E104A0
{
    unsigned char pad_0[0x30];
    void* f_30;
    void* f_38;
    unsigned char pad_40[0x8];
    void* f_48;
    static void* default_instance_;   // 0x0000000141E104A0
};

struct Message_1412A7D90;
struct Message_1412A7E50;
struct Message_1412A7F00;
struct Owner_1412A7D90;
struct Owner_1412A7E50;
struct Owner_1412A7F00;
struct SubMerge_1412A92D0;
struct SubMerge_1412A97D0;
struct SubMerge_1412A9CB0;
struct SubMerge_1412A92D0
{
    void MergeFrom(const void* pFrom);   // 0x00000001412A92D0
};
struct SubMerge_1412A97D0
{
    void MergeFrom(const void* pFrom);   // 0x00000001412A97D0
};
struct SubMerge_1412A9CB0
{
    void MergeFrom(const void* pFrom);   // 0x00000001412A9CB0
};
void sub_0000000140A7CDE0(void* pTo, const void* pFrom);   // 0x0000000140A7CDE0
Message_1412A7D90* sub_00000001412A7D90(Owner_1412A7D90* pThis);   // 0x00000001412A7D90
Message_1412A7E50* sub_00000001412A7E50(Owner_1412A7E50* pThis);   // 0x00000001412A7E50
Message_1412A7F00* sub_00000001412A7F00(Owner_1412A7F00* pThis);   // 0x00000001412A7F00

struct Message_00000001412AB3C0
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits;                      // 0x10
    unsigned char pad_14[0x4];
    ProtoString_1413B9650* f_18;                // 0x18
    ProtoString_1413B9650* f_20;                // 0x20
    ProtoString_1413B9650* f_28;                // 0x28
    void* f_30;                                 // 0x30
    void* f_38;                                 // 0x38
    ProtoString_1413B9650* f_40;                // 0x40
    void* f_48;                                 // 0x48

    bool has_48() const { return (has_bits & 0x40u) != 0; }
    bool has_40() const { return (has_bits & 0x20u) != 0; }
    bool has_38() const { return (has_bits & 0x10u) != 0; }
    bool has_30() const { return (has_bits & 0x8u) != 0; }
    bool has_28() const { return (has_bits & 0x4u) != 0; }
    bool has_20() const { return (has_bits & 0x2u) != 0; }
    bool has_18() const { return (has_bits & 0x1u) != 0; }
    void set_18(ProtoString_1413B9650* pValue)
    {
        has_bits |= 0x1u;
        if (f_18 == g_0000000141DEAF58)
        {
            f_18 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_18;
        if (pString != pValue)
        {
            sub_0000000140069E00(pString, pValue->pData, pValue->nSize);
        }
    }
    void set_20(ProtoString_1413B9650* pValue)
    {
        has_bits |= 0x2u;
        if (f_20 == g_0000000141DEAF58)
        {
            f_20 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_20;
        if (pString != pValue)
        {
            sub_0000000140069E00(pString, pValue->pData, pValue->nSize);
        }
    }
    void set_28(ProtoString_1413B9650* pValue)
    {
        has_bits |= 0x4u;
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
    const void* get_30() const { return f_30 ? f_30 : ((Default_141E104A0*)Default_141E104A0::default_instance_)->f_30; }
    const void* get_38() const { return f_38 ? f_38 : ((Default_141E104A0*)Default_141E104A0::default_instance_)->f_38; }
    void set_40(ProtoString_1413B9650* pValue)
    {
        has_bits |= 0x20u;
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
    const void* get_48() const { return f_48 ? f_48 : ((Default_141E104A0*)Default_141E104A0::default_instance_)->f_48; }

    void MergeFrom(const Message_00000001412AB3C0& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x00000001412AB3C0
void Message_00000001412AB3C0::MergeFrom(const Message_00000001412AB3C0& from)
{
#line 1531 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\embed_types.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits & 0xFFu)
    {
        if (from.has_18())
        {
            set_18(from.f_18);
        }
        if (from.has_20())
        {
            set_20(from.f_20);
        }
        if (from.has_28())
        {
            set_28(from.f_28);
        }
        if (from.has_30())
        {
            ((SubMerge_1412A92D0*)sub_00000001412A7D90((Owner_1412A7D90*)this))->MergeFrom(from.get_30());
        }
        if (from.has_38())
        {
            ((SubMerge_1412A97D0*)sub_00000001412A7E50((Owner_1412A7E50*)this))->MergeFrom(from.get_38());
        }
        if (from.has_40())
        {
            set_40(from.f_40);
        }
        if (from.has_48())
        {
            ((SubMerge_1412A9CB0*)sub_00000001412A7F00((Owner_1412A7F00*)this))->MergeFrom(from.get_48());
        }
    }
    sub_0000000140A7CDE0(&internal_metadata, &from.internal_metadata);
}
