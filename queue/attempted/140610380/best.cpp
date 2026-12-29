#include <algorithm>
struct D2UIPointStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    D2UIPointStrc() = default;
    D2UIPointStrc(int x, int y) : nX(x), nY(y) {}
};
struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                // 0x00
    D2UIPointStrc tSize;                    // 0x08
    D2UIRectStrc() = default;
    D2UIRectStrc(int x, int y, int w, int h) : tPosition(x, y), tSize(w, h) {}
};
struct Children_140610380;
struct D2UIWidgetStrc
{
    char unk0x00[0x30];
    D2UIWidgetStrc* pParent;                // 0x30
    char unk0x38[0x52 - 0x38];
    bool bFitToParent;                      // 0x52
    char unk0x53[0x58 - 0x53];
    D2UIWidgetStrc** pChildren;             // 0x58
    unsigned long long nChildren;           // 0x60
    char unk0x68[0x70 - 0x68];
    D2UIRectStrc tRect;                     // 0x70

    D2UIRectStrc GetRect() const;           // 0x00000001405F8000
    __forceinline D2UIRectStrc GetRectInline() const
    {
        if (bFitToParent)
        {
            const D2UIRectStrc tParent = pParent->GetRect();
            return D2UIRectStrc(0, 0, tParent.tSize.nX, tParent.tSize.nY);
        }
        return tRect;
    }
    D2UIPointStrc GetSize() const { return GetRectInline().tSize; }
    int GetCount() const { return static_cast<int>(nChildren); }
    D2UIWidgetStrc* GetChild(int n) const { return n >= 0 && static_cast<unsigned int>(n) < nChildren ? pChildren[n] : nullptr; }
};
struct Point { int x, y; };
struct Widget_1405F8380;
Point* PositionPhysical_140C87220(Widget_1405F8380* widget, Point* result);   // 0x00000001405F8380
struct Object_00000001405F7DF0;
bool sub_00000001405F7DF0(Object_00000001405F7DF0* pObject, int nIndex);   // 0x00000001405F7DF0
struct Menu_140610380
{
    char pad000[0x70];
    D2UIRectStrc tRect;                     // 0x070
    char pad080[0x58];
    D2UIWidgetStrc* pRows;                  // 0x0D8
    char pad0E0[0x24];
    int nAnchor;                            // 0x104
    int nBottom;                            // 0x108
    int nTop;                               // 0x10C
    char pad110[0x38];
    int nSelected;                          // 0x148

    void RemoveRow()
    {
        D2UIWidgetStrc* pList = pRows;
        const int nCount = pList->GetCount();
        if (nCount <= 0)
            return;
        if (nAnchor == 3)
        {
            tRect.tPosition.nY = nBottom - pList->GetChild(nCount - 1)->GetSize().nY * (pList->GetCount() - 1);
            Point t;
            if (PositionPhysical_140C87220(reinterpret_cast<Widget_1405F8380*>(this), &t)->y < 0)
                tRect.tPosition.nY = nTop;
        }
        sub_00000001405F7DF0(reinterpret_cast<Object_00000001405F7DF0*>(pList), pList->GetCount() - 1);
        const int nLeft = pRows->GetCount();
        if (nLeft == 0)
            nSelected = -1;
        else
            nSelected = nSelected < 0 ? 0 : std::min(nSelected, nLeft - 1);
    }
};

// Takes the rows out of the menu, the last one first.
// 0x0000000140610380
void sub_0000000140610380(Menu_140610380* pMenu)
{
    while (pMenu->pRows->GetCount() != 0)
        pMenu->RemoveRow();
}
