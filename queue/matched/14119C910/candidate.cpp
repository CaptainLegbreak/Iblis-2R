// iblis: std:c++17
extern "C" void _ReadWriteBarrier();
// Written by contrib/families/protobuf_mergefrom.py from the disassembly.

void sub_0000000140A030D0(void* pTo, const void* pFrom);   // 0x0000000140A030D0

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

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
struct String_1400357E0
{
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
void sub_00000001409F2240();   // 0x00000001409F2240

struct ProtobufMessage_ProtoMerge
{
};

void sub_00000001409F6580(const ProtobufMessage_ProtoMerge& from, ProtobufMessage_ProtoMerge* pTo);   // 0x00000001409F6580

extern void* g_0000000141E36928;   // 0x0000000141E36928
extern int g_0000000141CFBD50;   // 0x0000000141CFBD50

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
            sub_0000000140B3AC60()->Free(pDataCopy);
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
        ((String_1400357E0*)((void*)&message_))->append((const char*)((void*)szText), (__int64)(N - 1));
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
extern ProtobufLogHandler_ProtoMerge* g_0000000141C1E0A8;   // 0x0000000141C1E0A8

inline void LogMessage_ProtoMerge::Finish()
{
    bool suppress = false;

    if (level_ != 3)
    {
        sub_00000001409F2240();
        ProtobufMutexLock_ProtoMerge lock(reinterpret_cast<ProtobufMutex_ProtoMerge*>(g_0000000141E36928));
        suppress = g_0000000141CFBD50 > 0;
    }

    if (!suppress)
    {
        g_0000000141C1E0A8(level_, filename_, line_, message_);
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

struct RepeatedPtrField_14114AD20
{
    void** elements_;
    int current_size_;
    int allocated_size_;
    int total_size_;
    void MergeFrom(const RepeatedPtrField_14114AD20& other);   // 0x000000014114AD20
};
void sub_00000001406C5E70(void* pTo, const void* pFrom);   // 0x00000001406C5E70
// iblis: differs repeated field merge keeps a void* physical view of the field object
struct RepeatedPtrField_14119E1D0
{
    void** elements_;
    int current_size_;
    int allocated_size_;
    int total_size_;
    void MergeFrom(const RepeatedPtrField_14119E1D0& other);   // 0x000000014119E1D0
};
void* sub_00000001410642B0(void* pThis);   // 0x00000001410642B0
// iblis: differs keeps a void* view of the accessor result and casts it to the submessage MergeFrom type
struct Message_0000000141141380
{
    void MergeFrom(const Message_0000000141141380& from);
};
static const char* const s_marker_0000000141141380 = "Message_0000000141141380::MergeFrom(";   // 0x0000000141141380

struct Message141221330;
extern Message141221330* BatchSubscribeRequest_default_instance_;   // 0x0000000141D20D50

struct Default_0000000141D20D50
{
    unsigned char pad_0[24];
    void* f_18;
};

struct Message_000000014119C910
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    void* f_18;
    RepeatedPtrField_14114AD20 f_20;
    unsigned char f_38[0x10];
    RepeatedPtrField_14119E1D0 f_48;
    unsigned long long f_60;
    bool has_18() const { return (has_bits & 1u) != 0; }
    bool has_60() const { return (has_bits & 0x10u) != 0; }
    void set_60(unsigned long long v) { has_bits |= 0x10u; f_60 = v; }
    void MergeFrom(const Message_000000014119C910& from);
};

// 0x000000014119C910
void Message_000000014119C910::MergeFrom(const Message_000000014119C910& from)
{
#line 2331 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\presence_service.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    this->f_20.MergeFrom(from.f_20);
    sub_00000001406C5E70(&this->f_38, &from.f_38);
    this->f_48.MergeFrom(from.f_48);
    if (from.has_bits & 0xffu)
    {
        if (from.has_18())
        {
            reinterpret_cast<Message_0000000141141380*>(sub_00000001410642B0(this))->MergeFrom(*reinterpret_cast<Message_0000000141141380*>(from.f_18 ? from.f_18 : reinterpret_cast<Default_0000000141D20D50*>((void*)BatchSubscribeRequest_default_instance_)->f_18));
        }
        if (from.has_60())
        {
            set_60(from.f_60);
        }
    }
    sub_0000000140A030D0(&this->internal_metadata, &from.internal_metadata);
}
