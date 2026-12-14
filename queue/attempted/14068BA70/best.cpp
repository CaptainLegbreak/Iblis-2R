struct Control_14068BA70
{
    char unk0x00[0x57A];
    bool bHidden;                           // 0x57A
};
void sub_000000014066E050(Control_14068BA70* pControl);   // 0x000000014066E050
void sub_000000014066E0F0(Control_14068BA70* pControl);   // 0x000000014066E0F0

struct Panel_14068BA70
{
    char unk0x0000[0x589];
    bool bShown;                            // 0x589
    char unk0x058A[0x1300 - 0x58A];
    Control_14068BA70 tFirst;               // 0x1300
    char unk0x187B[0x1D90 - 0x187B];
    Control_14068BA70 tSecond;              // 0x1D90
};

// Shows or hides both controls and records the state.
// 0x000000014068BA70
void sub_000000014068BA70(Panel_14068BA70* pPanel, bool bShow)
{
    if (bShow)
    {
        pPanel->tFirst.bHidden = false;
        sub_000000014066E0F0(&pPanel->tFirst);
        pPanel->tSecond.bHidden = false;
        sub_000000014066E0F0(&pPanel->tSecond);
    }
    else
    {
        pPanel->tFirst.bHidden = true;
        sub_000000014066E050(&pPanel->tFirst);
        pPanel->tSecond.bHidden = true;
        sub_000000014066E050(&pPanel->tSecond);
    }
    pPanel->bShown = bShow;
}
