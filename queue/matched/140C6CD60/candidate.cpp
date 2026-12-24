// The advanced statistics panel closes: empties its grids, drops itself, and with a controller tells the inventory.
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
struct Event_140C6CD60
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
    virtual void Send(Event_140C6CD60* pEvent);
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline void Send(Event_140C6CD60* pEvent)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141998D18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel.
__forceinline void PanelEvent_140C6CD60(Event_140C6CD60& tEvent, const char* szEvent, const char* szPanel,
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
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_140C6CD60(tEvent, "OpenPanel", szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_140C6CD60(tEvent, "ClosePanel", szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_140C6CD60(tEvent, "UnloadPanel", szPanel, sizeof(szPanel))
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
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
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60
    char pad68[0x440 - 0x68];
    struct Handler_1406016E0* pTarget0x440; // 0x440

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
struct Grid_140C6CD60 : Widget
{
    char pad448[0x5C4 - 0x448];
    int nColumns;                           // 0x5C4
    int nRows;                              // 0x5C8
    char pad5CC[4];
    void* pSource;                          // 0x5D0
};
struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_00000001401B0460();   // 0x00000001401B0460
Widget* sub_0000000140156960();   // 0x0000000140156960
void sub_00000001406016E0(Handler_1406016E0* pThis, int nValue);   // 0x00000001406016E0
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

// Whether a widget's type is, or derives from, the wanted one.
inline Widget* As_140C6CD60(Widget* pWidget, WidgetType* pWanted)
{
    for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return pWidget;
    }
    return nullptr;
}

// 0x0000000140C6CD60
void sub_0000000140C6CD60(Widget* pPanel)
{
    for (Widget* pChild : *pPanel)
    {
        if (!pChild)
            continue;
        Grid_140C6CD60* pGrid = static_cast<Grid_140C6CD60*>(As_140C6CD60(pChild, reinterpret_cast<WidgetType*>(sub_00000001401B0460())));
        if (pGrid)
        {
            pGrid->nColumns = -1;
            pGrid->nRows = 6;
            pGrid->pSource = nullptr;
        }
    }
    Event_140C6CD60 tEvent;
    CLOSE_PANEL(tEvent, "AdvancedStatsPanel");
    if (g_0000000141DCF25F)
    {
        auto nEvent = HashName("Close");
        auto nTarget = HashName("PlayerInventoryPanelMessage");
        Event_140C6CD60 tClose;
        tClose.pData = nullptr;
        tClose.bOwned = true;
        tClose.nManager = nTarget;
        tClose.nEvent = nEvent;
        Send(&tClose);
        Widget* pInventory = sub_0000000140156960();
        if (pInventory && pInventory->pTarget0x440)
            sub_00000001406016E0(pInventory->pTarget0x440, 10);
    }
    for (Widget* pChild : *pPanel)
        if (pChild->active)
            pChild->OnDeactivate();
}
