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

struct Default_141E10968
{
    unsigned char pad_0[0x60];
    void* f_60;
    static void* default_instance_;   // 0x0000000141E10968
};

struct Message_00000001414144D0;
struct Message_139F520;
struct Message_140C797D0;
struct Owner_139F520;
struct ProtoString_1413B9650;
struct Message_00000001414144D0
{
    void MergeFrom(const Message_00000001414144D0& from);   // 0x00000001414144D0
};
void sub_0000000140C797D0(Message_140C797D0* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C797D0
Message_139F520* sub_000000014139F520(Owner_139F520* p);   // 0x000000014139F520

struct Message_0000000141415510
{
    unsigned char head[8];                      // 0x00
    ProtoString_Typed field_8;                  // 0x08
    unsigned int has_bits;                      // 0x30
    unsigned char pad_34[0x4];
    void* f_38;                                 // 0x38
    unsigned int f_40;                          // 0x40
    unsigned int f_44;                          // 0x44
    unsigned long long f_48;                    // 0x48
    unsigned long long f_50;                    // 0x50
    unsigned int f_58;                          // 0x58
    unsigned int f_5C;                          // 0x5C
    void* f_60;                                 // 0x60

    bool has_5C() const { return (has_bits & 0x80u) != 0; }
    bool has_60() const { return (has_bits & 0x40u) != 0; }
    bool has_50() const { return (has_bits & 0x20u) != 0; }
    bool has_48() const { return (has_bits & 0x10u) != 0; }
    bool has_58() const { return (has_bits & 0x8u) != 0; }
    bool has_44() const { return (has_bits & 0x4u) != 0; }
    bool has_38() const { return (has_bits & 0x2u) != 0; }
    bool has_40() const { return (has_bits & 0x1u) != 0; }
    void set_40(unsigned int value) { has_bits |= 0x1u; f_40 = value; }
    void set_44(unsigned int value) { has_bits |= 0x4u; f_44 = value; }
    void set_58(unsigned int value) { has_bits |= 0x8u; f_58 = value; }
    void set_48(unsigned long long value) { has_bits |= 0x10u; f_48 = value; }
    void set_50(unsigned long long value) { has_bits |= 0x20u; f_50 = value; }
    const Message_00000001414144D0& get_60() const { return f_60 ? *(const Message_00000001414144D0*)f_60 : *(const Message_00000001414144D0*)((Default_141E10968*)Default_141E10968::default_instance_)->f_60; }
    void set_5C(unsigned int value) { has_bits |= 0x80u; f_5C = value; }

    void MergeFrom(const Message_0000000141415510& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x0000000141415510
void Message_0000000141415510::MergeFrom(const Message_0000000141415510& from)
{
#line 1508 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\game_proxy.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits & 0xFFu)
    {
        if (from.has_40())
        {
            set_40(from.f_40);
        }
        if (from.has_38())
        {
            sub_0000000140C797D0((Message_140C797D0*)this, (const ProtoString_1413B9650*)from.f_38);
        }
        if (from.has_44())
        {
            set_44(from.f_44);
        }
        if (from.has_58())
        {
            set_58(from.f_58);
        }
        if (from.has_48())
        {
            set_48(from.f_48);
        }
        if (from.has_50())
        {
            set_50(from.f_50);
        }
        if (from.has_60())
        {
            ((Message_00000001414144D0*)sub_000000014139F520((Owner_139F520*)this))->MergeFrom(from.get_60());
        }
        if (from.has_5C())
        {
            set_5C(from.f_5C);
        }
    }
    field_8.Append(from.field_8);
}
