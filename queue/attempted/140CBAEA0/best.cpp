// A loot filter panel closes: gives the focus back, lets the input go, tells its children, and unloads the four panels that
// belong to it.
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};
void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
struct Initializer_140CBAEA0
{
    Initializer_140CBAEA0()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};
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
struct Event_140CBAEA0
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
    virtual void Send(Event_140CBAEA0* pEvent);

    char pad08[0xD0 - 8];
    void* group;                            // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline void Send(Event_140CBAEA0* pEvent)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141A87F18)->Free(pEvent->pData);
}

__forceinline void ClosePanel_140CBAEA0(Event_140CBAEA0& tEvent, const char* szPanel, unsigned long long nSize)
{
    auto nEvent = sub_00000001400649B0("nloadPanel", 0xaf64084c86023750ull);
    auto nManager = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
    tEvent.pData = nullptr;
    tEvent.bOwned = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szPanel, nSize);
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
struct Panel_140CBBC90;
const char* sub_0000000140CBBAD0(Panel_140CBBC90* pThis, int nPanel);   // 0x0000000140CBBAD0
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
void sub_0000000140CBBD80(Panel_140CBBC90* pThis);   // 0x0000000140CBBD80
Widget* sub_0000000140CAA000();   // 0x0000000140CAA000
void sub_0000000140CD25B0(Widget* pWidget, bool bMode);   // 0x0000000140CD25B0
// iblis: differs the caller sets only dl
struct Object_140CC84C0;
void sub_000000014066E600(Object_140CC84C0* pObject);   // 0x000000014066E600
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern unsigned char g_0000000141EDADCD;   // 0x0000000141EDADCD
extern void* g_0000000141EDADD0;   // 0x0000000141EDADD0
// iblis: differs the place is handed on whole here, both its numbers in one register
void sub_000000014015FA50(void* p0);   // 0x000000014015FA50
void sub_000000014065CCD0(void* pGroup, bool bShow);   // 0x000000014065CCD0
void sub_000000014015BEE0(int nValue, bool bFlag);   // 0x000000014015BEE0
// iblis: differs the same object under the type this unit uses

// 0x0000000140CBAEA0
void sub_0000000140CBAEA0(Widget* pPanel)
{
    if (g_0000000141EBE4B7)
    {
        const char* szName = sub_0000000140CBBAD0(reinterpret_cast<Panel_140CBBC90*>(pPanel), pPanel->nPanel);
        if (g_0000000141EF6910)
        {
            Widget* pOther = sub_000000014068FC60(g_0000000141EF6910, szName);
            if (pOther)
                pOther->handle = nullptr;
        }
    }
    sub_0000000140CBBD80(reinterpret_cast<Panel_140CBBC90*>(pPanel));
    Widget* pMain = sub_0000000140CAA000();
    if (pMain)
    {
        sub_0000000140CD25B0(pMain, true);
        if (reinterpret_cast<bool*>(pMain)[0x51])
            sub_000000014066E600(reinterpret_cast<Object_140CC84C0*>(pMain));
    }
    if (g_0000000141EBE4B7)
    {
        g_0000000141EDADCD = 1;
        sub_000000014015FA50(g_0000000141EDADD0);
        sub_000000014065CCD0(g_0000000141EF6910->group, true);
    }
    if (pPanel->bHolding)
    {
        sub_000000014015BEE0(1, true);
        static Initializer_140CBAEA0 s_tInit;
        --*(int*)g_0000000141F8A0E0;
        pPanel->bHolding = false;
    }
    for (Widget* pChild : *pPanel)
        if (pChild->active)
            pChild->OnDeactivate();
    Event_140CBAEA0 tEvent1;
    ClosePanel_140CBAEA0(tEvent1, "LootFilterProfilePanel", 23);
    Event_140CBAEA0 tEvent2;
    ClosePanel_140CBAEA0(tEvent2, "LootFilterRuleDetailsPanel", 27);
    Event_140CBAEA0 tEvent3;
    ClosePanel_140CBAEA0(tEvent3, "LootFilterItemPanel", 20);
    Event_140CBAEA0 tEvent4;
    ClosePanel_140CBAEA0(tEvent4, "LootFilterOptionsPanel", 23);
}
