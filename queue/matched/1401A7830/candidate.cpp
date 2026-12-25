// A panel over the inventory closes: clears what it shows of a player, tells the inventory, drops the controller's overlay
// and resets the current context.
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
struct Event_1401A7830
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
    virtual void Send(Event_1401A7830* pEvent);

    char pad08[0xB8 - 8];
    bool pending;                           // 0xB8
    char padB9[0xD0 - 0xB9];
    void* group;                            // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline void Send(Event_1401A7830* pEvent)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141998D18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel. The names' first letters are already in the hashes.
__forceinline void PanelEvent_1401A7830(Event_1401A7830& tEvent, const char* szEvent, unsigned long long nEventHash, const char* szPanel,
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
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_1401A7830(tEvent, "penPanel", 0xaf64024c86022d1eull, szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_1401A7830(tEvent, "losePanel", 0xaf63fe4c86022652ull, szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_1401A7830(tEvent, "nloadPanel", 0xaf64084c86023750ull, szPanel, sizeof(szPanel))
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
void sub_00000001401A9750(Widget* root);   // 0x00000001401A9750
void sub_00000001401A7C50(Widget* root, Unit* pPlayer);   // 0x00000001401A7C50
void sub_00000001401A81D0(Widget* root, Unit* unit);   // 0x00000001401A81D0
struct Manager_C84210
{
    char pad0000[0x17F8];
    char tStream[8];                        // 0x17F8
};
Manager_C84210* sub_0000000140C088E0();   // 0x0000000140C088E0
struct Message_1406C66E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    char pad08[0x48 - 8];
    int n48;                                // 0x48
};
Message_1406C66E0* sub_000000014011F4F0(void* pStream);   // 0x000000014011F4F0
// iblis: differs the other declaration leaves out the argument it only passes through; this call sets it
struct Owner_1405FED20;
struct IObject_1405FED20;
void sub_00000001405FED20(IObject_1405FED20* pObject);   // 0x00000001405FED20
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

// 0x00000001401A7830
void sub_00000001401A7830(Widget* pPanel)
{
    sub_00000001401A9750(pPanel);
    sub_00000001401A7C50(pPanel, nullptr);
    sub_00000001401A81D0(pPanel, nullptr);
    {
        auto nEvent = sub_000000014005FAB0("lose", 0xaf63fe4c86022652ull);
        auto nTarget = sub_000000014005FAB0("layerInventoryPanelMessage", 0xaf640d4c86023fcfull);
        Event_1401A7830 tClose;
        tClose.pData = nullptr;
        tClose.bOwned = true;
        tClose.nManager = nTarget;
        tClose.nEvent = nEvent;
        Send(&tClose);
    }
    if (g_0000000141DCF25F)
    {
        sub_00000001405FED20(reinterpret_cast<IObject_1405FED20*>(pPanel));
        Event_1401A7830 tOverlay;
        CLOSE_PANEL(tOverlay, "ControllerOverlay");
    }
    Message_1406C66E0* pContext = sub_000000014011F4F0(sub_0000000140C088E0()->tStream);
    pContext->n48 = 0;
    pContext->Slot3();
    for (Widget* pChild : *pPanel)
        if (pChild->active)
            pChild->OnDeactivate();
}
