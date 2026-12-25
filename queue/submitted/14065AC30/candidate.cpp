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
struct Event_14065AC30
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
    virtual void Send(Event_14065AC30* pEvent);

    char pad08[0xB8 - 8];
    bool pending;                           // 0xB8
    bool bEnabled;                          // 0xB9
    char padBA[0xD0 - 0xBA];
    void* group;                            // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline void Send(Event_14065AC30* pEvent)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141998D18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel. The names' first letters are already in the hashes.
__forceinline void PanelEvent_14065AC30(Event_14065AC30& tEvent, const char* szEvent, unsigned long long nEventHash, const char* szPanel,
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
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_14065AC30(tEvent, "penPanel", 0xaf64024c86022d1eull, szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_14065AC30(tEvent, "losePanel", 0xaf63fe4c86022652ull, szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_14065AC30(tEvent, "nloadPanel", 0xaf64084c86023750ull, szPanel, sizeof(szPanel))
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

extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct Object_140C4D2B0;
void sub_00000001405FECC0(Object_140C4D2B0* pObject);   // 0x00000001405FECC0
struct IObject_1405FED20;
void sub_00000001405FED20(IObject_1405FED20* pObject);   // 0x00000001405FED20

struct Panel_14065AC30 : Widget
{
    Widget*& Menu() { return *reinterpret_cast<Widget**>(reinterpret_cast<char*>(this) + 0x180); }
};

// The friends panel closes: takes its modal and its context menu away, lets go of the entry a controller had opened, then
// closes every active child.
// 0x000000014065AC30
void sub_000000014065AC30(Panel_14065AC30* pPanel)
{
    {
        Event_14065AC30 tModal;
        CLOSE_PANEL(tModal, "AddFriendModal");
    }
    Event_14065AC30 tMenu;
    CLOSE_PANEL(tMenu, "ContextMenu");
    if (g_0000000141DCF25F)
    {
        if (pPanel->Menu() && pPanel->Menu()->active)
        {
            sub_00000001405FECC0(reinterpret_cast<Object_140C4D2B0*>(pPanel->Menu()));
            pPanel->Menu() = nullptr;
        }
    }
    sub_00000001405FED20(reinterpret_cast<IObject_1405FED20*>(pPanel));
    for (Widget* pChild : *pPanel)
    {
        if (pChild->active)
            pChild->OnDeactivate();
    }
}
