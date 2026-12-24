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

struct Child_1406A9EE0;
struct Message_1406A9EE0;
struct Message_00000001406AAE20;
struct Message_1406A3780;
struct Owner_1406A3780;
struct Message_1406A3840;
struct Owner_1406A3840;
struct Message_1406A38F0;
struct Owner_1406A38F0;
struct Sub_1406A39B0;
struct Message_1406A39B0;
struct Message_00000001406E4E00;
struct Object_1406A3A40;
struct Owner_1406A3A40;
struct Message_00000001406E5DE0;
struct sub_00000001406DA4C0_Msg;
struct Owner_1406A3AD0;
struct Data_1406A3B40;
struct Owner_1406A3B40;
struct Message_00000001406E1DC0;
struct Child_1406A3BE0;
struct Message_1406A3BE0;
struct Message_00000001406E7EE0;
struct Message_1406A3C70;
struct Owner_1406A3C70;
struct Message_00000001406DF5A0;
struct Object_1406A3EB0;
struct Owner_1406A3EB0;
struct Message_00000001406E2D70;
struct Deletable_00000001406AA430;

Child_1406A9EE0* sub_00000001406A9EE0(Message_1406A9EE0* pThis);   // 0x00000001406A9EE0
struct Message_00000001406AAE20
{
    void MergeFrom(const Message_00000001406AAE20& from);
};
static const char* const s_marker_00000001406AAE20 = "Message_00000001406AAE20::MergeFrom(";   // 0x00000001406AAE20
Message_1406A3780* sub_00000001406A3780(Owner_1406A3780* pThis);   // 0x00000001406A3780
struct SubMerge_1406D9B30
{
    void MergeFrom(const void* pFrom);   // 0x00000001406D9B30
};
Message_1406A3840* sub_00000001406A3840(Owner_1406A3840* pThis);   // 0x00000001406A3840
struct SubMerge_1406E0A90
{
    void MergeFrom(const void* pFrom);   // 0x00000001406E0A90
};
Message_1406A38F0* sub_00000001406A38F0(Owner_1406A38F0* pThis);   // 0x00000001406A38F0
struct SubMerge_1406E6F60
{
    void MergeFrom(const void* pFrom);   // 0x00000001406E6F60
};
Sub_1406A39B0* sub_00000001406A39B0(Message_1406A39B0* pThis);   // 0x00000001406A39B0
struct Message_00000001406E4E00
{
    void MergeFrom(const Message_00000001406E4E00& from);
};
static const char* const s_marker_00000001406E4E00 = "Message_00000001406E4E00::MergeFrom(";   // 0x00000001406E4E00
Object_1406A3A40* sub_00000001406A3A40(Owner_1406A3A40* pOwner);   // 0x00000001406A3A40
struct Message_00000001406E5DE0
{
    void MergeFrom(const Message_00000001406E5DE0& from);
};
static const char* const s_marker_00000001406E5DE0 = "Message_00000001406E5DE0::MergeFrom(";   // 0x00000001406E5DE0
sub_00000001406DA4C0_Msg* sub_00000001406A3AD0(Owner_1406A3AD0* pOwner);   // 0x00000001406A3AD0
struct SubMerge_1406DBF50
{
    void MergeFrom(const void* pFrom);   // 0x00000001406DBF50
};
Data_1406A3B40* sub_00000001406A3B40(Owner_1406A3B40* pOwner);   // 0x00000001406A3B40
struct Message_00000001406E1DC0
{
    void MergeFrom(const Message_00000001406E1DC0& from);
};
static const char* const s_marker_00000001406E1DC0 = "Message_00000001406E1DC0::MergeFrom(";   // 0x00000001406E1DC0
Child_1406A3BE0* sub_00000001406A3BE0(Message_1406A3BE0* pMessage);   // 0x00000001406A3BE0
struct Message_00000001406E7EE0
{
    void MergeFrom(const Message_00000001406E7EE0& from);
};
static const char* const s_marker_00000001406E7EE0 = "Message_00000001406E7EE0::MergeFrom(";   // 0x00000001406E7EE0
Message_1406A3C70* sub_00000001406A3C70(Owner_1406A3C70* pThis);   // 0x00000001406A3C70
struct SubMerge_1406DCF90
{
    void MergeFrom(const void* pFrom);   // 0x00000001406DCF90
};
struct Child_1406A3D20;
struct Message_1406A3D20
{
    Child_1406A3D20* MutableChild();   // 0x00000001406A3D20
};
struct Message_00000001406DF5A0
{
    void MergeFrom(const Message_00000001406DF5A0& from);
};
static const char* const s_marker_00000001406DF5A0 = "Message_00000001406DF5A0::MergeFrom(";   // 0x00000001406DF5A0
void* sub_00000001406A3DE0(void* pThis);   // 0x00000001406A3DE0
struct SubMerge_1406E3FD0
{
    void MergeFrom(const void* pFrom);   // 0x00000001406E3FD0
};
Object_1406A3EB0* sub_00000001406A3EB0(Owner_1406A3EB0* pOwner);   // 0x00000001406A3EB0
struct Message_00000001406E2D70
{
    void MergeFrom(const Message_00000001406E2D70& from);
};
static const char* const s_marker_00000001406E2D70 = "Message_00000001406E2D70::MergeFrom(";   // 0x00000001406E2D70

extern Deletable_00000001406AA430* GameClientOpened_default_instance_;   // 0x0000000141CEDB20

struct Default_141CEDB20
{
    unsigned char pad_0[24];
    void* f_18;
    void* f_20;
    void* f_28;
    void* f_30;
    void* f_38;
    void* f_40;
    void* f_48;
    void* f_50;
    void* f_58;
    void* f_60;
    void* f_68;
    void* f_70;
    void* f_78;
};

struct Message_00000001406AC8F0
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    void* f_18;
    void* f_20;
    void* f_28;
    void* f_30;
    void* f_38;
    void* f_40;
    void* f_48;
    void* f_50;
    void* f_58;
    void* f_60;
    void* f_68;
    void* f_70;
    void* f_78;
    unsigned int f_80;
    unsigned int f_84;
    bool has_18() const { return (has_bits & 1u) != 0; }
    bool has_20() const { return (has_bits & 2u) != 0; }
    bool has_28() const { return (has_bits & 4u) != 0; }
    bool has_30() const { return (has_bits & 8u) != 0; }
    bool has_38() const { return (has_bits & 16u) != 0; }
    bool has_40() const { return (has_bits & 32u) != 0; }
    bool has_48() const { return (has_bits & 64u) != 0; }
    bool has_50() const { return (has_bits & 128u) != 0; }
    bool has_58() const { return (has_bits & 256u) != 0; }
    bool has_60() const { return (has_bits & 512u) != 0; }
    bool has_68() const { return (has_bits & 1024u) != 0; }
    bool has_70() const { return (has_bits & 2048u) != 0; }
    bool has_78() const { return (has_bits & 4096u) != 0; }
    bool has_80() const { return (has_bits & 8192u) != 0; }
    void set_80(unsigned int v) { has_bits |= 8192u; f_80 = v; }
    bool has_84() const { return (has_bits & 16384u) != 0; }
    void set_84(unsigned int v) { has_bits |= 16384u; f_84 = v; }
    void MergeFrom(const Message_00000001406AC8F0& from);
};

// 0x00000001406AC8F0
void Message_00000001406AC8F0::MergeFrom(const Message_00000001406AC8F0& from)
{
#line 1176 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\windows\\generated\\protobuf\\D2Proto\\client_game_opened.pb.cc"
    GOOGLE_CHECK_NE(&from, this);
    if (from.has_bits & 0xffu)
    {
        if (from.has_18())
        {
            reinterpret_cast<Message_00000001406AAE20*>(sub_00000001406A9EE0(reinterpret_cast<Message_1406A9EE0*>(this)))->MergeFrom(*reinterpret_cast<Message_00000001406AAE20*>(from.f_18 ? from.f_18 : reinterpret_cast<Default_141CEDB20*>(GameClientOpened_default_instance_)->f_18));
        }
        if (from.has_20())
        {
            reinterpret_cast<SubMerge_1406D9B30*>(sub_00000001406A3780(reinterpret_cast<Owner_1406A3780*>(this)))->MergeFrom(from.f_20 ? from.f_20 : reinterpret_cast<Default_141CEDB20*>(GameClientOpened_default_instance_)->f_20);
        }
        if (from.has_28())
        {
            reinterpret_cast<SubMerge_1406E0A90*>(sub_00000001406A3840(reinterpret_cast<Owner_1406A3840*>(this)))->MergeFrom(from.f_28 ? from.f_28 : reinterpret_cast<Default_141CEDB20*>(GameClientOpened_default_instance_)->f_28);
        }
        if (from.has_30())
        {
            reinterpret_cast<SubMerge_1406E6F60*>(sub_00000001406A38F0(reinterpret_cast<Owner_1406A38F0*>(this)))->MergeFrom(from.f_30 ? from.f_30 : reinterpret_cast<Default_141CEDB20*>(GameClientOpened_default_instance_)->f_30);
        }
        if (from.has_38())
        {
            reinterpret_cast<Message_00000001406E4E00*>(sub_00000001406A39B0(reinterpret_cast<Message_1406A39B0*>(this)))->MergeFrom(*reinterpret_cast<Message_00000001406E4E00*>(from.f_38 ? from.f_38 : reinterpret_cast<Default_141CEDB20*>(GameClientOpened_default_instance_)->f_38));
        }
        if (from.has_40())
        {
            reinterpret_cast<Message_00000001406E5DE0*>(sub_00000001406A3A40(reinterpret_cast<Owner_1406A3A40*>(this)))->MergeFrom(*reinterpret_cast<Message_00000001406E5DE0*>(from.f_40 ? from.f_40 : reinterpret_cast<Default_141CEDB20*>(GameClientOpened_default_instance_)->f_40));
        }
        if (from.has_48())
        {
            reinterpret_cast<SubMerge_1406DBF50*>(sub_00000001406A3AD0(reinterpret_cast<Owner_1406A3AD0*>(this)))->MergeFrom(from.f_48 ? from.f_48 : reinterpret_cast<Default_141CEDB20*>(GameClientOpened_default_instance_)->f_48);
        }
        if (from.has_50())
        {
            reinterpret_cast<Message_00000001406E1DC0*>(sub_00000001406A3B40(reinterpret_cast<Owner_1406A3B40*>(this)))->MergeFrom(*reinterpret_cast<Message_00000001406E1DC0*>(from.f_50 ? from.f_50 : reinterpret_cast<Default_141CEDB20*>(GameClientOpened_default_instance_)->f_50));
        }
    }
    if (from.has_bits & 0xff00u)
    {
        if (from.has_58())
        {
            reinterpret_cast<Message_00000001406E7EE0*>(sub_00000001406A3BE0(reinterpret_cast<Message_1406A3BE0*>(this)))->MergeFrom(*reinterpret_cast<Message_00000001406E7EE0*>(from.f_58 ? from.f_58 : reinterpret_cast<Default_141CEDB20*>(GameClientOpened_default_instance_)->f_58));
        }
        if (from.has_60())
        {
            reinterpret_cast<SubMerge_1406DCF90*>(sub_00000001406A3C70(reinterpret_cast<Owner_1406A3C70*>(this)))->MergeFrom(from.f_60 ? from.f_60 : reinterpret_cast<Default_141CEDB20*>(GameClientOpened_default_instance_)->f_60);
        }
        if (from.has_68())
        {
            reinterpret_cast<Message_00000001406DF5A0*>(((void*)((Message_1406A3D20*)this)->MutableChild()))->MergeFrom(*reinterpret_cast<Message_00000001406DF5A0*>(from.f_68 ? from.f_68 : reinterpret_cast<Default_141CEDB20*>(GameClientOpened_default_instance_)->f_68));
        }
        if (from.has_70())
        {
            reinterpret_cast<SubMerge_1406E3FD0*>(sub_00000001406A3DE0(this))->MergeFrom(from.f_70 ? from.f_70 : reinterpret_cast<Default_141CEDB20*>(GameClientOpened_default_instance_)->f_70);
        }
        if (from.has_78())
        {
            reinterpret_cast<Message_00000001406E2D70*>(sub_00000001406A3EB0(reinterpret_cast<Owner_1406A3EB0*>(this)))->MergeFrom(*reinterpret_cast<Message_00000001406E2D70*>(from.f_78 ? from.f_78 : reinterpret_cast<Default_141CEDB20*>(GameClientOpened_default_instance_)->f_78));
        }
        if (from.has_80())
        {
            set_80(from.f_80);
        }
        if (from.has_84())
        {
            set_84(from.f_84);
        }
    }
    sub_0000000140A030D0(&this->internal_metadata, &from.internal_metadata);
}
