// Pushes the widget's two packed values to 0x00000001405EA2C0, refreshes every visible child through its
// vtable slot 3, then tail-calls 0x00000001405EA420.
struct Pair_1406ACD50
{
    int nLow;                                   // 0x00
    int nHigh;                                  // 0x04
};

struct Rect_1406ACD50
{
    int nA;                                     // 0x00
    int nB;                                     // 0x04
    int nC;                                     // 0x08
    int nD;                                     // 0x0C
};

struct Widget_1406ACD50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Refresh();                     // +0x18
    char aUnk008[0x51 - 0x08];
    unsigned char bVisible;                     // 0x51
    char aUnk052[0x58 - 0x52];
    Widget_1406ACD50** ppChildren;              // 0x58
    unsigned long long nChildren;               // 0x60
};

Pair_1406ACD50* sub_0000000140667CC0(Widget_1406ACD50* pWidget, Pair_1406ACD50* pOut);   // 0x0000000140667CC0
Pair_1406ACD50* sub_00000001401891A0(Widget_1406ACD50* pWidget, Pair_1406ACD50* pOut);   // 0x00000001401891A0
void sub_00000001405EA2C0(Rect_1406ACD50* pRect);   // 0x00000001405EA2C0
void sub_00000001405EA420();   // 0x00000001405EA420

// 0x00000001406ACD50
void sub_00000001406ACD50(Widget_1406ACD50* pWidget)
{
    Pair_1406ACD50 tFirst;
    Pair_1406ACD50 tSecond;
    Pair_1406ACD50 tPos = *sub_0000000140667CC0(pWidget, &tFirst);
    Pair_1406ACD50 tSize = *sub_00000001401891A0(pWidget, &tSecond);
    Rect_1406ACD50 tRect;
    tRect.nA = tPos.nLow;
    tRect.nB = tPos.nHigh;
    tRect.nC = tSize.nLow;
    tRect.nD = tSize.nHigh;
    sub_00000001405EA2C0(&tRect);
    if (pWidget->bVisible)
    {
        Widget_1406ACD50** ppChild = pWidget->ppChildren;
        Widget_1406ACD50** ppEnd = ppChild + pWidget->nChildren;
        for (; ppChild != ppEnd; ++ppChild)
        {
            if ((*ppChild)->bVisible)
                (*ppChild)->Refresh();
        }
    }
    sub_00000001405EA420();
}
