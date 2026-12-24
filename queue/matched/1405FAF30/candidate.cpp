struct Color_1405FAF30 { float r, g, b, a; };
struct D2UIWidgetStrc
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void SetVisible(bool bVisible);
    virtual void SetEnabled(bool bEnabled);

    char _unk0x08[0x88];                    // 0x08
    int nFrame;                             // 0x90
    float fAlpha;                           // 0x94
    char _unk0x98[0xBC - 0x98];             // 0x98
    Color_1405FAF30 tColor;                 // 0xBC
};
struct List_140155C80;
struct Widget;
void sub_00000001405FB0D0(List_140155C80* pList);   // 0x00000001405FB0D0
void sub_00000001405FADC0(Widget* pWidget, int nTab, int nFlags);   // 0x00000001405FADC0

struct TabBar_1405FB840
{
    char unk000[0x558];
    int nTabs;                              // 0x558
    char unk55C[0x664 - 0x55C];
    int anDisabledFrame[8];                 // 0x664
    char unk684[0x7E8 - 0x684];
    Color_1405FAF30 tDisabledColor;         // 0x7E8
    char unk7F8[0xDC4 - 0x7F8];
    int nSelected;                          // 0xDC4
    D2UIWidgetStrc* apTabs[8];              // 0xDC8
    D2UIWidgetStrc* apLabels[8];            // 0xE08
    D2UIWidgetStrc* apBadges[8];            // 0xE48
    bool abTabVisible[8];                   // 0xE88
    bool abBadgeVisible[8];                 // 0xE90

    void UpdateHints();   // 0x00000001405FB840
    __forceinline int FindVisibleTab(int nTab, bool bForward) const
    {
        if (abTabVisible[nTab])
            return nTab;
        for (int i = 1; i < nTabs; ++i)
        {
            const int nStep = bForward ? i : -i;
            int nNext = (nTab + nStep) % nTabs;
            if (nNext < 0)
                nNext += nTabs;
            if (abTabVisible[nNext])
                return nNext;
        }
        return nTab;
    }
    void sub_00000001405FAF30(int nTab, bool bVisible);
};

// Shows or hides a tab with its label and badge; when the shown tab was the current one and is hidden, moves on to the
// next tab that shows.
// 0x00000001405FAF30
void TabBar_1405FB840::sub_00000001405FAF30(int nTab, bool bVisible)
{
    if (abTabVisible[nTab] == bVisible)
        return;
    abTabVisible[nTab] = bVisible;
    apTabs[nTab]->SetVisible(bVisible);
    apLabels[nTab]->SetVisible(bVisible);
    if (!bVisible && anDisabledFrame[nTab] != -1)
    {
        apTabs[nTab]->nFrame = anDisabledFrame[nTab];
        apLabels[nTab]->tColor = tDisabledColor;
    }
    else
    {
        apTabs[nTab]->SetEnabled(bVisible);
        apLabels[nTab]->SetEnabled(bVisible);
    }
    if (D2UIWidgetStrc* pBadge = apBadges[nTab])
    {
        bool bShow = abTabVisible[nTab] && abBadgeVisible[nTab];
        pBadge->fAlpha = 1.0f;
        pBadge->SetVisible(bShow);
        pBadge->SetEnabled(bShow);
    }
    sub_00000001405FB0D0((List_140155C80*)this);
    UpdateHints();
    if (nTab == nSelected && !bVisible)
        sub_00000001405FADC0((Widget*)this, FindVisibleTab(nSelected, true), 0);
}
