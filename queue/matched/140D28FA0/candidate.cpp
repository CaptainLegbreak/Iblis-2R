// Applies the option that is waiting: starts the request for it, closes the option's dialog and shows that a game is joined.
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long, unsigned long long); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x00000001400649B0
inline unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_00000001400649B0(szName, 0xCBF29CE484222325ull);
}
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct Event_140D28FA0
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bOwned;                            // 0x18
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140D28FA0* pEvent);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline void Send(Event_140D28FA0* pEvent)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141A87F18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel.
__forceinline void PanelEvent_140D28FA0(Event_140D28FA0& tEvent, const char* szEvent, const char* szPanel,
                                unsigned long long nSize)
{
    auto nEvent = HashName(szEvent);
    auto nManager = HashName("PanelManager");
    tEvent.pData = nullptr;
    tEvent.bOwned = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szPanel, nSize);
    tEvent.bOwned = true;
    Send(&tEvent);
}
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_140D28FA0(tEvent, "OpenPanel", szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_140D28FA0(tEvent, "ClosePanel", szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_140D28FA0(tEvent, "UnloadPanel", szPanel, sizeof(szPanel))
struct Registry_140C062C0
{
    char pad000000[0x5162F0];
    struct Option_140D28FA0* aOption[1];
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct Text_140D28FA0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};
struct Option_140D28FA0
{
    const char* szName;                     // 0x000
    char pad008[0x58 - 8];
    const char* szFirst;                    // 0x058
    char pad060[0xB0 - 0x60];
    const char* szSecond;                   // 0x0B0
};
struct D2CharacterInfo
{
    int n00;                                // 0x000
    void* pOwner;                           // 0x008
    char pad010[0x120 - 0x10];
    bool b120;                              // 0x120
    bool b121;                              // 0x121
};
D2CharacterInfo* sub_00000001404C9460();   // 0x00000001404C9460
// iblis: differs its argument is unused and not set here; it gives the character's record
struct TaggedSlot14008DC40;
void sub_000000014008DC40(TaggedSlot14008DC40* pSlot);   // 0x000000014008DC40
struct Slot_1404D4E40;
void sub_00000001404D4E40(Slot_1404D4E40* pLeft, Slot_1404D4E40* pRight);   // 0x00000001404D4E40
extern void* g_000000014179D438[];   // 0x000000014179D438
extern const char g_0000000141736450[];   // 0x0000000141736450
// A callback held in place.
struct Callback_140D28FA0
{
    unsigned long long aWords[5];

    ~Callback_140D28FA0() { sub_000000014008DC40(reinterpret_cast<TaggedSlot14008DC40*>(this)); }
};
template <int N>
struct String_140D28FA0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[N];                        // 0x18

    ~String_140D28FA0()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct Request_140D28FA0
{
    const void* pVtbl;                      // 0x000
    int n08;                                // 0x008
    long long n10;                          // 0x010
    Callback_140D28FA0 tDone;                       // 0x018
    char pad040[8];
    void* pOwner;                           // 0x048
    String_140D28FA0<0x40> tFirst;                  // 0x050
    String_140D28FA0<0x40> tSecond;                 // 0x0A8
    bool b100[4];                           // 0x100
    String_140D28FA0<0x10> tName;                   // 0x108
    int n130[2];
    int n138;                               // 0x138

    Request_140D28FA0(void* pNewOwner, bool bFlag, const char* szName, const char* szFirst, const char* szSecond, int nValue);   // 0x00000001404CD910
    ~Request_140D28FA0() { pVtbl = g_0000000141736450; }
};
struct Signal_140145E20;
struct Argument_140145E20;
void sub_0000000140C22DD0(Signal_140145E20*, Argument_140145E20*);   // 0x0000000140C22DD0
struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
struct Widget_140656180;
void sub_0000000140656180(Widget_140656180* pWidget);   // 0x0000000140656180

struct OptionalOption_140D28FA0
{
    Option_140D28FA0 tValue;                // 0x000
    char pad0B8[0x120 - 0xB8];
    bool bHasValue;                         // 0x120

    Option_140D28FA0* get() { return bHasValue ? &tValue : nullptr; }
};
// Gives the option that is waiting, and whether there is one.
inline bool GetWaiting_140D28FA0(Option_140D28FA0*& pOption)
{
    OptionalOption_140D28FA0* pHolder = reinterpret_cast<OptionalOption_140D28FA0*>(reinterpret_cast<char*>(sub_0000000140C062C0()) + 0x5162F0);
    const bool bWaiting = pHolder->bHasValue;
    pOption = bWaiting ? &pHolder->tValue : nullptr;
    return bWaiting;
}

// 0x0000000140D28FA0
void sub_0000000140D28FA0()
{
    Option_140D28FA0* pOption;
    if (!GetWaiting_140D28FA0(pOption))
        return;
    reinterpret_cast<char*>(sub_0000000140C062C0())[0x51641A] = 0;
    D2CharacterInfo* pInfo = sub_00000001404C9460();
    Request_140D28FA0 tRequest(pInfo->pOwner, pInfo->b120, pOption->szName, pOption->szFirst, pOption->szSecond, pInfo->b121);
    {
        Callback_140D28FA0 tDone;
        tDone.aWords[0] = reinterpret_cast<unsigned long long>(g_000000014179D438);
        sub_00000001404D4E40(reinterpret_cast<Slot_1404D4E40*>(&tDone), reinterpret_cast<Slot_1404D4E40*>(&tRequest.tDone));
    }
    sub_0000000140C22DD0(reinterpret_cast<Signal_140145E20*>(reinterpret_cast<char*>(sub_0000000140C062C0()) + 0x545490),
                         reinterpret_cast<Argument_140145E20*>(&tRequest));
    {
        Event_140D28FA0 tEvent;
        CLOSE_PANEL(tEvent, "OptionModal");
    }
    {
        StringView_1401EB9D0 tScreen = {"JoiningGame", 11};
        sub_0000000140656180(static_cast<Widget_140656180*>(sub_00000001404C3C50(&tScreen)));
    }
}
