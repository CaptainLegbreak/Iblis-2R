// The panel over the inventory closes: resets its grid, lets the held things go and tells the inventory; with a controller it
// also gives the focus back and drops the overlay.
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
struct Event_140165E50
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
    virtual void Send(Event_140165E50* pEvent);

    char pad08[0xB8 - 8];
    bool pending;                           // 0xB8
    char padB9[0xD0 - 0xB9];
    void* group;                            // 0xD0
    char padD8[0xD9 - 0xD8];
    bool bD9;                               // 0xD9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline void Send(Event_140165E50* pEvent)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141998D18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel.
__forceinline void PanelEvent_140165E50(Event_140165E50& tEvent, const char* szEvent, const char* szPanel,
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
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_140165E50(tEvent, "OpenPanel", szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_140165E50(tEvent, "ClosePanel", szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_140165E50(tEvent, "UnloadPanel", szPanel, sizeof(szPanel))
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
struct ItemHolder_140165E50
{
    unsigned int nMagic;                    // 0x00
    char pad04[0x40 - 4];
    void* pItem;                            // 0x40
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
__forceinline void* HeldItem_140165E50(int nPlayer)
{
    Unit* pUnit = sub_000000014006B290(nPlayer);
    if (pUnit)
    {
        ItemHolder_140165E50* pHolder = static_cast<ItemHolder_140165E50*>(sub_0000000140236970(pUnit));
        if (pHolder && pHolder->nMagic == 0x1020304)
            return pHolder->pItem;
    }
    return nullptr;
}
struct Owner_1405FED20;
struct IObject_1405FED20;
void sub_00000001405FED20(Owner_1405FED20* pThis, IObject_1405FED20* pObject);   // 0x00000001405FED20
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
void sub_00000001400909B0(int nPanel, int nMode);   // 0x00000001400909B0
struct Grid_140165E50
{
    char pad000[0x5C4];
    int nColumns;                           // 0x5C4
    int nRows;                              // 0x5C8
};
Widget* sub_0000000140166660(Widget* pPanel);   // 0x0000000140166660
void sub_0000000140133D30(void* pNew);   // 0x0000000140133D30
void sub_000000014014DB10(int nUnitId);   // 0x000000014014DB10
void sub_00000001401652E0();   // 0x00000001401652E0
extern int g_0000000141DEBE64;   // 0x0000000141DEBE64
extern int g_0000000141DEBE60;   // 0x0000000141DEBE60
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34

// 0x0000000140165E50
void sub_0000000140165E50(Widget* pPanel)
{
    Grid_140165E50* pGrid = reinterpret_cast<Grid_140165E50*>(sub_0000000140166660(pPanel));
    if (pGrid)
    {
        pGrid->nColumns = -1;
        pGrid->nRows = 6;
    }
    if (g_0000000141DEBE64 == 2)
        sub_0000000140133D30(HeldItem_140165E50(g_PlayerIndex));
    if (g_0000000141DEBE60)
    {
        int nUnitId = g_0000000141DEBCEC;
        g_0000000141DEBC34 = 0;
        sub_000000014014DB10(nUnitId);
        sub_00000001400909B0(8, 0);
    }
    sub_00000001401652E0();
    {
        auto nEvent = HashName("Close");
        auto nTarget = HashName("PlayerInventoryPanelMessage");
        Event_140165E50 tClose;
        tClose.pData = nullptr;
        tClose.bOwned = true;
        tClose.nManager = nTarget;
        tClose.nEvent = nEvent;
        Send(&tClose);
    }
    if (g_0000000141DCF25F)
    {
        sub_00000001405FED20(static_cast<Owner_1405FED20*>(g_0000000141E076A8->group), reinterpret_cast<IObject_1405FED20*>(pPanel));
        Event_140165E50 tOverlay;
        CLOSE_PANEL(tOverlay, "ControllerOverlay");
    }
    for (Widget* pChild : *pPanel)
        if (pChild->active)
            pChild->OnDeactivate();
}
