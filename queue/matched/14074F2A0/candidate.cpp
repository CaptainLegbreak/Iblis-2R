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

struct Message_000000014074F2A0
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    unsigned int f_18;
    unsigned int f_1c;
    unsigned int f_20;
    unsigned int f_24;
    unsigned int f_28;
    unsigned int f_2c;
    unsigned int f_30;
    unsigned int f_34;
    unsigned int f_38;
    unsigned char f_3c;
    unsigned char f_3d;
    unsigned char f_3e;
    unsigned char f_3f;
    unsigned int f_40;
    unsigned int f_44;
    unsigned int f_48;
    unsigned int f_4c;
    unsigned int f_50;
    unsigned int f_54;
    unsigned int f_58;
    unsigned int f_5c;
    unsigned int f_60;
    unsigned int f_64;
    unsigned int f_68;
    unsigned int f_6c;
    unsigned int f_70;
    unsigned int f_74;
    unsigned int f_78;
    bool has_18() const { return (has_bits & 1u) != 0; }
    void set_18(unsigned int v) { has_bits |= 1u; f_18 = v; }
    bool has_1c() const { return (has_bits & 2u) != 0; }
    void set_1c(unsigned int v) { has_bits |= 2u; f_1c = v; }
    bool has_20() const { return (has_bits & 4u) != 0; }
    void set_20(unsigned int v) { has_bits |= 4u; f_20 = v; }
    bool has_24() const { return (has_bits & 8u) != 0; }
    void set_24(unsigned int v) { has_bits |= 8u; f_24 = v; }
    bool has_28() const { return (has_bits & 16u) != 0; }
    void set_28(unsigned int v) { has_bits |= 16u; f_28 = v; }
    bool has_3c() const { return (has_bits & 32u) != 0; }
    void set_3c(unsigned char v) { has_bits |= 32u; f_3c = v; }
    bool has_3d() const { return (has_bits & 64u) != 0; }
    void set_3d(unsigned char v) { has_bits |= 64u; f_3d = v; }
    bool has_2c() const { return (has_bits & 128u) != 0; }
    void set_2c(unsigned int v) { has_bits |= 128u; f_2c = v; }
    bool has_30() const { return (has_bits & 256u) != 0; }
    void set_30(unsigned int v) { has_bits |= 256u; f_30 = v; }
    bool has_34() const { return (has_bits & 512u) != 0; }
    void set_34(unsigned int v) { has_bits |= 512u; f_34 = v; }
    bool has_3e() const { return (has_bits & 1024u) != 0; }
    void set_3e(unsigned char v) { has_bits |= 1024u; f_3e = v; }
    bool has_38() const { return (has_bits & 2048u) != 0; }
    void set_38(unsigned int v) { has_bits |= 2048u; f_38 = v; }
    bool has_40() const { return (has_bits & 4096u) != 0; }
    void set_40(unsigned int v) { has_bits |= 4096u; f_40 = v; }
    bool has_44() const { return (has_bits & 8192u) != 0; }
    void set_44(unsigned int v) { has_bits |= 8192u; f_44 = v; }
    bool has_48() const { return (has_bits & 16384u) != 0; }
    void set_48(unsigned int v) { has_bits |= 16384u; f_48 = v; }
    bool has_4c() const { return (has_bits & 32768u) != 0; }
    void set_4c(unsigned int v) { has_bits |= 32768u; f_4c = v; }
    bool has_50() const { return (has_bits & 65536u) != 0; }
    void set_50(unsigned int v) { has_bits |= 65536u; f_50 = v; }
    bool has_54() const { return (has_bits & 131072u) != 0; }
    void set_54(unsigned int v) { has_bits |= 131072u; f_54 = v; }
    bool has_58() const { return (has_bits & 262144u) != 0; }
    void set_58(unsigned int v) { has_bits |= 262144u; f_58 = v; }
    bool has_5c() const { return (has_bits & 524288u) != 0; }
    void set_5c(unsigned int v) { has_bits |= 524288u; f_5c = v; }
    bool has_60() const { return (has_bits & 1048576u) != 0; }
    void set_60(unsigned int v) { has_bits |= 1048576u; f_60 = v; }
    bool has_64() const { return (has_bits & 2097152u) != 0; }
    void set_64(unsigned int v) { has_bits |= 2097152u; f_64 = v; }
    bool has_68() const { return (has_bits & 4194304u) != 0; }
    void set_68(unsigned int v) { has_bits |= 4194304u; f_68 = v; }
    bool has_3f() const { return (has_bits & 8388608u) != 0; }
    void set_3f(unsigned char v) { has_bits |= 8388608u; f_3f = v; }
    bool has_6c() const { return (has_bits & 16777216u) != 0; }
    void set_6c(unsigned int v) { has_bits |= 16777216u; f_6c = v; }
    bool has_70() const { return (has_bits & 33554432u) != 0; }
    void set_70(unsigned int v) { has_bits |= 33554432u; f_70 = v; }
    bool has_74() const { return (has_bits & 67108864u) != 0; }
    void set_74(unsigned int v) { has_bits |= 67108864u; f_74 = v; }
    bool has_78() const { return (has_bits & 134217728u) != 0; }
    void set_78(unsigned int v) { has_bits |= 134217728u; f_78 = v; }
    void MergeFrom(const Message_000000014074F2A0& from);
};

// 0x000000014074F2A0
void Message_000000014074F2A0::MergeFrom(const Message_000000014074F2A0& from)
{
#line 1279 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\settings_game_graphics.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits & 0xffu)
    {
        if (from.has_18())
        {
            set_18(from.f_18);
        }
        if (from.has_1c())
        {
            set_1c(from.f_1c);
        }
        if (from.has_20())
        {
            set_20(from.f_20);
        }
        if (from.has_24())
        {
            set_24(from.f_24);
        }
        if (from.has_28())
        {
            set_28(from.f_28);
        }
        if (from.has_3c())
        {
            set_3c(from.f_3c);
        }
        if (from.has_3d())
        {
            set_3d(from.f_3d);
        }
        if (from.has_2c())
        {
            set_2c(from.f_2c);
        }
    }
    if (from.has_bits & 0xff00u)
    {
        if (from.has_30())
        {
            set_30(from.f_30);
        }
        if (from.has_34())
        {
            set_34(from.f_34);
        }
        if (from.has_3e())
        {
            set_3e(from.f_3e);
        }
        if (from.has_38())
        {
            set_38(from.f_38);
        }
        if (from.has_40())
        {
            set_40(from.f_40);
        }
        if (from.has_44())
        {
            set_44(from.f_44);
        }
        if (from.has_48())
        {
            set_48(from.f_48);
        }
        if (from.has_4c())
        {
            set_4c(from.f_4c);
        }
    }
    if (from.has_bits & 0xff0000u)
    {
        if (from.has_50())
        {
            set_50(from.f_50);
        }
        if (from.has_54())
        {
            set_54(from.f_54);
        }
        if (from.has_58())
        {
            set_58(from.f_58);
        }
        if (from.has_5c())
        {
            set_5c(from.f_5c);
        }
        if (from.has_60())
        {
            set_60(from.f_60);
        }
        if (from.has_64())
        {
            set_64(from.f_64);
        }
        if (from.has_68())
        {
            set_68(from.f_68);
        }
        if (from.has_3f())
        {
            set_3f(from.f_3f);
        }
    }
    if (from.has_bits & 0xff000000u)
    {
        if (from.has_6c())
        {
            set_6c(from.f_6c);
        }
        if (from.has_70())
        {
            set_70(from.f_70);
        }
        if (from.has_74())
        {
            set_74(from.f_74);
        }
        if (from.has_78())
        {
            set_78(from.f_78);
        }
    }
    sub_0000000140A7CDE0(&this->internal_metadata, &from.internal_metadata);
}
