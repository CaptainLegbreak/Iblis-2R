unsigned long long sub_000000014005FAB0(const char* pText, unsigned long long nSeed);   // 0x000000014005FAB0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141998D18[];   // 0x0000000141998D18

struct Event_140CA2900
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    void* pHolder;                          // 0x10
    bool bValid;                            // 0x18
};

struct UITable_140CA2900
{
    void* apSlots[4];
    void (*pfnEmit)(struct UI* pUI, Event_140CA2900* pEvent);   // 0x20
};
struct UI
{
    UITable_140CA2900* table;
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Checkbox_140CA2900
{
    char unk0x00[0xB8];
    bool bChecked;                          // 0xB8
};

struct Owner_140CA2900
{
    char unk0x00[0x08];
    Checkbox_140CA2900** ppCheckbox;        // 0x08
    volatile unsigned char nState;          // 0x10
};

// Sets the socketed checkbox from the state, then tells the loot filter item panel to refresh it.
// 0x0000000140CA2900
void sub_0000000140CA2900(Owner_140CA2900* pThis)
{
    if (!pThis->ppCheckbox)
        return;
    unsigned char nState = pThis->nState;
    if (Checkbox_140CA2900* pCheckbox = *pThis->ppCheckbox)
        pCheckbox->bChecked = nState == 1;
    unsigned long long nAction = sub_000000014005FAB0("RefreshEthSocketedCheckbox" + 1, 0xaf640f4c86024335ull);
    unsigned long long nTarget = sub_000000014005FAB0("LootFilterItemPanelMessage" + 1, 0xaf64014c86022b6bull);
    UI* pUI = g_0000000141E076A8;
    Event_140CA2900 tEvent;
    tEvent.pHolder = nullptr;
    tEvent.bValid = true;
    tEvent.nTarget = nTarget;
    tEvent.nAction = nAction;
    if (pUI)
    {
        pUI->table->pfnEmit(pUI, &tEvent);
        if (tEvent.pHolder)
            reinterpret_cast<IAllocator_415AEB00*>(g_0000000141998D18)->Free(tEvent.pHolder);
    }
}
