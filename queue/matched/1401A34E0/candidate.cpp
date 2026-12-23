// The panel over the inventory closes: resets its grid, lets the held things go and tells the inventory; with a controller it
// also gives the focus back and drops the overlay.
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
struct Event_1401A34E0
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
    virtual void Send(Event_1401A34E0* pEvent);

    char pad08[0xB8 - 8];
    bool pending;                           // 0xB8
    char padB9[0xD0 - 0xB9];
    void* group;                            // 0xD0
    char padD8[0xD9 - 0xD8];
    bool bD9;                               // 0xD9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline void Send(Event_1401A34E0* pEvent)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141A87F18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel.
__forceinline void PanelEvent_1401A34E0(Event_1401A34E0& tEvent, const char* szEvent, const char* szPanel,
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
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_1401A34E0(tEvent, "OpenPanel", szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_1401A34E0(tEvent, "ClosePanel", szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_1401A34E0(tEvent, "UnloadPanel", szPanel, sizeof(szPanel))
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();              // slot 6
    virtual void OnDeactivate();            // slot 7

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
struct Unit;
struct ItemHolder_1401A34E0
{
    unsigned int nMagic;                    // 0x00
    char pad04[0x40 - 4];
    void* pItem;                            // 0x40
};
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void* sub_000000014027D6D0(Unit* pUnit);   // 0x000000014027D6D0
__forceinline void* HeldItem_1401A34E0(int nPlayer)
{
    Unit* pUnit = sub_0000000140073B10(nPlayer);
    if (pUnit)
    {
        ItemHolder_1401A34E0* pHolder = static_cast<ItemHolder_1401A34E0*>(sub_000000014027D6D0(pUnit));
        if (pHolder && pHolder->nMagic == 0x1020304)
            return pHolder->pItem;
    }
    return nullptr;
}
struct Owner_14065D120;
struct IObject_14065D120;
void sub_000000014065D120(Owner_14065D120* pThis, IObject_14065D120* pObject);   // 0x000000014065D120
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
void sub_00000001400A1070(int nPanel, int nMode);   // 0x00000001400A1070
struct Grid_1401A34E0
{
    char pad000[0x5C4];
    int nColumns;                           // 0x5C4
    int nRows;                              // 0x5C8
};
Widget* sub_00000001401A3DD0(Widget* pPanel);   // 0x00000001401A3DD0
void sub_000000014015F290(void* pNew);   // 0x000000014015F290
void sub_000000014017FEB0(int nUnitId);   // 0x000000014017FEB0
void sub_00000001401A2970();   // 0x00000001401A2970
extern int g_0000000141EDB0CC;   // 0x0000000141EDB0CC
extern int g_0000000141EDB0C8;   // 0x0000000141EDB0C8
extern int g_0000000141EDAF5C;   // 0x0000000141EDAF5C
extern int g_0000000141EDAEA4;   // 0x0000000141EDAEA4

// 0x00000001401A34E0
void sub_00000001401A34E0(Widget* pPanel)
{
    Grid_1401A34E0* pGrid = reinterpret_cast<Grid_1401A34E0*>(sub_00000001401A3DD0(pPanel));
    if (pGrid)
    {
        pGrid->nColumns = -1;
        pGrid->nRows = 6;
    }
    if (g_0000000141EDB0CC == 2)
        sub_000000014015F290(HeldItem_1401A34E0(g_PlayerIndex));
    if (g_0000000141EDB0C8)
    {
        int nUnitId = g_0000000141EDAF5C;
        g_0000000141EDAEA4 = 0;
        sub_000000014017FEB0(nUnitId);
        sub_00000001400A1070(8, 0);
    }
    sub_00000001401A2970();
    {
        auto nEvent = HashName("Close");
        auto nTarget = HashName("PlayerInventoryPanelMessage");
        Event_1401A34E0 tClose;
        tClose.pData = nullptr;
        tClose.bOwned = true;
        tClose.nManager = nTarget;
        tClose.nEvent = nEvent;
        Send(&tClose);
    }
    if (g_0000000141EBE4B7)
    {
        sub_000000014065D120(static_cast<Owner_14065D120*>(g_0000000141EF6910->group), reinterpret_cast<IObject_14065D120*>(pPanel));
        Event_1401A34E0 tOverlay;
        CLOSE_PANEL(tOverlay, "ControllerOverlay");
    }
    for (Widget* pChild : *pPanel)
        if (pChild->active)
            pChild->OnDeactivate();
}
