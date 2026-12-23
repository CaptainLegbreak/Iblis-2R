// The switcher panel's messages: closing it, the controller's buttons that step through the panels, and choosing one.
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
struct Event_1401EFF10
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
    virtual void Send(Event_1401EFF10* pEvent);

    char pad08[0xB8 - 8];
    bool pending;                           // 0xB8
    char padB9[0xD0 - 0xB9];
    struct Group_1401EFF10* group;                  // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline void Send(Event_1401EFF10* pEvent)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141A87F18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel.
__forceinline void PanelEvent_1401EFF10(Event_1401EFF10& tEvent, const char* szEvent, const char* szPanel,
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
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_1401EFF10(tEvent, "OpenPanel", szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_1401EFF10(tEvent, "ClosePanel", szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_1401EFF10(tEvent, "UnloadPanel", szPanel, sizeof(szPanel))
struct Widget;
struct Group_1401EFF10
{
    char pad00[0x170];
    Widget* pActive;                        // 0x170
    char pad178[0x180 - 0x178];
    char tSelection[0x18];                  // 0x180
    Widget* pShown;                         // 0x198
    char pad1A0[0x1A8 - 0x1A0];
    bool bEnabled;                          // 0x1A8
};
struct Widget
{
    char pad00[0x160];
    void* handle;                           // 0x160
    int aPanels[8];                         // 0x168
    int nPanels;                            // 0x188
    char pad18C[0x1B8 - 0x18C];
    int nSelected;                          // 0x1B8
};
struct Input_1401EFF10
{
    char pad00[0x10];
    int nButton;                            // 0x10
    char pad14[0x18 - 0x14];
    bool bRepeat;                           // 0x18
};
int sub_000000014015FE80();   // 0x000000014015FE80
struct Owner_1401F01A0;
void sub_00000001401F0220(Owner_1401F01A0* pOwner, int nValue, bool bNow);   // 0x00000001401F0220
const char* sub_00000001400A0720(int nPanel);   // 0x00000001400A0720
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
struct Widget_14066E520;
struct Screen_14066E520;
Widget_14066E520* sub_000000014066E520(Screen_14066E520* pThis);   // 0x000000014066E520
struct Registry;
struct SelectionWidget_14065D670;
void sub_000000014065D670(Registry* p, SelectionWidget_14065D670* active, SelectionWidget_14065D670* related);   // 0x000000014065D670
void sub_00000001406678E0(Widget* panel, void* event);   // 0x00000001406678E0

// 0x00000001401EFF10
void sub_00000001401EFF10(Widget* pPanel, Event_1401EFF10* pEvent)
{
    Input_1401EFF10* pInput = static_cast<Input_1401EFF10*>(pEvent->pData);
    if (pEvent->nEvent == HashName("ControllerActionBegin")
        && !(g_0000000141EF6910 && g_0000000141EF6910->pending))
    {
        bool bEnabled = g_0000000141EF6910->group->bEnabled;
        switch (pInput->nButton)
        {
        case 9:
        case 23:
            if (sub_000000014015FE80() != 5 && !pInput->bRepeat)
            {
                Event_1401EFF10 tEvent;
                CLOSE_PANEL(tEvent, "UISwitcher");
                goto handled;
            }
            break;
        case 20:
            if (!bEnabled && !pInput->bRepeat)
            {
                int nNext = pPanel->nSelected < pPanel->nPanels ? pPanel->nSelected + 1 : 0;
                sub_00000001401F0220(reinterpret_cast<Owner_1401F01A0*>(pPanel), nNext, true);
                goto handled;
            }
            break;
        case 19:
            if (!bEnabled && !pInput->bRepeat)
            {
                int nSelected = pPanel->nSelected;
                if (nSelected <= 0)
                    nSelected = pPanel->nPanels;
                sub_00000001401F0220(reinterpret_cast<Owner_1401F01A0*>(pPanel), nSelected - 1, false);
                goto handled;
            }
            break;
        }
    }
    else if (pEvent->nEvent == HashName("LeftMouseButtonDown")
        && !(g_0000000141EF6910 && g_0000000141EF6910->pending))
    {
        if (pPanel->nSelected != -1 && g_0000000141EF6910)
        {
            const char* szName = sub_00000001400A0720(pPanel->aPanels[pPanel->nSelected]);
            Widget* pTarget = sub_000000014068FC60(g_0000000141EF6910, szName);
            if (pTarget)
            {
                Group_1401EFF10* pGroup = g_0000000141EF6910->group;
                if (pGroup->pActive == pTarget)
                {
                    void* pHandle = pTarget->handle;
                    if (!pHandle)
                        pHandle = sub_000000014066E520(reinterpret_cast<Screen_14066E520*>(pTarget));
                    pTarget->handle = pHandle;
                    sub_000000014065D670(reinterpret_cast<Registry*>(pGroup->tSelection), reinterpret_cast<SelectionWidget_14065D670*>(pTarget),
                                         static_cast<SelectionWidget_14065D670*>(pHandle));
                    pGroup->pShown = pTarget;
                }
            }
        }
    }
    sub_00000001406678E0(pPanel, pEvent);
    return;
handled:
    if (g_0000000141EF6910)
        g_0000000141EF6910->pending = true;
}
