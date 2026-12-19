// 0x0000000140D0A410  shows the "HUDMessagePanel" widget, hands this object to the UI screen when that flag is on, then refreshes every active entry

struct Widget
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void SetVisible(bool bVisible);     // 0x48
    virtual void SetActive(bool bActive);       // 0x50
};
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
struct Panel_140D0A410
{
    char unk0x00[0x58];
    Entry_140D0A410** ppEntries;                // 0x58
    unsigned long long nEntries;                // 0x60
};

extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
struct Owner_14065D120;
struct IObject_14065D120;
void sub_000000014065D120(Owner_14065D120* pThis, IObject_14065D120* pObject);   // 0x000000014065D120

// 0x0000000140D0A410
void sub_0000000140D0A410(Panel_140D0A410* pPanel)
{
    if (g_0000000141EF6910)
    {
        Widget* pWidget = sub_000000014068FC60(g_0000000141EF6910, "HUDMessagePanel");
        if (pWidget)
        {
            pWidget->SetVisible(true);
            pWidget->SetActive(true);
        }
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
