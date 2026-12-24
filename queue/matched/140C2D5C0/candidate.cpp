// Each frame of the chronicle panel: opens the rewards panel when it was asked for, shows the background only without the
// controller's tabs, and passes the selected tab on.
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
struct Event_140C2D5C0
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
    virtual void Send(Event_140C2D5C0* pEvent);
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline void Send(Event_140C2D5C0* pEvent)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141998D18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel. The names' first letters are already in the hashes.
__forceinline void PanelEvent_140C2D5C0(Event_140C2D5C0& tEvent, const char* szEvent, unsigned long long nEventHash, const char* szPanel,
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
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_140C2D5C0(tEvent, "penPanel", 0xaf64024c86022d1eull, szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_140C2D5C0(tEvent, "losePanel", 0xaf63fe4c86022652ull, szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_140C2D5C0(tEvent, "nloadPanel", 0xaf64084c86023750ull, szPanel, sizeof(szPanel))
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

    char pad8[0x50 - 0x8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60
    char pad68[0x1A0 - 0x68];
    int nPage;                              // 0x1A0
    bool bOpenRewards;                      // 0x1A4

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
struct TabBar_140C2D5C0 : Widget
{
    char pad1B0[0x560 - 0x1B0];
    int nTabs;                              // 0x560
    char pad55C[0xB68 - 0x564];
    void* pTab;                             // 0xB68
    bool bTab;                              // 0xB70

    void* GetTab()
    {
        if (pTab && bTab)
            return pTab;
        return nullptr;
    }
};
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern unsigned char g_0000000141DEBB2D;   // 0x0000000141DEBB2D
extern bool g_0000000141DEBB2C;   // 0x0000000141DEBB2C
// 0x1405F7C10's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_1405F7C10 { namespace {
struct Entry_00000001405F7C10
{
    void* pVtbl;                    // 0x00
    const char* szName;             // 0x08
};

struct Vector_00000001405F7C10
{
    Entry_00000001405F7C10** pData; // 0x00
    unsigned long long nCount;      // 0x08
};

struct Object_00000001405F7C10
{
    char _unk0x00[0x58];
    Vector_00000001405F7C10 tEntries;   // 0x58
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

// 0x00000001405F7C10
__declspec(noinline) Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName)
{
    // non-original: a lambda around the code; the original probably inlined a helper here
    return [&]() -> Entry_00000001405F7C10*
    {
            Entry_00000001405F7C10** ppEntry = pObject->tEntries.pData;
            Entry_00000001405F7C10** ppEnd = ppEntry + pObject->tEntries.nCount;
            for (; ppEntry != ppEnd; ++ppEntry)
            {
                struct { Entry_00000001405F7C10* p; } tEntry = { *ppEntry };
                if (IsSameName(tEntry.p->szName, szName))
                    return tEntry.p;
            }
            return nullptr;
    }();
}
} }
inline Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName)
{
    return reinterpret_cast<Widget*>(callee_1405F7C10::sub_00000001405F7C10(reinterpret_cast<callee_1405F7C10::Object_00000001405F7C10*>(pRoot), szName));
}
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
Widget* sub_0000000140C2E410();   // 0x0000000140C2E410
void sub_0000000140C57330(Widget* pWidget, int nMode);   // 0x0000000140C57330
void sub_0000000140C2D480(Widget* pPanel);   // 0x0000000140C2D480
struct Object_140C48680;
void sub_0000000140C8EE70(Object_140C48680* pObject);   // 0x0000000140C8EE70
WidgetType* sub_00000001405F8B00();   // 0x00000001405F8B00
void sub_0000000140C2DD60(Widget* pPanel, void* pTab);   // 0x0000000140C2DD60

// Whether a widget's type is, or derives from, the wanted one.
inline Widget* As_140C2D5C0(Widget* pWidget, WidgetType* pWanted)
{
    for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return pWidget;
    }
    return nullptr;
}

// 0x0000000140C2D5C0
void sub_0000000140C2D5C0(Widget* pPanel)
{
    if (!g_0000000141DCF25F)
    {
        if (pPanel->bOpenRewards)
        {
            Event_140C2D5C0 tEvent;
            OPEN_PANEL(tEvent, "ChronicleRewardsPanel");
        }
    }
    else
    {
        g_0000000141DEBB2D = 0;
        g_0000000141DEBB2C = false;
        pPanel->bOpenRewards = false;
    }
    Widget* pBackground = UI_FindDescendantByName(pPanel, "Background");
    if (pBackground)
    {
        bool bShow;
        Widget* pSwitcher;
        if (g_0000000141E076A8 && (pSwitcher = sub_0000000140620140(g_0000000141E076A8, "UISwitcher")) && pSwitcher->visible)
            bShow = false;
        else
            bShow = true;
        pBackground->SetVisible(bShow);
        pBackground->SetEnabled(bShow);
    }
    Widget* pMain = sub_0000000140C2E410();
    if (pMain)
        sub_0000000140C57330(pMain, 0);
    sub_0000000140C2D480(pPanel);
    sub_0000000140C8EE70(reinterpret_cast<Object_140C48680*>(pPanel));
    if (pPanel->nPage != 3)
        return;
    Widget* pChild = UI_FindDescendantByName(pPanel, "ChronicleTabs");
    if (!pChild)
        return;
    TabBar_140C2D5C0* pTabs = static_cast<TabBar_140C2D5C0*>(As_140C2D5C0(pChild, sub_00000001405F8B00()));
    if (pTabs && pTabs->nTabs > 0)
        sub_0000000140C2DD60(pPanel, pTabs->GetTab());
}
