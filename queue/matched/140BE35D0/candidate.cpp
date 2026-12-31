typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Str_140BF05C0
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long nInline0;                    // 0x18
    unsigned long long nInline1;                    // 0x20

    __forceinline Str_140BF05C0(const Str_140BF05C0& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
    __forceinline ~Str_140BF05C0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
struct Key_140BF05C0
{
    int nId;                                        // 0x00
    Str_140BF05C0 tName;                        // 0x08
};

// A string with a 16-byte buffer of its own; the top bit of the capacity says the storage is not owned.
struct Text_140BF05C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

        Text_140BF05C0() : pData(aBuffer), nCapacity(0x800000000000000FULL) { nSize = 0; aBuffer[0] = 0; }
};
template <class T>
struct Optional_140BF05C0
{
    union
    {
        char aValue[sizeof(T)];
        unsigned long long nAlign;
    };
    bool bHasValue;

    Optional_140BF05C0() : bHasValue(false) {}
};
struct Timestamp_140127C40
{
    unsigned long long nNanoseconds;
    Timestamp_140127C40(unsigned long long n) : nNanoseconds(n) {}
};
Timestamp_140127C40 sub_0000000140127C40();   // 0x0000000140127C40
// The time it is made.
struct Now_140BF05C0
{
    unsigned long long nNanoseconds;

    __forceinline Now_140BF05C0() { ::new (this) Timestamp_140127C40(sub_0000000140127C40()); }   // non-original: made in place
};
struct Object_140B89DF0;
void sub_0000000140B89DF0(Object_140B89DF0* pThis);   // 0x0000000140B89DF0
// The key as the event holds it; the event's destructor frees its text.
struct EventKey_140BF05C0
{
    int nId;                                        // 0x00
    char* pName;                                    // 0x08
    unsigned long long aName[4];                    // 0x10

    __forceinline EventKey_140BF05C0(const Key_140BF05C0& t) : nId(t.nId) { sub_000000014005CDB0((String_1400357E0*)&pName, t.tName.pData, t.tName.nSize); }
};

struct Text_View
{
    const char* pText;                              // 0x00
    unsigned long long nText;                       // 0x08
};
// One queued event, stamped with the time it was made.
struct Event_140BF05C0
{
    int nType;                                          // 0x00
    EventKey_140BF05C0 tKey;                            // 0x08
    Optional_140BF05C0<unsigned long long> tOptional38; // 0x38
    Optional_140BF05C0<Text_140BF05C0> tOptional48;   // 0x48
    Optional_140BF05C0<unsigned long long> tOptional78; // 0x78
    Optional_140BF05C0<Text_140BF05C0> tOptional88;   // 0x88
    Text_140BF05C0 tText;                             // 0xB8
    Now_140BF05C0 tTime;                                // 0xE0
    bool bFlagE8;                                       // 0xE8
    bool bFlagE9;                                       // 0xE9

    __forceinline Event_140BF05C0(int nType_, const Key_140BF05C0& tKey_, const Text_View& t) : nType(nType_), tKey(tKey_), bFlagE8(false), bFlagE9(false) { ((String_1400357E0*)&tText)->assign(t.pText, t.nText); }
    ~Event_140BF05C0() { sub_0000000140B89DF0((Object_140B89DF0*)this); }
};
struct Settings_140B9F760;
struct Queue_140B9E170
{
    void Push(const Settings_140B9F760& tValue);   // 0x0000000140B9E170
};
struct Client_140BF05C0
{
    char aUnknown000000[0x50BAA0];
    Queue_140B9E170 tEvents;                        // at +0x50BAA0
    char aUnknown50BAA1[0x5128B8 - 0x50BAA1];
    unsigned char nFlags;                           // at +0x5128B8

    __forceinline void Raise(const Event_140BF05C0& tEvent)
    {
        if (!(nFlags & 1) || !(tEvent.nType == 7 || tEvent.nType == 8))
            tEvents.Push((const Settings_140B9F760&)tEvent);
    }
};
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

struct Notifications_140B9B4C0;
void sub_0000000140B9B2D0(Notifications_140B9B4C0* pNotifications, const Key_140BF05C0& tKey, unsigned long long nAccount, unsigned long long nGameAccount, unsigned long long nUnused5, unsigned long long nUnused6, const Text_View& tText);   // 0x0000000140B9B2D0
// iblis: differs the key and the text are the same objects under the types this unit uses

struct AccountId_140BE35D0
{
    char a00[0x18];
    unsigned int nId;                               // 0x18
};
// The account and the game account someone plays with.
struct Identity
{
    char a00[0x18];
    AccountId_140BE35D0* account_;                  // 0x18
    AccountId_140BE35D0* game_account_;             // 0x20

    const AccountId_140BE35D0& account() const;
    const AccountId_140BE35D0& game_account() const;
};
extern void* Identity_default_instance_;   // 0x0000000141D20718
inline const AccountId_140BE35D0& Identity::account() const { return account_ != nullptr ? *account_ : *((Identity*)Identity_default_instance_)->account_; }
inline const AccountId_140BE35D0& Identity::game_account() const { return game_account_ != nullptr ? *game_account_ : *((Identity*)Identity_default_instance_)->game_account_; }
struct Session_140BE35D0
{
    char a000000[0x508040];
    Identity tIdentity;                             // at +0x508040
};
struct Handler_140BE35D0
{
    Session_140BE35D0* pSession;                    // 0x00
};

// Answer to a message sent to someone: shows it when it went out, raises event 11 when it didn't.
// 0x0000000140BE35D0
void sub_0000000140BE35D0(Handler_140BE35D0* pThis, int nError, const Key_140BF05C0& tKey, const Text_View& tText)
{
    if (nError != 0)
    {
        Client_140BF05C0* const pClient = (Client_140BF05C0*)sub_0000000140B8B7B0();
        pClient->Raise(Event_140BF05C0(11, tKey, tText));
    }
    else
    {
        Notifications_140B9B4C0* const pNotifications = (Notifications_140B9B4C0*)((char*)sub_0000000140B8B7B0() + 0x50B810);
        const Identity& tIdentity = pThis->pSession->tIdentity;
        const unsigned long long nAccount = tIdentity.account().nId;
        const unsigned long long nGameAccount = tIdentity.game_account().nId;
        // The two zeros: the original leaves these arguments out, and the callee has 0 in their place.
        sub_0000000140B9B2D0(pNotifications, tKey, nGameAccount, nAccount, 0, 0, tText);
    }
}
