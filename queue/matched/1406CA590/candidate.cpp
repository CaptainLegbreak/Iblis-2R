// The friends panel closes: its two dialogs first, then its selection, its children and itself.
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
struct Event_1406CA590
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
    virtual void Send(Event_1406CA590* pEvent);

    char pad08[0xB8 - 8];
    bool pending;                           // 0xB8
    char padB9[0xD0 - 0xB9];
    void* group;                            // 0xD0
    char padD8[0xD9 - 0xD8];
    bool bD9;                               // 0xD9
};
static UI* g_0000000141EF6910;   // 0x0000000141EF6910
// non-original: gives it a writer, as the program has one; the link step saw which calls here leave it alone
void SetEF6910_1406CA590(UI* x) { g_0000000141EF6910 = x; }

inline void Send(Event_1406CA590* pEvent)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141A87F18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel.
__forceinline void PanelEvent_1406CA590(Event_1406CA590& tEvent, const char* szEvent, const char* szPanel,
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
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_1406CA590(tEvent, "OpenPanel", szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_1406CA590(tEvent, "ClosePanel", szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_1406CA590(tEvent, "UnloadPanel", szPanel, sizeof(szPanel))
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

    const char* name;                       // 0x08
    char pad10[0x50 - 0x10];
    bool active;                            // 0x50
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
struct Owner_14065D120;
struct IObject_14065D120;
void sub_000000014065D120(Owner_14065D120* pThis, IObject_14065D120* pObject);   // 0x000000014065D120
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
struct Object_140CC84C0;
void sub_000000014066E600(Object_140CC84C0* pObject);   // 0x000000014066E600
struct Panel_1406CA590 : Widget
{
    char pad68[0x180 - 0x68];
    Widget* pMenu;                          // 0x180
};
extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)

// 0x00000001406CA590
void sub_00000001406CA590(Panel_1406CA590* pPanel)
{
    {
        Event_1406CA590 tEvent;
        CLOSE_PANEL(tEvent, "AddFriendModal");
    }
    Event_1406CA590 tMenu;
    CLOSE_PANEL(tMenu, "ContextMenu");
    if (g_0000000141EBE4B7 && pPanel->pMenu && pPanel->pMenu->active)
    {
        sub_000000014066E600(reinterpret_cast<Object_140CC84C0*>(pPanel->pMenu));
        pPanel->pMenu = nullptr;
    }
    sub_000000014065D120(static_cast<Owner_14065D120*>(g_0000000141EF6910->group), reinterpret_cast<IObject_14065D120*>(pPanel));
    for (Widget* pChild : *pPanel)
        if (pChild->active)
            pChild->OnDeactivate();
    {
        auto nEvent = HashName("UnloadPanel");
        auto nManager = HashName("PanelManager");
        const char* szName = pPanel->name;
        Event_1406CA590 tEvent;
        tEvent.pData = nullptr;
        tEvent.bOwned = true;
        tEvent.nManager = nManager;
        tEvent.nEvent = nEvent;
        if (szName)
        {
            sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szName, strlen(szName) + 1);
            tEvent.bOwned = true;
        }
        Send(&tEvent);
    }
}
