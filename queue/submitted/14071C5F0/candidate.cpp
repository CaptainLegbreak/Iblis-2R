// iblis: std:c++17
// Written by contrib/families/protobuf_mergefrom.py from the disassembly.

void sub_0000000140A7CDE0(void* pTo, const void* pFrom);   // 0x0000000140A7CDE0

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

// Written by contrib/families/protobuf_mergefrom_message.py from the disassembly.

struct Child_140719BE0;
struct Message_140719BE0;
struct Message_000000014071AB20;
struct Message_140713480;
struct Owner_140713480;
struct Message_140713540;
struct Owner_140713540;
struct Message_1407135F0;
struct Owner_1407135F0;
struct Sub_1407136B0;
struct Message_1407136B0;
struct Message_0000000140754B00;
struct Object_140713740;
struct Owner_140713740;
struct Message_0000000140755AE0;
struct sub_000000014074A1C0_Msg;
struct Owner_1407137D0;
struct Data_140713840;
struct Owner_140713840;
struct Message_0000000140751AC0;
struct Child_1407138E0;
struct Message_1407138E0;
struct Message_0000000140757BE0;
struct Message_140713970;
struct Owner_140713970;
struct Message_000000014074F2A0;
struct Object_140713BB0;
struct Owner_140713BB0;
struct Message_0000000140752A70;
struct Deletable_000000014071A130;

Child_140719BE0* sub_0000000140719BE0(Message_140719BE0* pThis);   // 0x0000000140719BE0
struct Message_000000014071AB20
{
    void MergeFrom(const Message_000000014071AB20& from);
};
static const char* const s_marker_000000014071AB20 = "Message_000000014071AB20::MergeFrom(";   // 0x000000014071AB20
Message_140713480* sub_0000000140713480(Owner_140713480* pThis);   // 0x0000000140713480
struct SubMerge_140749830
{
    void sub_0000000140749830(const void* pFrom);   // 0x0000000140749830
};
Message_140713540* sub_0000000140713540(Owner_140713540* pThis);   // 0x0000000140713540
struct SubMerge_140750790
{
    void sub_0000000140750790(const void* pFrom);   // 0x0000000140750790
};
Message_1407135F0* sub_00000001407135F0(Owner_1407135F0* pThis);   // 0x00000001407135F0
struct SubMerge_140756C60
{
    void sub_0000000140756C60(const void* pFrom);   // 0x0000000140756C60
};
Sub_1407136B0* sub_00000001407136B0(Message_1407136B0* pThis);   // 0x00000001407136B0
struct Message_0000000140754B00
{
    void MergeFrom(const Message_0000000140754B00& from);
};
static const char* const s_marker_0000000140754B00 = "Message_0000000140754B00::MergeFrom(";   // 0x0000000140754B00
Object_140713740* sub_0000000140713740(Owner_140713740* pOwner);   // 0x0000000140713740
struct Message_0000000140755AE0
{
    void MergeFrom(const Message_0000000140755AE0& from);
};
static const char* const s_marker_0000000140755AE0 = "Message_0000000140755AE0::MergeFrom(";   // 0x0000000140755AE0
sub_000000014074A1C0_Msg* sub_00000001407137D0(Owner_1407137D0* pOwner);   // 0x00000001407137D0
struct SubMerge_14074BC50
{
    void sub_000000014074BC50(const void* pFrom);   // 0x000000014074BC50
};
Data_140713840* sub_0000000140713840(Owner_140713840* pOwner);   // 0x0000000140713840
struct Message_0000000140751AC0
{
    void MergeFrom(const Message_0000000140751AC0& from);
};
static const char* const s_marker_0000000140751AC0 = "Message_0000000140751AC0::MergeFrom(";   // 0x0000000140751AC0
Child_1407138E0* sub_00000001407138E0(Message_1407138E0* pMessage);   // 0x00000001407138E0
struct Message_0000000140757BE0
{
    void MergeFrom(const Message_0000000140757BE0& from);
};
static const char* const s_marker_0000000140757BE0 = "Message_0000000140757BE0::MergeFrom(";   // 0x0000000140757BE0
Message_140713970* sub_0000000140713970(Owner_140713970* pThis);   // 0x0000000140713970
struct SubMerge_14074CC90
{
    void sub_000000014074CC90(const void* pFrom);   // 0x000000014074CC90
};
void* sub_0000000140713A20(void* pThis);   // 0x0000000140713A20
struct Message_000000014074F2A0
{
    void MergeFrom(const Message_000000014074F2A0& from);
};
static const char* const s_marker_000000014074F2A0 = "Message_000000014074F2A0::MergeFrom(";   // 0x000000014074F2A0
void* sub_0000000140713AE0(void* pThis);   // 0x0000000140713AE0
struct SubMerge_140753CD0
{
    void sub_0000000140753CD0(const void* pFrom);   // 0x0000000140753CD0
};
Object_140713BB0* sub_0000000140713BB0(Owner_140713BB0* pOwner);   // 0x0000000140713BB0
struct Message_0000000140752A70
{
    void MergeFrom(const Message_0000000140752A70& from);
};
static const char* const s_marker_0000000140752A70 = "Message_0000000140752A70::MergeFrom(";   // 0x0000000140752A70

extern Deletable_000000014071A130* g_0000000141DDCD38;   // 0x0000000141DDCD38

struct Default_141DDCD38
{
    unsigned char pad_0[24];
    void* f_18;
    void* f_20;
    void* f_28;
    void* f_30;
    void* f_38;
    void* f_40;
    void* f_48;
    void* f_50;
    void* f_58;
    void* f_60;
    void* f_68;
    void* f_70;
    void* f_78;
};

struct Message_000000014071C5F0
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    void* f_18;
    void* f_20;
    void* f_28;
    void* f_30;
    void* f_38;
    void* f_40;
    void* f_48;
    void* f_50;
    void* f_58;
    void* f_60;
    void* f_68;
    void* f_70;
    void* f_78;
    unsigned int f_80;
    unsigned int f_84;
    bool has_18() const { return (has_bits & 1u) != 0; }
    bool has_20() const { return (has_bits & 2u) != 0; }
    bool has_28() const { return (has_bits & 4u) != 0; }
    bool has_30() const { return (has_bits & 8u) != 0; }
    bool has_38() const { return (has_bits & 16u) != 0; }
    bool has_40() const { return (has_bits & 32u) != 0; }
    bool has_48() const { return (has_bits & 64u) != 0; }
    bool has_50() const { return (has_bits & 128u) != 0; }
    bool has_58() const { return (has_bits & 256u) != 0; }
    bool has_60() const { return (has_bits & 512u) != 0; }
    bool has_68() const { return (has_bits & 1024u) != 0; }
    bool has_70() const { return (has_bits & 2048u) != 0; }
    bool has_78() const { return (has_bits & 4096u) != 0; }
    bool has_80() const { return (has_bits & 8192u) != 0; }
    void set_80(unsigned int v) { has_bits |= 8192u; f_80 = v; }
    bool has_84() const { return (has_bits & 16384u) != 0; }
    void set_84(unsigned int v) { has_bits |= 16384u; f_84 = v; }
    void MergeFrom(const Message_000000014071C5F0& from);
};

// 0x000000014071C5F0
void Message_000000014071C5F0::MergeFrom(const Message_000000014071C5F0& from)
{
#line 1176 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\client_game_opened.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits & 0xffu)
    {
        if (from.has_18())
        {
            reinterpret_cast<Message_000000014071AB20*>(sub_0000000140719BE0(reinterpret_cast<Message_140719BE0*>(this)))->MergeFrom(*reinterpret_cast<Message_000000014071AB20*>(from.f_18 ? from.f_18 : reinterpret_cast<Default_141DDCD38*>(g_0000000141DDCD38)->f_18));
        }
        if (from.has_20())
        {
            reinterpret_cast<SubMerge_140749830*>(sub_0000000140713480(reinterpret_cast<Owner_140713480*>(this)))->sub_0000000140749830(from.f_20 ? from.f_20 : reinterpret_cast<Default_141DDCD38*>(g_0000000141DDCD38)->f_20);
        }
        if (from.has_28())
        {
            reinterpret_cast<SubMerge_140750790*>(sub_0000000140713540(reinterpret_cast<Owner_140713540*>(this)))->sub_0000000140750790(from.f_28 ? from.f_28 : reinterpret_cast<Default_141DDCD38*>(g_0000000141DDCD38)->f_28);
        }
        if (from.has_30())
        {
            reinterpret_cast<SubMerge_140756C60*>(sub_00000001407135F0(reinterpret_cast<Owner_1407135F0*>(this)))->sub_0000000140756C60(from.f_30 ? from.f_30 : reinterpret_cast<Default_141DDCD38*>(g_0000000141DDCD38)->f_30);
        }
        if (from.has_38())
        {
            reinterpret_cast<Message_0000000140754B00*>(sub_00000001407136B0(reinterpret_cast<Message_1407136B0*>(this)))->MergeFrom(*reinterpret_cast<Message_0000000140754B00*>(from.f_38 ? from.f_38 : reinterpret_cast<Default_141DDCD38*>(g_0000000141DDCD38)->f_38));
        }
        if (from.has_40())
        {
            reinterpret_cast<Message_0000000140755AE0*>(sub_0000000140713740(reinterpret_cast<Owner_140713740*>(this)))->MergeFrom(*reinterpret_cast<Message_0000000140755AE0*>(from.f_40 ? from.f_40 : reinterpret_cast<Default_141DDCD38*>(g_0000000141DDCD38)->f_40));
        }
        if (from.has_48())
        {
            reinterpret_cast<SubMerge_14074BC50*>(sub_00000001407137D0(reinterpret_cast<Owner_1407137D0*>(this)))->sub_000000014074BC50(from.f_48 ? from.f_48 : reinterpret_cast<Default_141DDCD38*>(g_0000000141DDCD38)->f_48);
        }
        if (from.has_50())
        {
            reinterpret_cast<Message_0000000140751AC0*>(sub_0000000140713840(reinterpret_cast<Owner_140713840*>(this)))->MergeFrom(*reinterpret_cast<Message_0000000140751AC0*>(from.f_50 ? from.f_50 : reinterpret_cast<Default_141DDCD38*>(g_0000000141DDCD38)->f_50));
        }
    }
    if (from.has_bits & 0xff00u)
    {
        if (from.has_58())
        {
            reinterpret_cast<Message_0000000140757BE0*>(sub_00000001407138E0(reinterpret_cast<Message_1407138E0*>(this)))->MergeFrom(*reinterpret_cast<Message_0000000140757BE0*>(from.f_58 ? from.f_58 : reinterpret_cast<Default_141DDCD38*>(g_0000000141DDCD38)->f_58));
        }
        if (from.has_60())
        {
            reinterpret_cast<SubMerge_14074CC90*>(sub_0000000140713970(reinterpret_cast<Owner_140713970*>(this)))->sub_000000014074CC90(from.f_60 ? from.f_60 : reinterpret_cast<Default_141DDCD38*>(g_0000000141DDCD38)->f_60);
        }
        if (from.has_68())
        {
            reinterpret_cast<Message_000000014074F2A0*>(sub_0000000140713A20(this))->MergeFrom(*reinterpret_cast<Message_000000014074F2A0*>(from.f_68 ? from.f_68 : reinterpret_cast<Default_141DDCD38*>(g_0000000141DDCD38)->f_68));
        }
        if (from.has_70())
        {
            reinterpret_cast<SubMerge_140753CD0*>(sub_0000000140713AE0(this))->sub_0000000140753CD0(from.f_70 ? from.f_70 : reinterpret_cast<Default_141DDCD38*>(g_0000000141DDCD38)->f_70);
        }
        if (from.has_78())
        {
            reinterpret_cast<Message_0000000140752A70*>(sub_0000000140713BB0(reinterpret_cast<Owner_140713BB0*>(this)))->MergeFrom(*reinterpret_cast<Message_0000000140752A70*>(from.f_78 ? from.f_78 : reinterpret_cast<Default_141DDCD38*>(g_0000000141DDCD38)->f_78));
        }
        if (from.has_80())
        {
            set_80(from.f_80);
        }
        if (from.has_84())
        {
            set_84(from.f_84);
        }
    }
    sub_0000000140A7CDE0(&this->internal_metadata, &from.internal_metadata);
}
