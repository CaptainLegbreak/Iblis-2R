// Each frame of the chronicle panel: opens the rewards panel when it was asked for, shows the background only without the
// controller's tabs, and passes the selected tab on.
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
struct Event_140CA9130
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
    virtual void Send(Event_140CA9130* pEvent);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline void Send(Event_140CA9130* pEvent)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141A87F18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel. The names' first letters are already in the hashes.
__forceinline void PanelEvent_140CA9130(Event_140CA9130& tEvent, const char* szEvent, unsigned long long nEventHash, const char* szPanel,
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
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_140CA9130(tEvent, "penPanel", 0xaf64024c86022d1eull, szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_140CA9130(tEvent, "losePanel", 0xaf63fe4c86022652ull, szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_140CA9130(tEvent, "nloadPanel", 0xaf64084c86023750ull, szPanel, sizeof(szPanel))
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
    char pad68[0x1A8 - 0x68];
    int nPage;                              // 0x1A8
    bool bOpenRewards;                      // 0x1AC

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
struct TabBar_140CA9130 : Widget
{
    char pad1B0[0x558 - 0x1B0];
    int nTabs;                              // 0x558
    char pad55C[0xB60 - 0x55C];
    void* pTab;                             // 0xB60
    bool bTab;                              // 0xB68

    void* GetTab()
    {
        if (pTab && bTab)
            return pTab;
        return nullptr;
    }
};
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern unsigned char g_0000000141EDADCD;   // 0x0000000141EDADCD
extern bool g_0000000141EDADCC;   // 0x0000000141EDADCC
// 0x140667550's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140667550 { namespace {
struct Entry_0000000140667550
{
    void* pVtbl;                    // 0x00
    const char* szName;             // 0x08
};

struct Vector_0000000140667550
{
    Entry_0000000140667550** pData; // 0x00
    unsigned long long nCount;      // 0x08
};

struct Object_0000000140667550
{
    char _unk0x00[0x58];
    Vector_0000000140667550 tEntries;   // 0x58
};

inline bool IsSameName(const char* szLeft, const char* szRight)
{
    int nLeft = (unsigned char)*szLeft++;
    unsigned char cRight = (unsigned char)*szRight++;
    int nRight = cRight;
    while (nLeft)
    {
        if (nLeft != nRight)
            return false;
        char cLeft = *szLeft++;
        nLeft = (unsigned char)cLeft;
        nRight = (unsigned char)*szRight++;
    }
    return nLeft == nRight;
}

// 0x0000000140667550
__declspec(noinline) Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName)
{
    // non-original: a lambda around the code; the original probably inlined a helper here
    return [&]() -> Entry_0000000140667550*
    {
            Entry_0000000140667550** ppEntry = pObject->tEntries.pData;
            Entry_0000000140667550** ppEnd = ppEntry + pObject->tEntries.nCount;
            for (; ppEntry != ppEnd; ++ppEntry)
            {
                struct { Entry_0000000140667550* p; } tEntry = { *ppEntry };
                if (IsSameName(tEntry.p->szName, szName))
                    return tEntry.p;
            }
            return nullptr;
    }();
}
} }
inline Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName)
{
    return reinterpret_cast<Widget*>(callee_140667550::sub_0000000140667550(reinterpret_cast<callee_140667550::Object_0000000140667550*>(pRoot), szName));
}
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
Widget* sub_0000000140CAA000();   // 0x0000000140CAA000
void sub_0000000140CD25B0(Widget* pWidget, int nMode);   // 0x0000000140CD25B0
void sub_0000000140CA8FF0(Widget* pPanel);   // 0x0000000140CA8FF0
struct Object_140CC3770;
void sub_0000000140D118B0(Object_140CC3770* pObject);   // 0x0000000140D118B0
WidgetType* sub_0000000140668440();   // 0x0000000140668440
void sub_0000000140CA98D0(Widget* pPanel, void* pTab);   // 0x0000000140CA98D0

// Whether a widget's type is, or derives from, the wanted one.
inline Widget* As_140CA9130(Widget* pWidget, WidgetType* pWanted)
{
    for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return pWidget;
    }
    return nullptr;
}

// 0x0000000140CA9130
void sub_0000000140CA9130(Widget* pPanel)
{
    if (!g_0000000141EBE4B7)
    {
        if (pPanel->bOpenRewards)
        {
            Event_140CA9130 tEvent;
            OPEN_PANEL(tEvent, "ChronicleRewardsPanel");
        }
    }
    else
    {
        g_0000000141EDADCD = 0;
        g_0000000141EDADCC = false;
        pPanel->bOpenRewards = false;
    }
    Widget* pBackground = UI_FindDescendantByName(pPanel, "Background");
    if (pBackground)
    {
        bool bShow;
        Widget* pSwitcher;
        if (g_0000000141EF6910 && (pSwitcher = sub_000000014068FC60(g_0000000141EF6910, "UISwitcher")) && pSwitcher->visible)
            bShow = false;
        else
            bShow = true;
        pBackground->SetVisible(bShow);
        pBackground->SetEnabled(bShow);
    }
    Widget* pMain = sub_0000000140CAA000();
    if (pMain)
        sub_0000000140CD25B0(pMain, 0);
    sub_0000000140CA8FF0(pPanel);
    sub_0000000140D118B0(reinterpret_cast<Object_140CC3770*>(pPanel));
    if (pPanel->nPage != 3)
        return;
    Widget* pChild = UI_FindDescendantByName(pPanel, "ChronicleTabs");
    if (!pChild)
        return;
    TabBar_140CA9130* pTabs = static_cast<TabBar_140CA9130*>(As_140CA9130(pChild, sub_0000000140668440()));
    if (pTabs && pTabs->nTabs > 0)
        sub_0000000140CA98D0(pPanel, pTabs->GetTab());
}
