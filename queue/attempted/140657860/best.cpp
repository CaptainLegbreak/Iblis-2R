struct sub_0000000140657860_Size
{
    int nWidth;                                     // 0x00
    int nHeight;                                    // 0x04
};

struct sub_0000000140657860_Rect
{
    int nX;                                         // 0x00
    int nY;                                         // 0x04
    sub_0000000140657860_Size tSize;                // 0x08
};

struct sub_0000000140657860_Layout
{
    sub_0000000140657860_Rect GetRect();   // 0x0000000140667940
};

struct sub_0000000140657860_Widget
{
    char pad0x00[0x30];
    sub_0000000140657860_Layout* pLayout;           // 0x30
    char pad0x38[0x1A];
    bool bUseLayout;                                // 0x52
    char pad0x53[0x1D];
    sub_0000000140657860_Rect tRect;                // 0x70
};

// 0x0000000140657860
int sub_0000000140657860(sub_0000000140657860_Widget* pWidget)
{
    sub_0000000140657860_Rect tRect;
    if (pWidget->bUseLayout)
        tRect = pWidget->pLayout->GetRect();
    else
        tRect = pWidget->tRect;
    return tRect.tSize.nHeight;
}
