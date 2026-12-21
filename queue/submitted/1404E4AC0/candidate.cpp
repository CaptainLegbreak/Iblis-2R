// Unless the flag at g_0000000141EBE4B7 is set, resets the "ConfirmLegend" and "DismissLegend" children of the
// panel (virtual slots 10 and 9 with false), then runs sub_0000000140675870 on the panel.
struct Widget
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9(bool bValue) = 0;
    virtual void slot10(bool bValue) = 0;
};

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
Widget* UI_FindDescendantByName(Widget*, const char*);   // 0x0000000140667600
void sub_0000000140675870(Widget* pWidget);   // 0x0000000140675870
// iblis: differs the panel is passed on in rcx (the original tail-jumps with rcx = the panel)

// 0x00000001404E4AC0
void sub_00000001404E4AC0(Widget* pPanel)
{
    if (!g_0000000141EBE4B7)
    {
        Widget* pConfirm = UI_FindDescendantByName(pPanel, "ConfirmLegend");
        if (pConfirm)
        {
            pConfirm->slot10(false);
            pConfirm->slot9(false);
        }
        Widget* pDismiss = UI_FindDescendantByName(pPanel, "DismissLegend");
        if (pDismiss)
        {
            pDismiss->slot10(false);
            pDismiss->slot9(false);
        }
    }
    sub_0000000140675870(pPanel);
}
