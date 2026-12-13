struct Point_140CD1160
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct Rect_140CD1160
{
    int nLeft;                              // 0x00
    int nTop;                               // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};

class Widget_140CD1160
{
public:
    Point_140CD1160 GetPosition();   // 0x0000000140667CC0
    Point_140CD1160 GetSize();   // 0x00000001401891A0
};

class Panel_140CD1160
{
public:
    Rect_140CD1160 GetChildRect(int nIndex);

    char pad00[0x870];
    Widget_140CD1160** ppChildren;          // 0x870
};

// 0x0000000140CD1160
Rect_140CD1160 Panel_140CD1160::GetChildRect(int nIndex)
{
    Widget_140CD1160* pChild = ppChildren[nIndex];
    const Point_140CD1160 tPosition = pChild->GetPosition();
    const Point_140CD1160 tSize = pChild->GetSize();
    Rect_140CD1160 tRect;
    tRect.nLeft = tPosition.nX;
    tRect.nTop = tPosition.nY;
    tRect.nWidth = tSize.nX;
    tRect.nHeight = tSize.nY;
    return tRect;
}
