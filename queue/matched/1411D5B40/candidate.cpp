// iblis: std:c++17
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

struct Child_140BBA6D0;
struct Message_00000001410F1350;
struct Message_14109B8B0;
struct Owner_14109B8B0;
struct Message_1411D5220;

struct Owner_140BBA6D0
{
    Child_140BBA6D0* GetChild();
};
static const char* const s_marker_0000000140BBA6D0 = "Owner_140BBA6D0::GetChild(";   // 0x0000000140BBA6D0
struct Message_00000001410F1350
{
    void MergeFrom(const Message_00000001410F1350& from);
};
static const char* const s_marker_00000001410F1350 = "Message_00000001410F1350::MergeFrom(";   // 0x00000001410F1350
Message_14109B8B0* sub_000000014109B8B0(Owner_14109B8B0* pThis);   // 0x000000014109B8B0
struct SubMerge_141181050
{
    void MergeFrom(const void* pFrom);   // 0x0000000141181050
};

extern Message_1411D5220* SendWhisperRequest_default_instance_;   // 0x0000000141D20F48

struct Default_141D20F48
{
    unsigned char pad_0[24];
    void* f_18;
    void* f_20;
};

struct Message_00000001411D5B40
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    void* f_18;
    void* f_20;
    bool has_18() const { return (has_bits & 1u) != 0; }
    bool has_20() const { return (has_bits & 2u) != 0; }
    void MergeFrom(const Message_00000001411D5B40& from);
};

// 0x00000001411D5B40
void Message_00000001411D5B40::MergeFrom(const Message_00000001411D5B40& from)
{
#line 1303 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\whisper_service.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits & 0xffu)
    {
        if (from.has_18())
        {
            reinterpret_cast<Message_00000001410F1350*>(reinterpret_cast<Owner_140BBA6D0*>(this)->GetChild())->MergeFrom(*reinterpret_cast<Message_00000001410F1350*>(from.f_18 ? from.f_18 : reinterpret_cast<Default_141D20F48*>(SendWhisperRequest_default_instance_)->f_18));
        }
        if (from.has_20())
        {
            reinterpret_cast<SubMerge_141181050*>(sub_000000014109B8B0(reinterpret_cast<Owner_14109B8B0*>(this)))->MergeFrom(from.f_20 ? from.f_20 : reinterpret_cast<Default_141D20F48*>(SendWhisperRequest_default_instance_)->f_20);
        }
    }
    sub_0000000140A030D0(&this->internal_metadata, &from.internal_metadata);
}
