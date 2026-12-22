
struct Owner_14065D120;
struct UI
{
    char unk0x00[0xD0];
    Owner_14065D120* group;                     // 0xD0
};
struct Entry_140D0A410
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
struct Panel_140D2F750
{
    char unk0x000[0x58];
    Entry_140D0A410** ppEntries;                // 0x58
    unsigned long long nEntries;                // 0x60
    char unk0x068[0x378 - 0x68];
    void* pFirstSound;                          // 0x378
    void* pSecondSound;                         // 0x380
};

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void sub_0000000140C24190(void* pPlayer, void* pSound);   // 0x0000000140C24190

extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
struct Owner_14065D120;
struct IObject_14065D120;
void sub_000000014065D120(Owner_14065D120* pThis, IObject_14065D120* pObject);   // 0x000000014065D120

// Stops the panel's two sounds (through the manager's player at +0x545490), hands the panel to the UI group when that
// flag is on, then refreshes every active entry.
// 0x0000000140D2F750
void sub_0000000140D2F750(Panel_140D2F750* pPanel)
{
    if (void* pSound = pPanel->pFirstSound)
    {
        sub_0000000140C24190((char*)sub_0000000140C062C0() + 0x545490, pSound);
        pPanel->pFirstSound = nullptr;
    }
    if (void* pSound = pPanel->pSecondSound)
    {
        sub_0000000140C24190((char*)sub_0000000140C062C0() + 0x545490, pSound);
        pPanel->pSecondSound = nullptr;
    }
    if (g_0000000141EBE4B7)
        sub_000000014065D120(g_0000000141EF6910->group, reinterpret_cast<IObject_14065D120*>(pPanel));
    Entry_140D0A410** ppEnd = pPanel->ppEntries + pPanel->nEntries;
    for (Entry_140D0A410** ppEntry = pPanel->ppEntries; ppEntry != ppEnd; ++ppEntry)
    {
        if ((*ppEntry)->bActive)
            (*ppEntry)->Refresh();
    }
}
