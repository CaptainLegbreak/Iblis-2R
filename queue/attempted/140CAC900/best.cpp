
struct Owner_1405FED20;
struct UI
{
    char unk0x00[0xD0];
    Owner_1405FED20* group;                     // 0xD0
};
struct Entry_140C87F30
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void Refresh();                     // 0x38
    char unk0x08[0x50 - 0x08];
    bool bActive;                               // 0x50
};
struct Panel_140CAC900
{
    char unk0x000[0x58];
    Entry_140C87F30** ppEntries;                // 0x58
    unsigned long long nEntries;                // 0x60
    char unk0x068[0x378 - 0x68];
    void* pFirstSound;                          // 0x378
    void* pSecondSound;                         // 0x380
};

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
void sub_0000000140BA94C0(void* pPlayer, void* pSound);   // 0x0000000140BA94C0

extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct Owner_1405FED20;
struct IObject_1405FED20;
void sub_00000001405FED20(Owner_1405FED20* pThis, IObject_1405FED20* pObject);   // 0x00000001405FED20

// Stops the panel's two sounds (through the manager's player at +0x545490), hands the panel to the UI group when that
// flag is on, then refreshes every active entry.
// 0x0000000140CAC900
void sub_0000000140CAC900(Panel_140CAC900* pPanel)
{
    if (void* pSound = pPanel->pFirstSound)
    {
        sub_0000000140BA94C0((char*)sub_0000000140B8B7B0() + 0x545490, pSound);
        pPanel->pFirstSound = nullptr;
    }
    if (void* pSound = pPanel->pSecondSound)
    {
        sub_0000000140BA94C0((char*)sub_0000000140B8B7B0() + 0x545490, pSound);
        pPanel->pSecondSound = nullptr;
    }
    if (g_0000000141DCF25F)
        sub_00000001405FED20(g_0000000141E076A8->group, reinterpret_cast<IObject_1405FED20*>(pPanel));
    Entry_140C87F30** ppEnd = pPanel->ppEntries + pPanel->nEntries;
    for (Entry_140C87F30** ppEntry = pPanel->ppEntries; ppEntry != ppEnd; ++ppEntry)
    {
        if ((*ppEntry)->bActive)
            (*ppEntry)->Refresh();
    }
}
