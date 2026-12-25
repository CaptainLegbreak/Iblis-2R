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
struct Event_140C58740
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
    virtual void Send(Event_140C58740* pEvent);

    char pad08[0xB8 - 8];
    bool pending;                           // 0xB8
    bool bEnabled;                          // 0xB9
    char padBA[0xD0 - 0xBA];
    void* group;                            // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline void Send(Event_140C58740* pEvent)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141998D18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel. The names' first letters are already in the hashes.
__forceinline void PanelEvent_140C58740(Event_140C58740& tEvent, const char* szEvent, unsigned long long nEventHash, const char* szPanel,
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
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_140C58740(tEvent, "penPanel", 0xaf64024c86022d1eull, szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_140C58740(tEvent, "losePanel", 0xaf63fe4c86022652ull, szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_140C58740(tEvent, "nloadPanel", 0xaf64084c86023750ull, szPanel, sizeof(szPanel))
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

extern float g_0000000141DEF328;   // 0x0000000141DEF328
extern bool g_0000000141E69BDC;   // 0x0000000141E69BDC
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
inline bool TextEnabled()
{
    auto ui = g_0000000141E076A8;
    if (ui)
        return ui->bEnabled;
    return g_0000000141DEF328 > 0.f;
}
void sub_0000000140130EC0(unsigned int nValue, bool bFlag);   // 0x0000000140130EC0
Widget* sub_0000000140C553D0();   // 0x0000000140C553D0
void sub_0000000140C75530(void* pPanel);   // 0x0000000140C75530
Widget* sub_0000000140156960();   // 0x0000000140156960
void sub_00000001406016E0(Handler_1406016E0* pThis, int nValue);   // 0x00000001406016E0

// The advanced stats panel's owner closes: takes its question and the on-screen keyboard away, lets the controller's
// buttons go, closes the advanced stats panel and then every active child.
// 0x0000000140C58740
void sub_0000000140C58740(Widget* pPanel)
{
    bool& bAsking = *reinterpret_cast<bool*>(reinterpret_cast<char*>(pPanel) + 0x248);
    if (bAsking)
    {
        {
            Event_140C58740 tModal;
            CLOSE_PANEL(tModal, "ConfirmationModal");
        }
        bAsking = false;
        sub_0000000140130EC0(1, true);
    }
    if (TextEnabled())
    {
        if (Widget* pKeyboard = sub_0000000140C553D0())
        {
            sub_0000000140C75530(pKeyboard);
            g_0000000141E69BDC = false;
        }
    }
    if (g_0000000141DCF25F)
    {
        Widget* pInventory = sub_0000000140156960();
        if (pInventory && pInventory->pTarget0x440)
        {
            Handler_1406016E0* pHandler = pInventory->pTarget0x440;
            sub_00000001406016E0(pHandler, 10);
            sub_00000001406016E0(pHandler, 0);
            sub_00000001406016E0(pHandler, 1);
            sub_00000001406016E0(pHandler, 4);
        }
    }
    {
        Event_140C58740 tStats;
        CLOSE_PANEL(tStats, "AdvancedStatsPanel");
    }
    for (Widget* pChild : *pPanel)
    {
        if (pChild->active)
            pChild->OnDeactivate();
    }
}
