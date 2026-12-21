unsigned long long sub_00000001400649B0(const char* pText, unsigned long long nSeed);   // 0x00000001400649B0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Event_140D25510
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    void* pHolder;                          // 0x10
    bool bValid;                            // 0x18
};

struct UITable_140D25510
{
    void* apSlots[4];
    void (*pfnEmit)(struct UI* pUI, Event_140D25510* pEvent);   // 0x20
};
struct UI
{
    UITable_140D25510* table;
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Checkbox_140D25510
{
    char unk0x00[0xB8];
    bool bChecked;                          // 0xB8
};

struct Owner_140D25510
{
    char unk0x00[0x08];
    Checkbox_140D25510** ppCheckbox;        // 0x08
    volatile unsigned char nState;          // 0x10
};

// Sets the socketed checkbox from the state, then tells the loot filter item panel to refresh it.
// 0x0000000140D25510
void sub_0000000140D25510(Owner_140D25510* pThis)
{
    if (!pThis->ppCheckbox)
        return;
    unsigned char nState = pThis->nState;
    if (Checkbox_140D25510* pCheckbox = *pThis->ppCheckbox)
        pCheckbox->bChecked = nState == 1;
    unsigned long long nAction = sub_00000001400649B0("RefreshEthSocketedCheckbox" + 1, 0xaf640f4c86024335ull);
    unsigned long long nTarget = sub_00000001400649B0("LootFilterItemPanelMessage" + 1, 0xaf64014c86022b6bull);
    UI* pUI = g_0000000141EF6910;
    Event_140D25510 tEvent;
    tEvent.pHolder = nullptr;
    tEvent.bValid = true;
    tEvent.nTarget = nTarget;
    tEvent.nAction = nAction;
    if (pUI)
    {
        pUI->table->pfnEmit(pUI, &tEvent);
        if (tEvent.pHolder)
            reinterpret_cast<IAllocator_415AEB00*>(g_0000000141A87F18)->Free(tEvent.pHolder);
    }
}
