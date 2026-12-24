// A panel over the inventory closes: resets its grid and tabs, lets the held things go, tells the inventory and drops the
// controller's overlay.
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct Event_1401A31B0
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
    virtual void Send(Event_1401A31B0* pEvent);

    char pad08[0xB8 - 8];
    bool pending;                           // 0xB8
    char padB9[0xD0 - 0xB9];
    void* group;                            // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline void Send(Event_1401A31B0* pEvent)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141998D18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel. The names' first letters are already in the hashes.
__forceinline void PanelEvent_1401A31B0(Event_1401A31B0& tEvent, const char* szEvent, unsigned long long nEventHash, const char* szPanel,
                                unsigned long long nSize)
{
    auto nEvent = sub_000000014005FAB0(szEvent, nEventHash);
    auto nManager = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
    tEvent.pData = nullptr;
    tEvent.bOwned = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szPanel, nSize);
    tEvent.bOwned = true;
    Send(&tEvent);
}
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_1401A31B0(tEvent, "penPanel", 0xaf64024c86022d1eull, szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_1401A31B0(tEvent, "losePanel", 0xaf63fe4c86022652ull, szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_1401A31B0(tEvent, "nloadPanel", 0xaf64084c86023750ull, szPanel, sizeof(szPanel))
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
    char pad68[0x440 - 0x68];
    struct Handler_1406016E0* pTarget0x440; // 0x440

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
struct Unit;
struct ItemHolder_1401A31B0
{
    unsigned int nMagic;                    // 0x00
    char pad04[0x40 - 4];
    void* pItem;                            // 0x40
};
struct Layout_1401A3900;
void sub_00000001401A3900(Widget* pRoot, const Layout_1401A3900* pLayout, void* pSource);   // 0x00000001401A3900
void sub_00000001401A5170(Widget* pPanel, bool bClear);   // 0x00000001401A5170
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
void sub_0000000140133D30(void* pNew);   // 0x0000000140133D30
void sub_00000001400909B0(int nPanel, int nMode);   // 0x00000001400909B0
void sub_000000014014DB10(int nUnitId);   // 0x000000014014DB10
struct Owner_1405FED20;
struct IObject_1405FED20;
void sub_00000001405FED20(Owner_1405FED20* pThis, IObject_1405FED20* pObject);   // 0x00000001405FED20
Widget* sub_0000000140156960();   // 0x0000000140156960
void sub_00000001406016E0(Handler_1406016E0* pThis, int nValue);   // 0x00000001406016E0
extern bool g_0000000141D2592C;   // 0x0000000141D2592C
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

inline void* HeldItem_1401A31B0(int nPlayer)
{
    ItemHolder_1401A31B0* pHolder = static_cast<ItemHolder_1401A31B0*>(sub_0000000140236970(sub_000000014006B290(nPlayer)));
    if (!pHolder)
        return nullptr;
    if (pHolder->nMagic != 0x1020304)
        return nullptr;
    return pHolder->pItem;
}

// 0x00000001401A31B0
void sub_00000001401A31B0(Widget* pPanel)
{
    g_0000000141D2592C = false;
    sub_00000001401A3900(pPanel, nullptr, nullptr);
    sub_00000001401A5170(pPanel, true);
    sub_0000000140133D30(HeldItem_1401A31B0(g_PlayerIndex));
    sub_00000001400909B0(11, 0);
    int nUnitId = g_0000000141DEBCEC;
    g_0000000141DEBC34 = 0;
    sub_000000014014DB10(nUnitId);
    sub_00000001400909B0(8, 0);
    {
        auto nEvent = sub_000000014005FAB0("lose", 0xaf63fe4c86022652ull);
        auto nTarget = sub_000000014005FAB0("layerInventoryPanelMessage", 0xaf640d4c86023fcfull);
        Event_1401A31B0 tClose;
        tClose.pData = nullptr;
        tClose.bOwned = true;
        tClose.nManager = nTarget;
        tClose.nEvent = nEvent;
        Send(&tClose);
    }
    if (g_0000000141DCF25F)
    {
        sub_00000001405FED20(static_cast<Owner_1405FED20*>(g_0000000141E076A8->group), reinterpret_cast<IObject_1405FED20*>(pPanel));
        Widget* pInventory = sub_0000000140156960();
        if (pInventory && pInventory->pTarget0x440)
            sub_00000001406016E0(pInventory->pTarget0x440, 3);
        Event_1401A31B0 tOverlay;
        CLOSE_PANEL(tOverlay, "ControllerOverlay");
    }
    for (Widget* pChild : *pPanel)
        if (pChild->active)
            pChild->OnDeactivate();
}
