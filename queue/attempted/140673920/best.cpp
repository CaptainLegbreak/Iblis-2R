// Returns the widget's rectangle: its position (taken from its frame at +0x30 when the flag at +0x45A is set) and
// its size from sub_00000001401891A0.
struct Point_140673920
{
    int x;
    int y;
};

struct Widget_140673920
{
    char unk0x000[0x30];
    Widget_140673920* pFrame;               // 0x030
    char unk0x038[0x45A - 0x038];
    bool bUseFrame;                         // 0x45A
};

struct Rect_140673920
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};

Point_140673920* sub_0000000140667CC0(Widget_140673920* pWidget, Point_140673920* pPosition);   // 0x0000000140667CC0
// iblis: differs this caller only needs the widget's frame pointer and flag
Point_140673920* sub_00000001401891A0(Widget_140673920* pWidget, Point_140673920* pSize);   // 0x00000001401891A0

// 0x0000000140673920
Rect_140673920* sub_0000000140673920(Widget_140673920* pWidget, Rect_140673920* pRect)
{
    Point_140673920 tPosition;
    Widget_140673920* pSource;
    if (pWidget->bUseFrame && pWidget->pFrame)
    {
        pSource = pWidget->pFrame;
        tPosition = *sub_0000000140667CC0(pSource, &tPosition);
    }
    else
    {
        pSource = pWidget;
        tPosition = *sub_0000000140667CC0(pSource, &tPosition);
    }
    Point_140673920 tSize;
    Point_140673920 tExtent = *sub_00000001401891A0(pWidget, &tSize);
    pRect->nX = tPosition.x;
    pRect->nY = tPosition.y;
    pRect->nWidth = tExtent.x;
    pRect->nHeight = tExtent.y;
    return pRect;
}
