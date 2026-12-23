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

struct Default_141E0FA08
{
    unsigned char pad_0[0x18];
    void* f_18;
    static void* default_instance_;   // 0x0000000141E0FA08
};

struct RepeatedPtrField_14110CA40;
struct Message_000000014119DB40;
struct Message_140064D90;
struct Message_140C60B30;
struct Owner_140C60B30;
struct ProtoString_1413B9650;
struct RepeatedPtrField_1411AC440;
struct Message_000000014119DB40
{
    void MergeFrom(const Message_000000014119DB40& from);   // 0x000000014119DB40
};
struct RepeatedPtrField_1411AC440
{
    void MergeFrom(const RepeatedPtrField_1411AC440& other);   // 0x00000001411AC440
};
void sub_0000000140064D90(Message_140064D90* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140064D90
void sub_0000000140A7CDE0(void* pTo, const void* pFrom);   // 0x0000000140A7CDE0
Message_140C60B30* sub_0000000140C60B30(Owner_140C60B30* pThis);   // 0x0000000140C60B30
struct RepeatedPtrField_14110CA40
{
    void MergeFrom(const RepeatedPtrField_14110CA40& other);   // 0x000000014110CA40
};

struct Message_00000001411A3000
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits;                      // 0x10
    unsigned char pad_14[0x4];
    void* f_18;                                 // 0x18
    void* f_20;                                 // 0x20
    unsigned char f_28[0x18];                   // 0x28
    unsigned char f_40[0x18];                   // 0x40
    unsigned int f_58;                          // 0x58

    bool has_58() const { return (has_bits & 0x4u) != 0; }
    bool has_20() const { return (has_bits & 0x2u) != 0; }
    bool has_18() const { return (has_bits & 0x1u) != 0; }
    const Message_000000014119DB40& get_18() const { return f_18 ? *(const Message_000000014119DB40*)f_18 : *(const Message_000000014119DB40*)((Default_141E0FA08*)Default_141E0FA08::default_instance_)->f_18; }
    void set_58(unsigned int value) { has_bits |= 0x4u; f_58 = value; }

    void MergeFrom(const Message_00000001411A3000& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x00000001411A3000
void Message_00000001411A3000::MergeFrom(const Message_00000001411A3000& from)
{
#line 4001 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\channel_types.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    ((RepeatedPtrField_14110CA40*)&f_28)->MergeFrom(*(const RepeatedPtrField_14110CA40*)((const RepeatedPtrField_14110CA40*)&from.f_28));
    ((RepeatedPtrField_1411AC440*)&f_40)->MergeFrom(*(const RepeatedPtrField_1411AC440*)&from.f_40);
    if (from.has_bits & 0xFFu)
    {
        if (from.has_18())
        {
            ((Message_000000014119DB40*)sub_0000000140C60B30((Owner_140C60B30*)this))->MergeFrom(from.get_18());
        }
        if (from.has_20())
        {
            sub_0000000140064D90((Message_140064D90*)this, (const ProtoString_1413B9650*)from.f_20);
        }
        if (from.has_58())
        {
            set_58(from.f_58);
        }
    }
    sub_0000000140A7CDE0(&internal_metadata, &from.internal_metadata);
}
