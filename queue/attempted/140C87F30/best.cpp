// 0x0000000140C87F30  shows the "HUDMessagePanel" widget, hands this object to the UI screen when that flag is on, then refreshes every active entry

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
struct Panel_140C87F30
{
    char unk0x00[0x58];
    Entry_140C87F30** ppEntries;                // 0x58
    unsigned long long nEntries;                // 0x60
};

extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
struct Owner_1405FED20;
struct IObject_1405FED20;
void sub_00000001405FED20(Owner_1405FED20* pThis, IObject_1405FED20* pObject);   // 0x00000001405FED20

// 0x0000000140C87F30
void sub_0000000140C87F30(Panel_140C87F30* pPanel)
{
    if (g_0000000141E076A8)
    {
        Widget* pWidget = sub_0000000140620140(g_0000000141E076A8, "HUDMessagePanel");
        if (pWidget)
        {
            pWidget->SetVisible(true);
            pWidget->SetActive(true);
        }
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
