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

struct sub_000000014073F6D0_Object;
struct Message_14072B3E0;
struct Message_14072B450;
struct Owner_14072B450;
struct Message_14072B500;
struct Owner_14072B500;
struct Sub_14072B5C0;
struct Message_14072B5C0;
struct Message_0000000140754B00;
struct sub_000000014072B990_Object;

sub_000000014073F6D0_Object* sub_000000014072B3E0(Message_14072B3E0* pThis);   // 0x000000014072B3E0
struct SubMerge_140740E30
{
    void sub_0000000140740E30(const void* pFrom);   // 0x0000000140740E30
};
Message_14072B450* sub_000000014072B450(Owner_14072B450* pThis);   // 0x000000014072B450
struct SubMerge_140750790
{
    void sub_0000000140750790(const void* pFrom);   // 0x0000000140750790
};
Message_14072B500* sub_000000014072B500(Owner_14072B500* pThis);   // 0x000000014072B500
struct SubMerge_140756C60
{
    void sub_0000000140756C60(const void* pFrom);   // 0x0000000140756C60
};
Sub_14072B5C0* sub_000000014072B5C0(Message_14072B5C0* pThis);   // 0x000000014072B5C0
struct Message_0000000140754B00
{
    void MergeFrom(const Message_0000000140754B00& from);
};
static const char* const s_marker_0000000140754B00 = "Message_0000000140754B00::MergeFrom(";   // 0x0000000140754B00

extern sub_000000014072B990_Object* g_0000000141DDCDA0;   // 0x0000000141DDCDA0

struct Default_141DDCDA0
{
    unsigned char pad_0[24];
    void* f_18;
    void* f_20;
    void* f_28;
    void* f_30;
};

struct Message_000000014072C800
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    void* f_18;
    void* f_20;
    void* f_28;
    void* f_30;
    unsigned long long f_38;
    bool has_18() const { return (has_bits & 1u) != 0; }
    bool has_20() const { return (has_bits & 2u) != 0; }
    bool has_28() const { return (has_bits & 4u) != 0; }
    bool has_30() const { return (has_bits & 8u) != 0; }
    bool has_38() const { return (has_bits & 16u) != 0; }
    void set_38(unsigned long long v) { has_bits |= 16u; f_38 = v; }
    void MergeFrom(const Message_000000014072C800& from);
};

// 0x000000014072C800
void Message_000000014072C800::MergeFrom(const Message_000000014072C800& from)
{
#line 473 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\client_loading_screen_updated.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits & 0xffu)
    {
        if (from.has_18())
        {
            reinterpret_cast<SubMerge_140740E30*>(sub_000000014072B3E0(reinterpret_cast<Message_14072B3E0*>(this)))->sub_0000000140740E30(from.f_18 ? from.f_18 : reinterpret_cast<Default_141DDCDA0*>(g_0000000141DDCDA0)->f_18);
        }
        if (from.has_20())
        {
            reinterpret_cast<SubMerge_140750790*>(sub_000000014072B450(reinterpret_cast<Owner_14072B450*>(this)))->sub_0000000140750790(from.f_20 ? from.f_20 : reinterpret_cast<Default_141DDCDA0*>(g_0000000141DDCDA0)->f_20);
        }
        if (from.has_28())
        {
            reinterpret_cast<SubMerge_140756C60*>(sub_000000014072B500(reinterpret_cast<Owner_14072B500*>(this)))->sub_0000000140756C60(from.f_28 ? from.f_28 : reinterpret_cast<Default_141DDCDA0*>(g_0000000141DDCDA0)->f_28);
        }
        if (from.has_30())
        {
            reinterpret_cast<Message_0000000140754B00*>(sub_000000014072B5C0(reinterpret_cast<Message_14072B5C0*>(this)))->MergeFrom(*reinterpret_cast<Message_0000000140754B00*>(from.f_30 ? from.f_30 : reinterpret_cast<Default_141DDCDA0*>(g_0000000141DDCDA0)->f_30));
        }
        if (from.has_38())
        {
            set_38(from.f_38);
        }
    }
    sub_0000000140A7CDE0(&this->internal_metadata, &from.internal_metadata);
}
