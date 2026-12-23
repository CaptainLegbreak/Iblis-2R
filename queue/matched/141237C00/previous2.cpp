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

struct Message_0000000141237C00
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    unsigned char f_18;
    unsigned char f_19;
    unsigned char f_1a;
    unsigned char f_1b;
    unsigned char f_1c;
    unsigned char f_1d;
    unsigned char f_1e;
    unsigned char f_1f;
    unsigned char f_20;
    unsigned char f_21;
    unsigned char f_22;
    unsigned char f_23;
    unsigned char f_24;
    unsigned char f_25;
    unsigned char f_26;
    bool has_18() const { return (has_bits & 1u) != 0; }
    void set_18(unsigned char v) { has_bits |= 1u; f_18 = v; }
    bool has_19() const { return (has_bits & 2u) != 0; }
    void set_19(unsigned char v) { has_bits |= 2u; f_19 = v; }
    bool has_1a() const { return (has_bits & 4u) != 0; }
    void set_1a(unsigned char v) { has_bits |= 4u; f_1a = v; }
    bool has_1b() const { return (has_bits & 8u) != 0; }
    void set_1b(unsigned char v) { has_bits |= 8u; f_1b = v; }
    bool has_1c() const { return (has_bits & 16u) != 0; }
    void set_1c(unsigned char v) { has_bits |= 16u; f_1c = v; }
    bool has_1d() const { return (has_bits & 32u) != 0; }
    void set_1d(unsigned char v) { has_bits |= 32u; f_1d = v; }
    bool has_1e() const { return (has_bits & 64u) != 0; }
    void set_1e(unsigned char v) { has_bits |= 64u; f_1e = v; }
    bool has_1f() const { return (has_bits & 128u) != 0; }
    void set_1f(unsigned char v) { has_bits |= 128u; f_1f = v; }
    bool has_20() const { return (has_bits & 256u) != 0; }
    void set_20(unsigned char v) { has_bits |= 256u; f_20 = v; }
    bool has_21() const { return (has_bits & 512u) != 0; }
    void set_21(unsigned char v) { has_bits |= 512u; f_21 = v; }
    bool has_22() const { return (has_bits & 1024u) != 0; }
    void set_22(unsigned char v) { has_bits |= 1024u; f_22 = v; }
    bool has_23() const { return (has_bits & 2048u) != 0; }
    void set_23(unsigned char v) { has_bits |= 2048u; f_23 = v; }
    bool has_24() const { return (has_bits & 4096u) != 0; }
    void set_24(unsigned char v) { has_bits |= 4096u; f_24 = v; }
    bool has_25() const { return (has_bits & 8192u) != 0; }
    void set_25(unsigned char v) { has_bits |= 8192u; f_25 = v; }
    bool has_26() const { return (has_bits & 16384u) != 0; }
    void set_26(unsigned char v) { has_bits |= 16384u; f_26 = v; }
    void MergeFrom(const Message_0000000141237C00& from);
};

// 0x0000000141237C00
void Message_0000000141237C00::MergeFrom(const Message_0000000141237C00& from)
{
#line 840 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\channel_role_set.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits & 0xffu)
    {
        if (from.has_18())
        {
            set_18(from.f_18);
        }
        if (from.has_19())
        {
            set_19(from.f_19);
        }
        if (from.has_1a())
        {
            set_1a(from.f_1a);
        }
        if (from.has_1b())
        {
            set_1b(from.f_1b);
        }
        if (from.has_1c())
        {
            set_1c(from.f_1c);
        }
        if (from.has_1d())
        {
            set_1d(from.f_1d);
        }
        if (from.has_1e())
        {
            set_1e(from.f_1e);
        }
        if (from.has_1f())
        {
            set_1f(from.f_1f);
        }
    }
    if (from.has_bits & 0xff00u)
    {
        if (from.has_20())
        {
            set_20(from.f_20);
        }
        if (from.has_21())
        {
            set_21(from.f_21);
        }
        if (from.has_22())
        {
            set_22(from.f_22);
        }
        if (from.has_23())
        {
            set_23(from.f_23);
        }
        if (from.has_24())
        {
            set_24(from.f_24);
        }
        if (from.has_25())
        {
            set_25(from.f_25);
        }
        if (from.has_26())
        {
            set_26(from.f_26);
        }
    }
    sub_0000000140A7CDE0(&this->internal_metadata, &from.internal_metadata);
}
