// A loot filter panel closes: gives the focus back, lets the input go, tells its children, and unloads the four panels that
// belong to it.
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
struct Slot_00000001415222E0
{
    char aData[0x1C8];
};
void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
struct Initializer_140C3FC50
{
    Initializer_140C3FC50()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};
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
struct Event_140C3FC50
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
    virtual void Send(Event_140C3FC50* pEvent);

    char pad08[0xD0 - 8];
    void* group;                            // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline void Send(Event_140C3FC50* pEvent)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141998D18)->Free(pEvent->pData);
}

__forceinline void ClosePanel_140C3FC50(Event_140C3FC50& tEvent, const char* szPanel, unsigned long long nSize)
{
    auto nEvent = sub_000000014005FAB0("nloadPanel", 0xaf64084c86023750ull);
    auto nManager = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
    tEvent.pData = nullptr;
    tEvent.bOwned = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szPanel, nSize);
    tEvent.bOwned = true;
    Send(&tEvent);
}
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
    char pad68[0x160 - 0x68];
    Widget* handle;                         // 0x160
    bool bHolding;                          // 0x168
    int nPanel;                             // 0x16C

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
struct Panel_140C409E0;
const char* sub_0000000140C40820(Panel_140C409E0* pThis, int nPanel);   // 0x0000000140C40820
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
void sub_0000000140C40AD0(Panel_140C409E0* pThis);   // 0x0000000140C40AD0
Widget* sub_0000000140C2E410();   // 0x0000000140C2E410
void sub_0000000140C57330(Widget* pWidget, bool bMode);   // 0x0000000140C57330
// iblis: differs the caller sets only dl
struct Object_140C4D2B0;
void sub_00000001405FECC0(Object_140C4D2B0* pObject);   // 0x00000001405FECC0
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern unsigned char g_0000000141DEBB2D;   // 0x0000000141DEBB2D
extern void* g_0000000141DEBB30;   // 0x0000000141DEBB30
// iblis: differs the place is handed on whole here, both its numbers in one register
void sub_0000000140133DD0(void* p0);   // 0x0000000140133DD0
void sub_00000001405ED370(void* pGroup, bool bShow);   // 0x00000001405ED370
void sub_0000000140130EC0(int nValue, bool bFlag);   // 0x0000000140130EC0
// iblis: differs the same object under the type this unit uses

// 0x0000000140C3FC50
void sub_0000000140C3FC50(Widget* pPanel)
{
    if (g_0000000141DCF25F)
    {
        const char* szName = sub_0000000140C40820(reinterpret_cast<Panel_140C409E0*>(pPanel), pPanel->nPanel);
        if (g_0000000141E076A8)
        {
            Widget* pOther = sub_0000000140620140(g_0000000141E076A8, szName);
            if (pOther)
                pOther->handle = nullptr;
        }
    }
    sub_0000000140C40AD0(reinterpret_cast<Panel_140C409E0*>(pPanel));
    Widget* pMain = sub_0000000140C2E410();
    if (pMain)
    {
        sub_0000000140C57330(pMain, true);
        if (reinterpret_cast<bool*>(pMain)[0x51])
            sub_00000001405FECC0(reinterpret_cast<Object_140C4D2B0*>(pMain));
    }
    if (g_0000000141DCF25F)
    {
        g_0000000141DEBB2D = 1;
        sub_0000000140133DD0(g_0000000141DEBB30);
        sub_00000001405ED370(g_0000000141E076A8->group, true);
    }
    if (pPanel->bHolding)
    {
        sub_0000000140130EC0(1, true);
        static Initializer_140C3FC50 s_tInit;
        --*(int*)g_0000000141E9ACD0;
        pPanel->bHolding = false;
    }
    for (Widget* pChild : *pPanel)
        if (pChild->active)
            pChild->OnDeactivate();
    Event_140C3FC50 tEvent1;
    ClosePanel_140C3FC50(tEvent1, "LootFilterProfilePanel", 23);
    Event_140C3FC50 tEvent2;
    ClosePanel_140C3FC50(tEvent2, "LootFilterRuleDetailsPanel", 27);
    Event_140C3FC50 tEvent3;
    ClosePanel_140C3FC50(tEvent3, "LootFilterItemPanel", 20);
    Event_140C3FC50 tEvent4;
    ClosePanel_140C3FC50(tEvent4, "LootFilterOptionsPanel", 23);
}
