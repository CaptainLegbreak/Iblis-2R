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

struct ProtoString_Typed
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    void Append(const ProtoString_Typed& from)
    {
        ((String_1400357E0*)this)->append((const char*)from.pData, from.nSize);
    }
};

struct Message_140BF2C00;
struct ProtoString_14132B2C0;
struct RepeatedPtrField_1413510B0;
struct RepeatedPtrField_1413510B0
{
    void MergeFrom(const RepeatedPtrField_1413510B0& other);   // 0x00000001413510B0
};
void sub_0000000140BF2C00(Message_140BF2C00* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BF2C00

struct Message_000000014134F820
{
    unsigned char head[8];                      // 0x00
    ProtoString_Typed field_8;                  // 0x08
    unsigned int has_bits[1];                   // 0x30
    unsigned char pad_34[0x4];
    unsigned long long f_38;                    // 0x38
    unsigned int f_40;                          // 0x40
    unsigned int f_44;                          // 0x44
    void* f_48;                                 // 0x48
    unsigned int f_50;                          // 0x50
    unsigned int f_54;                          // 0x54
    unsigned int f_58;                          // 0x58
    unsigned int f_5C;                          // 0x5C
    unsigned char f_60[0x18];                   // 0x60
    unsigned int f_78;                          // 0x78
    unsigned int f_7C;                          // 0x7C

    bool has_7C() const { return (has_bits[0] & 0x400u) != 0; }
    bool has_78() const { return (has_bits[0] & 0x100u) != 0; }
    bool has_5C() const { return (has_bits[0] & 0x80u) != 0; }
    bool has_58() const { return (has_bits[0] & 0x40u) != 0; }
    bool has_54() const { return (has_bits[0] & 0x20u) != 0; }
    bool has_48() const { return (has_bits[0] & 0x10u) != 0; }
    bool has_50() const { return (has_bits[0] & 0x8u) != 0; }
    bool has_44() const { return (has_bits[0] & 0x4u) != 0; }
    bool has_40() const { return (has_bits[0] & 0x2u) != 0; }
    bool has_38() const { return (has_bits[0] & 0x1u) != 0; }
    void set_38(unsigned long long value) { has_bits[0] |= 0x1u; f_38 = value; }
    void set_40(unsigned int value) { has_bits[0] |= 0x2u; f_40 = value; }
    void set_44(unsigned int value) { has_bits[0] |= 0x4u; f_44 = value; }
    void set_50(unsigned int value) { has_bits[0] |= 0x8u; f_50 = value; }
    void set_54(unsigned int value) { has_bits[0] |= 0x20u; f_54 = value; }
    void set_58(unsigned int value) { has_bits[0] |= 0x40u; f_58 = value; }
    void set_5C(unsigned int value) { has_bits[0] |= 0x80u; f_5C = value; }
    void set_78(unsigned int value) { has_bits[0] |= 0x100u; f_78 = value; }
    void set_7C(unsigned int value) { has_bits[0] |= 0x400u; f_7C = value; }

    void MergeFrom(const Message_000000014134F820& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x000000014134F820
void Message_000000014134F820::MergeFrom(const Message_000000014134F820& from)
{
#line 0x1681 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\pb_rpc_external\\rpc_external\\v1\\game_management.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    ((RepeatedPtrField_1413510B0*)&f_60)->MergeFrom(*(const RepeatedPtrField_1413510B0*)&from.f_60);
    if (from.has_bits[0] & 0xFFu)
    {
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
        if (from.has_50())
        {
            set_50(from.f_50);
        }
        if (from.has_48())
        {
            sub_0000000140BF2C00((Message_140BF2C00*)this, (const ProtoString_14132B2C0*)from.f_48);
        }
        if (from.has_54())
        {
            set_54(from.f_54);
        }
        if (from.has_58())
        {
            set_58(from.f_58);
        }
        if (from.has_5C())
        {
            set_5C(from.f_5C);
        }
    }
    if (from.has_bits[0] & 0xFF00u)
    {
        if (from.has_78())
        {
            set_78(from.f_78);
        }
        if (from.has_7C())
        {
            set_7C(from.f_7C);
        }
    }
    field_8.Append(from.field_8);
}
