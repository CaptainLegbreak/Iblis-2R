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

struct Default_141E112F8
{
    unsigned char pad_0[0x38];
    void* f_38;
    unsigned char pad_40[0x10];
    void* f_50;
    void* f_58;
    unsigned char pad_60[0x20];
    void* f_80;
    void* f_88;
    void* f_90;
    void* f_98;
    static void* default_instance_;   // 0x0000000141E112F8
};

struct Message_0000000141515670;
struct Message_00000001415163C0;
struct Message_14133AE90;
struct Message_14133AF00;
struct Message_1414EDFE0;
struct Message_141511400;
struct Object_141515C00;
struct Object_141518620;
struct Object_141519A40;
struct Owner_1414EE090;
struct Owner_141511470;
struct Owner_1415114F0;
struct Owner_141511570;
struct SubMerge_141512F90;
struct SubMerge_1415151C0;
struct SubMerge_141519190;
struct SubMerge_141519AB0;
struct SubMessage_141511400;
struct Message_0000000141515670
{
    void MergeFrom(const Message_0000000141515670& from);   // 0x0000000141515670
};
struct Message_00000001415163C0
{
    void MergeFrom(const Message_00000001415163C0& from);   // 0x00000001415163C0
};
struct SubMerge_141512F90
{
    void MergeFrom(const void* pFrom);   // 0x0000000141512F90
    // iblis: differs called here on the sub-message; the established declaration only takes its address
};
struct SubMerge_1415151C0
{
    void MergeFrom(const void* pFrom);   // 0x00000001415151C0
    // iblis: differs called here on the sub-message; the established declaration only takes its address
};
struct SubMerge_141519190
{
    void MergeFrom(const void* pFrom);   // 0x0000000141519190
    // iblis: differs called here on the sub-message; the established declaration only takes its address
};
struct SubMerge_141519AB0
{
    void MergeFrom(const void* pFrom);   // 0x0000000141519AB0
    // iblis: differs called here on the sub-message; the established declaration only takes its address
};
void* sub_000000014133AE90(Message_14133AE90* pThis);   // 0x000000014133AE90
void* sub_000000014133AF00(Message_14133AF00* pThis);   // 0x000000014133AF00
void sub_00000001414EDFE0(Message_1414EDFE0* pThis, const ProtoString_1413B9650* pValue);   // 0x00000001414EDFE0
Object_141518620* sub_00000001414EE090(Owner_1414EE090* pOwner);   // 0x00000001414EE090
SubMessage_141511400* sub_0000000141511400(Message_141511400* pThis);   // 0x0000000141511400
Object_141515C00* sub_0000000141511470(Owner_141511470* pOwner);   // 0x0000000141511470
Object_141515C00* sub_00000001415114F0(Owner_1415114F0* pOwner);   // 0x00000001415114F0
Object_141519A40* sub_0000000141511570(Owner_141511570* pOwner);   // 0x0000000141511570

struct Message_00000001415180E0
{
    unsigned char head[8];                      // 0x00
    ProtoString_Typed field_8;                  // 0x08
    unsigned int has_bits;                      // 0x30
    unsigned char pad_34[0x4];
    void* f_38;                                 // 0x38
    unsigned long long f_40;                    // 0x40
    unsigned long long f_48;                    // 0x48
    void* f_50;                                 // 0x50
    void* f_58;                                 // 0x58
    ProtoString_1413B9650* f_60;                // 0x60
    unsigned long long f_68;                    // 0x68
    unsigned long long f_70;                    // 0x70
    void* f_78;                                 // 0x78
    void* f_80;                                 // 0x80
    void* f_88;                                 // 0x88
    void* f_90;                                 // 0x90
    void* f_98;                                 // 0x98
    unsigned int f_A0;                          // 0xA0

    bool has_98() const { return (has_bits & 0x2000u) != 0; }
    bool has_90() const { return (has_bits & 0x1000u) != 0; }
    bool has_88() const { return (has_bits & 0x800u) != 0; }
    bool has_80() const { return (has_bits & 0x400u) != 0; }
    bool has_78() const { return (has_bits & 0x200u) != 0; }
    bool has_70() const { return (has_bits & 0x100u) != 0; }
    bool has_68() const { return (has_bits & 0x80u) != 0; }
    bool has_A0() const { return (has_bits & 0x40u) != 0; }
    bool has_60() const { return (has_bits & 0x20u) != 0; }
    bool has_58() const { return (has_bits & 0x10u) != 0; }
    bool has_50() const { return (has_bits & 0x8u) != 0; }
    bool has_48() const { return (has_bits & 0x4u) != 0; }
    bool has_40() const { return (has_bits & 0x2u) != 0; }
    bool has_38() const { return (has_bits & 0x1u) != 0; }
    const void* get_38() const { return f_38 ? f_38 : ((Default_141E112F8*)Default_141E112F8::default_instance_)->f_38; }
    void set_40(unsigned long long value) { has_bits |= 0x2u; f_40 = value; }
    void set_48(unsigned long long value) { has_bits |= 0x4u; f_48 = value; }
    const void* get_50() const { return f_50 ? f_50 : ((Default_141E112F8*)Default_141E112F8::default_instance_)->f_50; }
    const Message_0000000141515670& get_58() const { return f_58 ? *(const Message_0000000141515670*)f_58 : *(const Message_0000000141515670*)((Default_141E112F8*)Default_141E112F8::default_instance_)->f_58; }
    void set_60(ProtoString_1413B9650* pValue)
    {
        has_bits |= 0x20u;
        if (f_60 == g_0000000141DEAF58)
        {
            f_60 = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        }
        ProtoString_1413B9650* pString = f_60;
        if (pString != pValue)
        {
            sub_0000000140069E00(pString, pValue->pData, pValue->nSize);
        }
    }
    void set_A0(unsigned int value) { has_bits |= 0x40u; f_A0 = value; }
    void set_68(unsigned long long value) { has_bits |= 0x80u; f_68 = value; }
    void set_70(unsigned long long value) { has_bits |= 0x100u; f_70 = value; }
    const Message_00000001415163C0& get_80() const { return f_80 ? *(const Message_00000001415163C0*)f_80 : *(const Message_00000001415163C0*)((Default_141E112F8*)Default_141E112F8::default_instance_)->f_80; }
    const Message_00000001415163C0& get_88() const { return f_88 ? *(const Message_00000001415163C0*)f_88 : *(const Message_00000001415163C0*)((Default_141E112F8*)Default_141E112F8::default_instance_)->f_88; }
    const void* get_90() const { return f_90 ? f_90 : ((Default_141E112F8*)Default_141E112F8::default_instance_)->f_90; }
    const void* get_98() const { return f_98 ? f_98 : ((Default_141E112F8*)Default_141E112F8::default_instance_)->f_98; }

    void MergeFrom(const Message_00000001415180E0& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x00000001415180E0
void Message_00000001415180E0::MergeFrom(const Message_00000001415180E0& from)
{
#line 2717 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\telemetry-standard-messages-blizzard\\1.0.1\\src\\telemetry_context.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits & 0xFFu)
    {
        if (from.has_38())
        {
            ((SubMerge_1415151C0*)sub_000000014133AE90((Message_14133AE90*)this))->MergeFrom(from.get_38());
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
            ((SubMerge_141512F90*)sub_000000014133AF00((Message_14133AF00*)this))->MergeFrom(from.get_50());
        }
        if (from.has_58())
        {
            ((Message_0000000141515670*)sub_0000000141511400((Message_141511400*)this))->MergeFrom(from.get_58());
        }
        if (from.has_60())
        {
            set_60(from.f_60);
        }
        if (from.has_A0())
        {
            set_A0(from.f_A0);
        }
        if (from.has_68())
        {
            set_68(from.f_68);
        }
    }
    if (from.has_bits & 0xFF00u)
    {
        if (from.has_70())
        {
            set_70(from.f_70);
        }
        if (from.has_78())
        {
            sub_00000001414EDFE0((Message_1414EDFE0*)this, (const ProtoString_1413B9650*)from.f_78);
        }
        if (from.has_80())
        {
            ((Message_00000001415163C0*)sub_0000000141511470((Owner_141511470*)this))->MergeFrom(from.get_80());
        }
        if (from.has_88())
        {
            ((Message_00000001415163C0*)sub_00000001415114F0((Owner_1415114F0*)this))->MergeFrom(from.get_88());
        }
        if (from.has_90())
        {
            ((SubMerge_141519190*)sub_00000001414EE090((Owner_1414EE090*)this))->MergeFrom(from.get_90());
        }
        if (from.has_98())
        {
            ((SubMerge_141519AB0*)sub_0000000141511570((Owner_141511570*)this))->MergeFrom(from.get_98());
        }
    }
    field_8.Append(from.field_8);
}
