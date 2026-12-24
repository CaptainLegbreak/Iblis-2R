// Applies the option that is waiting: starts the request for it, closes the option's dialog and shows that a game is joined.
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long, unsigned long long); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_000000014005FAB0(szName, 0xCBF29CE484222325ull);
}
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct Event_140CA6360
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
    virtual void Send(Event_140CA6360* pEvent);
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline void Send(Event_140CA6360* pEvent)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141998D18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel.
__forceinline void PanelEvent_140CA6360(Event_140CA6360& tEvent, const char* szEvent, const char* szPanel,
                                unsigned long long nSize)
{
    auto nEvent = HashName(szEvent);
    auto nManager = HashName("PanelManager");
    tEvent.pData = nullptr;
    tEvent.bOwned = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szPanel, nSize);
    tEvent.bOwned = true;
    Send(&tEvent);
}
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_140CA6360(tEvent, "OpenPanel", szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_140CA6360(tEvent, "ClosePanel", szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_140CA6360(tEvent, "UnloadPanel", szPanel, sizeof(szPanel))
struct Registry_140B8B7B0
{
    char pad000000[0x515E40];
    struct Option_140CA6360* aOption[1];
};
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Text_140CA6360
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};
struct Option_140CA6360
{
    const char* szName;                     // 0x000
    char pad008[0x58 - 0x8];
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
D2CharacterInfo* sub_000000014047D030();   // 0x000000014047D030
// iblis: differs its argument is unused and not set here; it gives the character's record
struct TaggedSlot14007E4D0;
void sub_000000014007E4D0(TaggedSlot14007E4D0* pSlot);   // 0x000000014007E4D0
struct Slot_140488720;
void sub_0000000140488720(Slot_140488720* pLeft, Slot_140488720* pRight);   // 0x0000000140488720
extern void* g_00000001416AFDD0[];   // 0x00000001416AFDD0
extern const char g_00000001416499B0[];   // 0x00000001416499B0
// A callback held in place.
struct Callback_140CA6360
{
    unsigned long long aWords[5];

    ~Callback_140CA6360() { sub_000000014007E4D0(reinterpret_cast<TaggedSlot14007E4D0*>(this)); }
};
template <int N>
struct String_140CA6360
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[N];                        // 0x18

    ~String_140CA6360()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct Request_140CA6360
{
    const void* pVtbl;                      // 0x000
    int n08;                                // 0x008
    long long n10;                          // 0x010
    Callback_140CA6360 tDone;                       // 0x018
    char pad040[8];
    void* pOwner;                           // 0x048
    String_140CA6360<0x40> tFirst;                  // 0x050
    String_140CA6360<0x40> tSecond;                 // 0x0A8
    bool b100[4];                           // 0x100
    String_140CA6360<0x10> tName;                   // 0x108
    int n130[2];
    int n138;                               // 0x138

    Request_140CA6360(void* pNewOwner, bool bFlag, const char* szName, const char* szFirst, const char* szSecond, int nValue);   // 0x0000000140481560
    ~Request_140CA6360() { pVtbl = g_00000001416499B0; }
};
struct Signal_140120330;
struct Argument_140120330;
void sub_0000000140BA8100(Signal_140120330*, Argument_140120330*);   // 0x0000000140BA8100
struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
struct Widget_1405E6850;
void sub_00000001405E6850(Widget_1405E6850* pWidget);   // 0x00000001405E6850

struct OptionalOption_140CA6360
{
    Option_140CA6360 tValue;                // 0x000
    char pad0B8[0x100 - 0xB8];
    bool bHasValue;                         // 0x100

    Option_140CA6360* get() { return bHasValue ? &tValue : nullptr; }
};
// Gives the option that is waiting, and whether there is one.
inline bool GetWaiting_140CA6360(Option_140CA6360*& pOption)
{
    OptionalOption_140CA6360* pHolder = reinterpret_cast<OptionalOption_140CA6360*>(reinterpret_cast<char*>(sub_0000000140B8B7B0()) + 0x515E40);
    const bool bWaiting = pHolder->bHasValue;
    pOption = bWaiting ? &pHolder->tValue : nullptr;
    return bWaiting;
}

// 0x0000000140CA6360
void sub_0000000140CA6360()
{
    Option_140CA6360* pOption;
    if (!GetWaiting_140CA6360(pOption))
        return;
    reinterpret_cast<char*>(sub_0000000140B8B7B0())[0x515F49] = 0;
    D2CharacterInfo* pInfo = sub_000000014047D030();
    Request_140CA6360 tRequest(pInfo->pOwner, pInfo->b120, pOption->szName, pOption->szFirst, pOption->szSecond, pInfo->b121);
    {
        Callback_140CA6360 tDone;
        tDone.aWords[0] = reinterpret_cast<unsigned long long>(g_00000001416AFDD0);
        sub_0000000140488720(reinterpret_cast<Slot_140488720*>(&tDone), reinterpret_cast<Slot_140488720*>(&tRequest.tDone));
    }
    sub_0000000140BA8100(reinterpret_cast<Signal_140120330*>(reinterpret_cast<char*>(sub_0000000140B8B7B0()) + 0x544FC0),
                         reinterpret_cast<Argument_140120330*>(&tRequest));
    {
        Event_140CA6360 tEvent;
        CLOSE_PANEL(tEvent, "OptionModal");
    }
    {
        StringView_1401A9400 tScreen = {"JoiningGame", 11};
        sub_00000001405E6850(static_cast<Widget_1405E6850*>(sub_0000000140477D70(&tScreen)));
    }
}
