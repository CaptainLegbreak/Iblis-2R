class IAllocator_415AEB00
{
public:
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct StringView_0000000140077380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    template<unsigned long long N> StringView_0000000140077380(const char (&sz)[N]) : pData(sz), nSize(N - 1) {}
};
const char* StrGetStringByKey(const StringView_0000000140077380& tKey);   // 0x0000000140477D70

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0

template<class T> struct Optional_140BD94E0
{
    T tValue;                               // 0x00
    bool bHas;                              // sizeof(T)

    Optional_140BD94E0() : bHas(false) {}
    Optional_140BD94E0(const T& t) : tValue(t), bHas(true) {}
};
struct OptionalString_140BD94E0
{
    struct { char* pData; unsigned long long nSize; unsigned long long nCapacity; char a[16]; } tValue;                               // 0x00
    bool bHas;                              // 0x28

    OptionalString_140BD94E0() : bHas(false) {}
    ~OptionalString_140BD94E0()
    {
        if (bHas && (long long)((String_1400357E0*)this)->nCapacity >= 0)
        {
            char* const p = ((String_1400357E0*)this)->pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Kind_141C306F8
{
    int nKind;                              // 0x00
    String_1400357E0 tName;                 // 0x08
};
extern Kind_141C306F8 g_0000000141C306F8;   // 0x0000000141C306F8
typedef Optional_140BD94E0<unsigned long long> OptionalId;
struct Notifications_140B9B4C0
{
    void sub_0000000140B9B4C0(const Kind_141C306F8& tKind, const OptionalId& tFirst, const OptionalString_140BD94E0& tName,
        const OptionalId& tInvite, const OptionalId& tThird, const OptionalId& tFourth, const String_1400357E0& tText, bool bSilent);   // 0x0000000140B9B4C0
};

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

struct ProtoString_140BD94E0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    bool empty() const { return nSize == 0; }
};
struct Invitation_140BD94E0
{
    char a00[0x20];
    const ProtoString_140BD94E0* pTag;      // 0x20
    const ProtoString_140BD94E0* pName;     // 0x28
};
struct ReceivedInvitation
{
    char a00[0x20];
    const Invitation_140BD94E0* pInvitation;   // 0x20

    const Invitation_140BD94E0& GetInvitation() const;
};
extern ReceivedInvitation* ReceivedInvitation_default_instance_;   // 0x0000000141D20A28
inline const Invitation_140BD94E0& ReceivedInvitation::GetInvitation() const { return pInvitation != nullptr ? *pInvitation : *ReceivedInvitation_default_instance_->pInvitation; }

struct Invite_140BD94E0
{
    char a00[0x18];
    unsigned int nId;                       // 0x18
};

inline Notifications_140B9B4C0& Notifications() { return *(Notifications_140B9B4C0*)((char*)sub_0000000140B8B7B0() + 0x50B810); }

// A friend asks to be added: tells the player so, by the name if there is one and otherwise by the tag.
// 0x0000000140BD94E0
void sub_0000000140BD94E0(void* pThis, const Invite_140BD94E0& tInvite, const ReceivedInvitation& tMessage)
{
    String_1400357E0 tText;
    const Invitation_140BD94E0& tInvitation = tMessage.GetInvitation();
    const char* const szName = tInvitation.pName->empty() ? tInvitation.pTag->pData : tInvitation.pName->pData;
    sub_0000000140084AD0(&tText, StrGetStringByKey(StringView_0000000140077380("OnFriendInviteReceived")), szName);
    Notifications_140B9B4C0& tNotifications = Notifications();
    tNotifications.sub_0000000140B9B4C0(g_0000000141C306F8, {}, {}, tInvite.nId, {}, {}, tText, false);

}
