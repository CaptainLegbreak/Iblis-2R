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

struct Value_141103540;
struct Owner_141103540;
struct Helper_0000000140C35770;
struct Owner_0000000140C35770;
struct Message_00000001411765B0;
struct Message_00000001411A8980;
struct Message_1411A8B20;

Value_141103540* sub_0000000141103540(Owner_141103540* pThis);   // 0x0000000141103540
struct SubMerge_14119D330
{
    void MergeFrom(const void* pFrom);   // 0x000000014119D330
};
Helper_0000000140C35770* sub_0000000140C35770(Owner_0000000140C35770* pThis);   // 0x0000000140C35770
struct Message_00000001411765B0
{
    void MergeFrom(const Message_00000001411765B0& from);
};
static const char* const s_marker_00000001411765B0 = "Message_00000001411765B0::MergeFrom(";   // 0x00000001411765B0
struct SubMessage_1411035D0;
struct Message_1411035D0;
SubMessage_1411035D0* sub_00000001411035D0(Message_1411035D0* pThis);   // 0x00000001411035D0
struct Message_00000001411A8980
{
    void MergeFrom(const Message_00000001411A8980& from);
};
static const char* const s_marker_00000001411A8980 = "Message_00000001411A8980::MergeFrom(";   // 0x00000001411A8980

extern Message_1411A8B20* SendInvitationOptions_default_instance_;   // 0x0000000141E0FA40

struct Default_141E0FA40
{
    unsigned char pad_0[24];
    void* f_18;
    void* f_20;
    void* f_28;
};

struct Message_00000001411A9300
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    void* f_18;
    void* f_20;
    void* f_28;
    bool has_18() const { return (has_bits & 1u) != 0; }
    bool has_20() const { return (has_bits & 2u) != 0; }
    bool has_28() const { return (has_bits & 4u) != 0; }
    void MergeFrom(const Message_00000001411A9300& from);
};

// 0x00000001411A9300
void Message_00000001411A9300::MergeFrom(const Message_00000001411A9300& from)
{
#line 6965 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\api\\client\\v2\\channel_types.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits & 0xffu)
    {
        if (from.has_18())
        {
            reinterpret_cast<SubMerge_14119D330*>(sub_0000000141103540(reinterpret_cast<Owner_141103540*>(this)))->MergeFrom(from.f_18 ? from.f_18 : reinterpret_cast<Default_141E0FA40*>(SendInvitationOptions_default_instance_)->f_18);
        }
        if (from.has_20())
        {
            reinterpret_cast<Message_00000001411765B0*>(sub_0000000140C35770(reinterpret_cast<Owner_0000000140C35770*>(this)))->MergeFrom(*reinterpret_cast<Message_00000001411765B0*>(from.f_20 ? from.f_20 : reinterpret_cast<Default_141E0FA40*>(SendInvitationOptions_default_instance_)->f_20));
        }
        if (from.has_28())
        {
            reinterpret_cast<Message_00000001411A8980*>(((void*)sub_00000001411035D0((Message_1411035D0*)this)))->MergeFrom(*reinterpret_cast<Message_00000001411A8980*>(from.f_28 ? from.f_28 : reinterpret_cast<Default_141E0FA40*>(SendInvitationOptions_default_instance_)->f_28));
        }
    }
    sub_0000000140A7CDE0(&this->internal_metadata, &from.internal_metadata);
}
