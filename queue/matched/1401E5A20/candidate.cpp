// A panel over the inventory closes: resets its grid and tabs, lets the held things go, tells the inventory and drops the
// controller's overlay.
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct Event_1401E5A20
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
    virtual void Send(Event_1401E5A20* pEvent);

    char pad08[0xB8 - 8];
    bool pending;                           // 0xB8
    char padB9[0xD0 - 0xB9];
    void* group;                            // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline void Send(Event_1401E5A20* pEvent)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141A87F18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel. The names' first letters are already in the hashes.
__forceinline void PanelEvent_1401E5A20(Event_1401E5A20& tEvent, const char* szEvent, unsigned long long nEventHash, const char* szPanel,
                                unsigned long long nSize)
{
    auto nEvent = sub_00000001400649B0(szEvent, nEventHash);
    auto nManager = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
    tEvent.pData = nullptr;
    tEvent.bOwned = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szPanel, nSize);
    tEvent.bOwned = true;
    Send(&tEvent);
}
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_1401E5A20(tEvent, "penPanel", 0xaf64024c86022d1eull, szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_1401E5A20(tEvent, "losePanel", 0xaf63fe4c86022652ull, szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_1401E5A20(tEvent, "nloadPanel", 0xaf64084c86023750ull, szPanel, sizeof(szPanel))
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
    struct Handler_140670F90* pTarget0x440; // 0x440

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
struct Unit;
struct ItemHolder_1401E5A20
{
    unsigned int nMagic;                    // 0x00
    char pad04[0x40 - 4];
    void* pItem;                            // 0x40
};
struct Layout_1401E6190;
void sub_00000001401E6190(Widget* pRoot, const Layout_1401E6190* pLayout, void* pSource);   // 0x00000001401E6190
void sub_00000001401E75E0(Widget* pPanel, bool bClear);   // 0x00000001401E75E0
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void* sub_000000014027D6D0(Unit* pUnit);   // 0x000000014027D6D0
void sub_000000014015F290(void* pNew);   // 0x000000014015F290
void sub_00000001400A1070(int nPanel, int nMode);   // 0x00000001400A1070
void sub_000000014017FEB0(int nUnitId);   // 0x000000014017FEB0
struct Owner_14065D120;
struct IObject_14065D120;
void sub_000000014065D120(Owner_14065D120* pThis, IObject_14065D120* pObject);   // 0x000000014065D120
Widget* sub_000000014018B0C0();   // 0x000000014018B0C0
void sub_0000000140670F90(Handler_140670F90* pThis, int nValue);   // 0x0000000140670F90
extern bool g_0000000141E14BAC;   // 0x0000000141E14BAC
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern int g_0000000141EDAF5C;   // 0x0000000141EDAF5C
extern int g_0000000141EDAEA4;   // 0x0000000141EDAEA4
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

inline void* HeldItem_1401E5A20(int nPlayer)
{
    ItemHolder_1401E5A20* pHolder = static_cast<ItemHolder_1401E5A20*>(sub_000000014027D6D0(sub_0000000140073B10(nPlayer)));
    if (!pHolder)
        return nullptr;
    if (pHolder->nMagic != 0x1020304)
        return nullptr;
    return pHolder->pItem;
}

// 0x00000001401E5A20
void sub_00000001401E5A20(Widget* pPanel)
{
    g_0000000141E14BAC = false;
    sub_00000001401E6190(pPanel, nullptr, nullptr);
    sub_00000001401E75E0(pPanel, true);
    sub_000000014015F290(HeldItem_1401E5A20(g_PlayerIndex));
    sub_00000001400A1070(11, 0);
    int nUnitId = g_0000000141EDAF5C;
    g_0000000141EDAEA4 = 0;
    sub_000000014017FEB0(nUnitId);
    sub_00000001400A1070(8, 0);
    {
        auto nEvent = sub_00000001400649B0("lose", 0xaf63fe4c86022652ull);
        auto nTarget = sub_00000001400649B0("layerInventoryPanelMessage", 0xaf640d4c86023fcfull);
        Event_1401E5A20 tClose;
        tClose.pData = nullptr;
        tClose.bOwned = true;
        tClose.nManager = nTarget;
        tClose.nEvent = nEvent;
        Send(&tClose);
    }
    if (g_0000000141EBE4B7)
    {
        sub_000000014065D120(static_cast<Owner_14065D120*>(g_0000000141EF6910->group), reinterpret_cast<IObject_14065D120*>(pPanel));
        Widget* pInventory = sub_000000014018B0C0();
        if (pInventory && pInventory->pTarget0x440)
            sub_0000000140670F90(pInventory->pTarget0x440, 3);
        Event_1401E5A20 tOverlay;
        CLOSE_PANEL(tOverlay, "ControllerOverlay");
    }
    for (Widget* pChild : *pPanel)
        if (pChild->active)
            pChild->OnDeactivate();
}
