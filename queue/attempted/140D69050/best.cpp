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

struct Default_141DEB878
{
    unsigned char pad_0[0x18];
    void* f_18;
    void* f_20;
    void* f_28;
    unsigned char pad_30[0x18];
    void* f_48;
    void* f_50;
    void* f_58;
    static void* default_instance_;   // 0x0000000141DEB878
};

struct Message_000000014075CDD0;
struct Message_140718AE0;
struct Message_140721E60;
struct Message_14075D320;
struct Message_140C82530;
struct Message_140D67230;
struct Message_1411DC480;
struct Owner_140718AE0;
struct Owner_140C82470;
struct Owner_140D67230;
struct RepeatedPtrField_140724610;
struct SubMerge_14073E200;
struct SubMerge_140740E30;
struct SubMerge_140749830;
struct SubMerge_14075A760;
struct SubMerge_140D67E70;
struct SubMessage_14075D320;
struct SubMessage_140C82530;
struct sub_000000014073F6D0_Object;
struct Message_000000014075CDD0
{
    void MergeFrom(const Message_000000014075CDD0& from);   // 0x000000014075CDD0
};
struct RepeatedPtrField_140724610
{
    void MergeFrom(const RepeatedPtrField_140724610& other);   // 0x0000000140724610
};
struct SubMerge_14073E200
{
    void sub_000000014073E200(const void* pFrom);   // 0x000000014073E200
    // iblis: differs called here on the sub-message; the established declaration only takes its address
};
struct SubMerge_140740E30
{
    void sub_0000000140740E30(const void* pFrom);   // 0x0000000140740E30
    // iblis: differs called here on the sub-message; the established declaration only takes its address
};
struct SubMerge_140749830
{
    void sub_0000000140749830(const void* pFrom);   // 0x0000000140749830
    // iblis: differs called here on the sub-message; the established declaration only takes its address
};
struct SubMerge_14075A760
{
    void sub_000000014075A760(const void* pFrom);   // 0x000000014075A760
};
struct SubMerge_140D67E70
{
    void sub_0000000140D67E70(const void* pFrom);   // 0x0000000140D67E70
};
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
sub_000000014073F6D0_Object* sub_0000000140721E60(Message_140721E60* pThis);   // 0x0000000140721E60
SubMessage_14075D320* sub_000000014075D320(Message_14075D320* pThis);   // 0x000000014075D320
void sub_0000000140A7CDE0(void* pTo, const void* pFrom);   // 0x0000000140A7CDE0
Message_1411DC480* sub_0000000140C82470(Owner_140C82470* pThis);   // 0x0000000140C82470
SubMessage_140C82530* sub_0000000140C82530(Message_140C82530* pThis);   // 0x0000000140C82530
Message_140D67230* sub_0000000140D67230(Owner_140D67230* pThis);   // 0x0000000140D67230

struct Message_0000000140D69050
{
    unsigned char head[8];                      // 0x00
    unsigned char internal_metadata[8];         // 0x08
    unsigned int has_bits;                      // 0x10
    unsigned char pad_14[0x4];
    void* f_18;                                 // 0x18
    void* f_20;                                 // 0x20
    void* f_28;                                 // 0x28
    unsigned char f_30[0x18];                   // 0x30
    void* f_48;                                 // 0x48
    void* f_50;                                 // 0x50
    void* f_58;                                 // 0x58

    bool has_58() const { return (has_bits & 0x40u) != 0; }
    bool has_50() const { return (has_bits & 0x20u) != 0; }
    bool has_48() const { return (has_bits & 0x10u) != 0; }
    bool has_28() const { return (has_bits & 0x4u) != 0; }
    bool has_20() const { return (has_bits & 0x2u) != 0; }
    bool has_18() const { return (has_bits & 0x1u) != 0; }
    const void* get_18() const { return f_18 ? f_18 : ((Default_141DEB878*)Default_141DEB878::default_instance_)->f_18; }
    const void* get_20() const { return f_20 ? f_20 : ((Default_141DEB878*)Default_141DEB878::default_instance_)->f_20; }
    const void* get_28() const { return f_28 ? f_28 : ((Default_141DEB878*)Default_141DEB878::default_instance_)->f_28; }
    const Message_000000014075CDD0& get_48() const { return f_48 ? *(const Message_000000014075CDD0*)f_48 : *(const Message_000000014075CDD0*)((Default_141DEB878*)Default_141DEB878::default_instance_)->f_48; }
    const void* get_50() const { return f_50 ? f_50 : ((Default_141DEB878*)Default_141DEB878::default_instance_)->f_50; }
    const void* get_58() const { return f_58 ? f_58 : ((Default_141DEB878*)Default_141DEB878::default_instance_)->f_58; }

    void MergeFrom(const Message_0000000140D69050& from);
};

// protobuf's generated MergeFrom: takes every field that is set in the other message.
// 0x0000000140D69050
void Message_0000000140D69050::MergeFrom(const Message_0000000140D69050& from)
{
#line 823 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\game_completed_respec.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    ((RepeatedPtrField_140724610*)&f_30)->MergeFrom(*(const RepeatedPtrField_140724610*)&from.f_30);
    if (from.has_bits & 0xFFu)
    {
        if (from.has_18())
        {
            ((SubMerge_140749830*)sub_0000000140718AE0((Owner_140718AE0*)this))->sub_0000000140749830(from.get_18());
        }
        if (from.has_20())
        {
            ((SubMerge_140D67E70*)sub_0000000140D67230((Owner_140D67230*)this))->sub_0000000140D67E70(from.get_20());
        }
        if (from.has_28())
        {
            ((SubMerge_14073E200*)sub_0000000140C82470((Owner_140C82470*)this))->sub_000000014073E200(from.get_28());
        }
        if (from.has_48())
        {
            ((Message_000000014075CDD0*)sub_000000014075D320((Message_14075D320*)this))->MergeFrom(from.get_48());
        }
        if (from.has_50())
        {
            ((SubMerge_14075A760*)sub_0000000140C82530((Message_140C82530*)this))->sub_000000014075A760(from.get_50());
        }
        if (from.has_58())
        {
            ((SubMerge_140740E30*)sub_0000000140721E60((Message_140721E60*)this))->sub_0000000140740E30(from.get_58());
        }
    }
    sub_0000000140A7CDE0(&internal_metadata, &from.internal_metadata);
}
