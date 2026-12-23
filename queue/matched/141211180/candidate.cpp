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

// Written by contrib/families/protobuf_mergefrom_message.py from the disassembly.

struct Value_1410E8580;
struct Owner_1410E8580;
struct Message_00000001411C5AE0;
struct Message_000000014117A7B0;
struct SubMessage_14120AF60;
struct Message_14120AF60;
struct Message;

Value_1410E8580* sub_00000001410E8580(Owner_1410E8580* pThis);   // 0x00000001410E8580
struct Message_00000001411C5AE0
{
    void MergeFrom(const Message_00000001411C5AE0& from);
};
static const char* const s_marker_00000001411C5AE0 = "Message_00000001411C5AE0::MergeFrom(";   // 0x00000001411C5AE0
struct SubMessage_1410E8610;
struct Message_1410E8610;
SubMessage_1410E8610* sub_00000001410E8610(Message_1410E8610* pThis);   // 0x00000001410E8610
struct Message_000000014117A7B0
{
    void MergeFrom(const Message_000000014117A7B0& from);
};
static const char* const s_marker_000000014117A7B0 = "Message_000000014117A7B0::MergeFrom(";   // 0x000000014117A7B0
SubMessage_14120AF60* sub_000000014120AF60(Message_14120AF60* pThis);   // 0x000000014120AF60
struct SubMerge_141179410
{
    void MergeFrom(const void* pFrom);   // 0x0000000141179410
};

extern Message* GetAccountStateRequest_default_instance_;   // 0x0000000141E0FEE8

struct Default_141E0FEE8
{
    unsigned char pad_0[24];
    void* f_18;
    unsigned char pad_20[8];
    void* f_28;
    void* f_30;
};

struct Message_0000000141211180
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    void* f_18;
    unsigned int f_20;
    unsigned int f_24;
    void* f_28;
    void* f_30;
    bool has_18() const { return (has_bits & 1u) != 0; }
    bool has_20() const { return (has_bits & 2u) != 0; }
    void set_20(unsigned int v) { has_bits |= 2u; f_20 = v; }
    bool has_24() const { return (has_bits & 4u) != 0; }
    void set_24(unsigned int v) { has_bits |= 4u; f_24 = v; }
    bool has_28() const { return (has_bits & 8u) != 0; }
    bool has_30() const { return (has_bits & 16u) != 0; }
    void MergeFrom(const Message_0000000141211180& from);
};

// 0x0000000141211180
void Message_0000000141211180::MergeFrom(const Message_0000000141211180& from)
{
#line 2578 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\account_service.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits & 0xffu)
    {
        if (from.has_18())
        {
            reinterpret_cast<Message_00000001411C5AE0*>(sub_00000001410E8580(reinterpret_cast<Owner_1410E8580*>(this)))->MergeFrom(*reinterpret_cast<Message_00000001411C5AE0*>(from.f_18 ? from.f_18 : reinterpret_cast<Default_141E0FEE8*>(GetAccountStateRequest_default_instance_)->f_18));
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
            reinterpret_cast<Message_000000014117A7B0*>(((void*)sub_00000001410E8610((Message_1410E8610*)this)))->MergeFrom(*reinterpret_cast<Message_000000014117A7B0*>(from.f_28 ? from.f_28 : reinterpret_cast<Default_141E0FEE8*>(GetAccountStateRequest_default_instance_)->f_28));
        }
        if (from.has_30())
        {
            reinterpret_cast<SubMerge_141179410*>(sub_000000014120AF60(reinterpret_cast<Message_14120AF60*>(this)))->MergeFrom(from.f_30 ? from.f_30 : reinterpret_cast<Default_141E0FEE8*>(GetAccountStateRequest_default_instance_)->f_30);
        }
    }
    sub_0000000140A7CDE0(&this->internal_metadata, &from.internal_metadata);
}
