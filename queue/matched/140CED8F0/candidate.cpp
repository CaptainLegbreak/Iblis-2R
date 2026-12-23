// The advanced statistics panel closes: empties its grids, drops itself, and with a controller tells the inventory.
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
struct Event_140CED8F0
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
    virtual void Send(Event_140CED8F0* pEvent);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline void Send(Event_140CED8F0* pEvent)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141A87F18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel.
__forceinline void PanelEvent_140CED8F0(Event_140CED8F0& tEvent, const char* szEvent, const char* szPanel,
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
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_140CED8F0(tEvent, "OpenPanel", szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_140CED8F0(tEvent, "ClosePanel", szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_140CED8F0(tEvent, "UnloadPanel", szPanel, sizeof(szPanel))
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
    struct Handler_140670F90* pTarget0x440; // 0x440

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
struct Grid_140CED8F0 : Widget
{
    char pad448[0x5C4 - 0x448];
    int nColumns;                           // 0x5C4
    int nRows;                              // 0x5C8
    char pad5CC[4];
    void* pSource;                          // 0x5D0
};
struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_00000001401F2B80();   // 0x00000001401F2B80
Widget* sub_000000014018B0C0();   // 0x000000014018B0C0
void sub_0000000140670F90(Handler_140670F90* pThis, int nValue);   // 0x0000000140670F90
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

// Whether a widget's type is, or derives from, the wanted one.
inline Widget* As_140CED8F0(Widget* pWidget, WidgetType* pWanted)
{
    for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return pWidget;
    }
    return nullptr;
}

// 0x0000000140CED8F0
void sub_0000000140CED8F0(Widget* pPanel)
{
    for (Widget* pChild : *pPanel)
    {
        if (!pChild)
            continue;
        Grid_140CED8F0* pGrid = static_cast<Grid_140CED8F0*>(As_140CED8F0(pChild, reinterpret_cast<WidgetType*>(sub_00000001401F2B80())));
        if (pGrid)
        {
            pGrid->nColumns = -1;
            pGrid->nRows = 6;
            pGrid->pSource = nullptr;
        }
    }
    Event_140CED8F0 tEvent;
    CLOSE_PANEL(tEvent, "AdvancedStatsPanel");
    if (g_0000000141EBE4B7)
    {
        auto nEvent = HashName("Close");
        auto nTarget = HashName("PlayerInventoryPanelMessage");
        Event_140CED8F0 tClose;
        tClose.pData = nullptr;
        tClose.bOwned = true;
        tClose.nManager = nTarget;
        tClose.nEvent = nEvent;
        Send(&tClose);
        Widget* pInventory = sub_000000014018B0C0();
        if (pInventory && pInventory->pTarget0x440)
            sub_0000000140670F90(pInventory->pTarget0x440, 10);
    }
    for (Widget* pChild : *pPanel)
        if (pChild->active)
            pChild->OnDeactivate();
}
